#include "lab.h"
#include <stdio.h>
#include <stdlib.h>

bool read_u16(const uint8_t *data,
              size_t len,
              pcap_byte_order_t byte_order,
              uint16_t *value)
{
    /* Validate arguments and buffer length */
    if (data == NULL || value == NULL || len < 2) {
        return false;
    }

    if (byte_order == PCAP_LITTLE_ENDIAN) {
        /* Least significant byte comes first */
        *value = (uint16_t)(
            (uint16_t)data[0] |
            ((uint16_t)data[1] << 8)
        );
    } else if (byte_order == PCAP_BIG_ENDIAN) {
        /* Most significant byte comes first */
        *value = (uint16_t)(
            ((uint16_t)data[0] << 8) |
            (uint16_t)data[1]
        );
    } else {
        /* Invalid byte order */
        return false;
    }

    return true;
}

bool read_u32(const uint8_t *data,
              size_t len,
              pcap_byte_order_t byte_order,
              uint32_t *value)
{
    /* Validate arguments and ensure at least 4 bytes are available */
    if (data == NULL || value == NULL || len < 4) {
        return false;
    }

    if (byte_order == PCAP_LITTLE_ENDIAN) {
        /* Least significant byte comes first */
        *value = (uint32_t)data[0] |
                 ((uint32_t)data[1] << 8) |
                 ((uint32_t)data[2] << 16) |
                 ((uint32_t)data[3] << 24);
    } else if (byte_order == PCAP_BIG_ENDIAN) {
        /* Most significant byte comes first */
        *value = ((uint32_t)data[0] << 24) |
                 ((uint32_t)data[1] << 16) |
                 ((uint32_t)data[2] << 8) |
                 (uint32_t)data[3];
    } else {
        /* Invalid byte order */
        return false;
    }

    return true;
}

pcap_status_t pcap_open(pcap_reader_t *reader,
                        const uint8_t *data,
                        size_t len)
{
    uint32_t magic;
    pcap_byte_order_t byte_order;

    /* Validate arguments */
    if (reader == NULL || data == NULL) {
        return PCAP_ERR_INVALID_ARGUMENT;
    }

    /* Ensure enough bytes are available to read the magic number */
    if (len < 4) {
        return PCAP_ERR_SHORT_HEADER;
    }

    /* Read the magic number as little endian */
    read_u32(data, len, PCAP_LITTLE_ENDIAN, &magic);

    /* Check for pcapng, which is not supported */
    if (magic == PCAPNG_MAGIC) {
        return PCAP_ERR_PCAPNG;
    }

    /* Ensure the complete pcap file header is available */
    if (len < PCAP_HEADER_LEN) {
        return PCAP_ERR_SHORT_HEADER;
    }

    /* Determine the byte order of the pcap file */
    if (magic == PCAP_MAGIC) {
        byte_order = PCAP_LITTLE_ENDIAN;
    } else {
        /* Try reading the magic number as big endian */
        read_u32(data, len, PCAP_BIG_ENDIAN, &magic);

        if (magic == PCAP_MAGIC) {
            byte_order = PCAP_BIG_ENDIAN;
        } else {
            return PCAP_ERR_MAGIC;
        }
    }

    /* Initialize a temporary reader */
    pcap_reader_t temp = {0};

    temp.data = data;
    temp.length = len;
    temp.offset = PCAP_HEADER_LEN;
    temp.byte_order = byte_order;
    temp.frame_number = 0;

    /* Read the major version at offset 4 */
    read_u16(data + 4, len - 4, byte_order,
             &temp.major_version);

    /* Validate the major version */
    if (temp.major_version != PCAP_MAJOR_VERSION) {
        return PCAP_ERR_VERSION;
    }

    /* Read the minor version at offset 6 */
    read_u16(data + 6, len - 6, byte_order,
             &temp.minor_version);

    /* Read the snaplen at offset 16 */
    read_u32(data + 16, len - 16, byte_order,
             &temp.snaplen);

    /* Read the link type at offset 20 */
    read_u32(data + 20, len - 20, byte_order,
             &temp.link_type);

    /* Only Ethernet captures are supported */
    if (temp.link_type != PCAP_LINK_ETHERNET) {
        return PCAP_ERR_LINK_TYPE;
    }

    /* Copy the validated reader into the caller's structure */
    *reader = temp;

    return PCAP_OK;
}

pcap_status_t pcap_next(pcap_reader_t *reader,
                        pcap_record_t *record)
{
    /* Validate arguments */
    if (reader == NULL || record == NULL) {
        return PCAP_ERR_INVALID_ARGUMENT;
    }

    /* Validate the reader's internal state */
    if (reader->data == NULL ||
        reader->offset < PCAP_HEADER_LEN ||
        reader->offset > reader->length) {
        return PCAP_ERR_INVALID_ARGUMENT;
    }

    /* Validate the reader's byte order */
    if (reader->byte_order != PCAP_LITTLE_ENDIAN &&
        reader->byte_order != PCAP_BIG_ENDIAN) {
        return PCAP_ERR_INVALID_ARGUMENT;
    }

    /* Check whether the end of the capture has been reached */
    if (reader->offset == reader->length) {
        return PCAP_EOF;
    }

    /* Calculate the number of remaining bytes in the capture */
    size_t remaining = reader->length - reader->offset;

    /* Ensure the complete record header is available */
    if (remaining < PCAP_RECORD_LEN) {
        return PCAP_ERR_SHORT_RECORD;
    }

    /* Point to the beginning of the record header */
    const uint8_t *data = reader->data + reader->offset;

    /* Initialize a temporary record */
    pcap_record_t temp = {0};

    /* Read timestamp seconds at offset 0 */
    read_u32(data, remaining, reader->byte_order,
             &temp.ts_sec);

    /* Read timestamp microseconds at offset 4 */
    read_u32(data + 4, remaining - 4, reader->byte_order,
             &temp.ts_usec);

    /* Read captured length at offset 8 */
    read_u32(data + 8, remaining - 8, reader->byte_order,
             &temp.captured_len);

    /* Read original length at offset 12 */
    read_u32(data + 12, remaining - 12, reader->byte_order,
             &temp.original_len);

    /* Captured length cannot exceed the original frame length */
    if (temp.captured_len > temp.original_len) {
        return PCAP_ERR_RECORD_LENGTH;
    }

    /* Ensure all captured frame bytes are available */
    if (temp.captured_len > remaining - PCAP_RECORD_LEN) {
        return PCAP_ERR_SHORT_DATA;
    }

    /* Point to the frame data immediately after the record header */
    temp.data = data + PCAP_RECORD_LEN;

    /* Copy the validated record into the caller's structure */
    *record = temp;

    /* Advance the reader to the beginning of the next record */
    reader->offset += PCAP_RECORD_LEN + (size_t)temp.captured_len;

    /* Increment the number of successfully read frames */
    reader->frame_number++;

    return PCAP_OK;
}