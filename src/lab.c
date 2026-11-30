#include "lab.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <inttypes.h>


struct flow_table {
    flow_t *flows;
    size_t count;
    size_t capacity;
};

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

const char *pcap_error(pcap_status_t status)
{
    switch (status) {
        case PCAP_OK:
            return "success";

        case PCAP_EOF:
            return "end of capture";

        case PCAP_ERR_INVALID_ARGUMENT:
            return "invalid argument";

        case PCAP_ERR_SHORT_HEADER:
            return "incomplete pcap file header";

        case PCAP_ERR_MAGIC:
            return "invalid pcap magic number";

        case PCAP_ERR_PCAPNG:
            return "pcapng format is not supported";

        case PCAP_ERR_VERSION:
            return "unsupported pcap major version";

        case PCAP_ERR_LINK_TYPE:
            return "unsupported pcap link type";

        case PCAP_ERR_SHORT_RECORD:
            return "incomplete record header";

        case PCAP_ERR_SHORT_DATA:
            return "incomplete record data";

        case PCAP_ERR_RECORD_LENGTH:
            return "captured length exceeds original length";

        default:
            return "unknown error";
    }
}

bool parse_ethernet(const uint8_t *data,
                    size_t len,
                    ethernet_header_t *header)
{
    /* Validate arguments and ensure the complete header is available */
    if (data == NULL || header == NULL ||
        len < ETHERNET_HEADER_LEN) {
        return false;
    }

    /* Initialize a temporary Ethernet header */
    ethernet_header_t temp = {0};

    /* Copy the destination MAC address from bytes 0-5 */
    memcpy(temp.dst_mac, data, MAC_ADDR_LEN);

    /* Copy the source MAC address from bytes 6-11 */
    memcpy(temp.src_mac, data + MAC_ADDR_LEN, MAC_ADDR_LEN);

    /* Read the EtherType from bytes 12-13 in network byte order */
    read_u16(data + 12, len - 12, PCAP_BIG_ENDIAN,
             &temp.ethertype);

    /* Copy the parsed header into the caller's structure */
    *header = temp;

    return true;
}

bool parse_arp(const uint8_t *data,
               size_t len,
               arp_header_t *header)
{
    /* Validate arguments and ensure the complete header is available */
    if (data == NULL || header == NULL ||
        len < ARP_HEADER_LEN) {
        return false;
    }

    /* Initialize a temporary ARP header */
    arp_header_t temp = {0};

    /* Read hardware type at offset 0 */
    read_u16(data, len, PCAP_BIG_ENDIAN,
             &temp.hardware_type);

    /* Read protocol type at offset 2 */
    read_u16(data + 2, len - 2, PCAP_BIG_ENDIAN,
             &temp.protocol_type);

    /* Read hardware and protocol address lengths */
    temp.hardware_len = data[4];
    temp.protocol_len = data[5];

    /* Validate that this is ARP for IPv4 over Ethernet */
    if (temp.hardware_type != ARP_HW_ETHERNET ||
        temp.protocol_type != ETHERTYPE_IPV4 ||
        temp.hardware_len != MAC_ADDR_LEN ||
        temp.protocol_len != 4) {
        return false;
    }

    /* Read the opcode at offset 6 */
    read_u16(data + 6, len - 6, PCAP_BIG_ENDIAN,
             &temp.opcode);

    /* Copy the sender MAC address from bytes 8-13 */
    memcpy(temp.sender_mac, data + 8, MAC_ADDR_LEN);

    /* Read the sender IPv4 address at offset 14 */
    read_u32(data + 14, len - 14, PCAP_BIG_ENDIAN,
             &temp.sender_ip);

    /* Copy the target MAC address from bytes 18-23 */
    memcpy(temp.target_mac, data + 18, MAC_ADDR_LEN);

    /* Read the target IPv4 address at offset 24 */
    read_u32(data + 24, len - 24, PCAP_BIG_ENDIAN,
             &temp.target_ip);

    /* Copy the validated header into the caller's structure */
    *header = temp;

    return true;
}

bool parse_ipv4(const uint8_t *data,
                size_t len,
                bool truncated,
                ipv4_header_t *header)
{
    /* Validate arguments and minimum header length */
    if (data == NULL || header == NULL ||
        len < IPV4_MIN_HEADER_LEN) {
        return false;
    }

    /* Initialize a temporary IPv4 header */
    ipv4_header_t temp = {0};

    /* Extract the version from the upper 4 bits */
    temp.version = (uint8_t)(data[0] >> 4);

    /* Extract the IHL from the lower 4 bits */
    temp.ihl = (uint8_t)(data[0] & 0x0f);

    /* Validate the IPv4 version */
    if (temp.version != 4) {
        return false;
    }

    /* Validate the minimum Internet Header Length */
    if (temp.ihl < 5) {
        return false;
    }

    /* Convert IHL from 32-bit words to bytes */
    temp.header_len = (uint8_t)(temp.ihl * 4);

    /* Ensure the complete header, including options, is available */
    if (temp.header_len > len) {
        return false;
    }

    /* Read the Type of Service field at offset 1 */
    temp.tos = data[1];

    /* Read the total length at offset 2 */
    read_u16(data + 2, len - 2, PCAP_BIG_ENDIAN,
             &temp.total_len);

    /* Total length must include the entire IPv4 header */
    if (temp.total_len < temp.header_len) {
        return false;
    }

    /* Total length may exceed captured bytes only if truncated */
    if (temp.total_len > len && !truncated) {
        return false;
    }

    /* Read the identification field at offset 4 */
    read_u16(data + 4, len - 4, PCAP_BIG_ENDIAN,
             &temp.identification);

    /* Read the flags and fragment offset at offset 6 */
    read_u16(data + 6, len - 6, PCAP_BIG_ENDIAN,
             &temp.flags_fragment);

    /* Read Time to Live at offset 8 */
    temp.ttl = data[8];

    /* Read the protocol number at offset 9 */
    temp.protocol = data[9];

    /* Read the IPv4 header checksum at offset 10 */
    read_u16(data + 10, len - 10, PCAP_BIG_ENDIAN,
             &temp.checksum);

    /* Read the source IPv4 address at offset 12 */
    read_u32(data + 12, len - 12, PCAP_BIG_ENDIAN,
             &temp.src_ip);

    /* Read the destination IPv4 address at offset 16 */
    read_u32(data + 16, len - 16, PCAP_BIG_ENDIAN,
             &temp.dst_ip);

    /* Copy the validated header into the caller's structure */
    *header = temp;

    return true;
}

bool parse_tcp(const uint8_t *data,
               size_t len,
               tcp_header_t *header)
{
    /* Validate arguments and minimum TCP header length */
    if (data == NULL || header == NULL ||
        len < TCP_MIN_HEADER_LEN) {
        return false;
    }

    /* Initialize a temporary TCP header */
    tcp_header_t temp = {0};

    /* Extract the data offset from the upper 4 bits of byte 12 */
    temp.data_offset = (uint8_t)(data[12] >> 4);

    /* Validate the minimum TCP data offset */
    if (temp.data_offset < 5) {
        return false;
    }

    /* Convert the data offset from 32-bit words to bytes */
    temp.header_len = (uint8_t)(temp.data_offset * 4);

    /* Ensure the complete TCP header, including options, is available */
    if (temp.header_len > len) {
        return false;
    }

    /* Read the source port at offset 0 */
    read_u16(data, len, PCAP_BIG_ENDIAN,
             &temp.src_port);

    /* Read the destination port at offset 2 */
    read_u16(data + 2, len - 2, PCAP_BIG_ENDIAN,
             &temp.dst_port);

    /* Read the sequence number at offset 4 */
    read_u32(data + 4, len - 4, PCAP_BIG_ENDIAN,
             &temp.seq);

    /* Read the acknowledgment number at offset 8 */
    read_u32(data + 8, len - 8, PCAP_BIG_ENDIAN,
             &temp.ack);

    /* Extract the TCP flags from byte 13 */
    temp.flags = data[13];

    /* Read the window size at offset 14 */
    read_u16(data + 14, len - 14, PCAP_BIG_ENDIAN,
             &temp.window);

    /* Read the TCP checksum at offset 16 */
    read_u16(data + 16, len - 16, PCAP_BIG_ENDIAN,
             &temp.checksum);

    /* Read the urgent pointer at offset 18 */
    read_u16(data + 18, len - 18, PCAP_BIG_ENDIAN,
             &temp.urgent_ptr);

    /* Copy the validated header into the caller's structure */
    *header = temp;

    return true;
}

bool parse_udp(const uint8_t *data,
               size_t len,
               size_t ip_payload_len,
               udp_header_t *header)
{
    /* Validate arguments and minimum UDP header length */
    if (data == NULL || header == NULL ||
        len < UDP_HEADER_LEN) {
        return false;
    }

    /* Initialize a temporary UDP header */
    udp_header_t temp = {0};

    /* Read the UDP length at offset 4 */
    read_u16(data + 4, len - 4, PCAP_BIG_ENDIAN,
             &temp.length);

    /* UDP length must include the complete 8-byte header */
    if (temp.length < UDP_HEADER_LEN) {
        return false;
    }

    /* UDP length cannot exceed the IPv4 payload length */
    if (temp.length > ip_payload_len) {
        return false;
    }

    /* Read the source port at offset 0 */
    read_u16(data, len, PCAP_BIG_ENDIAN,
             &temp.src_port);

    /* Read the destination port at offset 2 */
    read_u16(data + 2, len - 2, PCAP_BIG_ENDIAN,
             &temp.dst_port);

    /* Read the UDP checksum at offset 6 */
    read_u16(data + 6, len - 6, PCAP_BIG_ENDIAN,
             &temp.checksum);

    /* Copy the validated header into the caller's structure */
    *header = temp;

    return true;
}

bool ipv4_is_fragment(const ipv4_header_t *header)
{
    /* Validate the header pointer */
    if (header == NULL) {
        return false;
    }

    /* Check whether the More Fragments (MF) flag is set */
    if ((header->flags_fragment & IPV4_MORE_FRAGMENTS) != 0) {
        return true;
    }

    /* Check whether the fragment offset is nonzero */
    if ((header->flags_fragment & IPV4_FRAGMENT_OFFSET) != 0) {
        return true;
    }

    /* The IPv4 datagram is not fragmented */
    return false;
}

uint16_t internet_checksum(const uint8_t *data, size_t len)
{
    /* Validate the input data pointer */
    if (data == NULL && len != 0) {
        return 0;
    }

    /* Use a 32-bit accumulator to accommodate carry bits */
    uint32_t sum = 0;

    /* Process complete 16-bit words */
    while (len >= 2) {
        /* Combine two bytes in network byte order */
        sum += ((uint32_t)data[0] << 8) |
               (uint32_t)data[1];

        /* Fold the carry back into the lower 16 bits */
        sum = (sum & 0xffff) + (sum >> 16);

        /* Advance to the next 16-bit word */
        data += 2;
        len -= 2;
    }

    /* Handle an odd number of bytes */
    if (len == 1) {
        /* Pad the final byte with a zero byte for calculation */
        sum += (uint32_t)data[0] << 8;
    }

    /* Fold any remaining carry bits */
    while ((sum >> 16) != 0) {
        sum = (sum & 0xffff) + (sum >> 16);
    }

    /* Return the 16-bit one's complement of the sum */
    return (uint16_t)~sum;
}

bool ipv4_checksum_valid(const uint8_t *data,
                         size_t len,
                         size_t header_len)
{
    /* Validate the input data pointer */
    if (data == NULL) {
        return false;
    }

    /* Validate the minimum IPv4 header length */
    if (header_len < IPV4_MIN_HEADER_LEN) {
        return false;
    }

    /* Validate the maximum IPv4 header length */
    if (header_len > 60) {
        return false;
    }

    /* IPv4 header length must be a multiple of four bytes */
    if (header_len % 4 != 0) {
        return false;
    }

    /* Ensure the complete IPv4 header was captured */
    if (header_len > len) {
        return false;
    }

    /* Verify the checksum over the complete IPv4 header */
    return internet_checksum(data, header_len) == 0;
}

checksum_status_t transport_checksum(const uint8_t *data,
                                     size_t len,
                                     uint16_t segment_len,
                                     uint32_t src_ip,
                                     uint32_t dst_ip,
                                     uint8_t protocol,
                                     uint16_t checksum)
{
    /* Validate the input data pointer */
    if (data == NULL) {
        return CHECKSUM_BAD;
    }

    /* Validate the protocol and minimum segment length */
    if (protocol == PROTO_TCP) {
        if (segment_len < TCP_MIN_HEADER_LEN) {
            return CHECKSUM_BAD;
        }
    } else if (protocol == PROTO_UDP) {
        if (segment_len < UDP_HEADER_LEN) {
            return CHECKSUM_BAD;
        }
    } else {
        return CHECKSUM_BAD;
    }

    /* UDP over IPv4 permits an omitted checksum */
    if (protocol == PROTO_UDP && checksum == 0) {
        return CHECKSUM_NONE;
    }

    /* Check whether the complete segment was captured */
    if (len < segment_len) {
        return CHECKSUM_PARTIAL;
    }

    /* Construct the 12-byte IPv4 pseudo header */
    uint8_t pseudo_header[12] = {
        /* Source IPv4 address */
        (uint8_t)(src_ip >> 24),
        (uint8_t)(src_ip >> 16),
        (uint8_t)(src_ip >> 8),
        (uint8_t)src_ip,

        /* Destination IPv4 address */
        (uint8_t)(dst_ip >> 24),
        (uint8_t)(dst_ip >> 16),
        (uint8_t)(dst_ip >> 8),
        (uint8_t)dst_ip,

        /* Reserved byte */
        0,

        /* Transport protocol */
        protocol,

        /* Transport segment length */
        (uint8_t)(segment_len >> 8),
        (uint8_t)segment_len
    };

    /* Calculate the one's complement sum of the pseudo header */
    uint32_t sum = (uint16_t)~internet_checksum(
        pseudo_header, sizeof(pseudo_header)
    );

    /* Add the one's complement sum of the transport segment */
    sum += (uint16_t)~internet_checksum(data, segment_len);

    /* Fold the carry back into the lower 16 bits */
    sum = (sum & 0xffff) + (sum >> 16);

    /* Verify the combined checksum */
    if (sum == 0xffff) {
        return CHECKSUM_OK;
    }

    return CHECKSUM_BAD;
}

const char *checksum_status_string(checksum_status_t status)
{
    /* Return the corresponding checksum status string */
    switch (status) {
        case CHECKSUM_OK:
            return "ok";

        case CHECKSUM_BAD:
            return "bad";

        case CHECKSUM_NONE:
            return "none";

        case CHECKSUM_PARTIAL:
            return "partial";

        default:
            return "unknown";
    }
}

bool format_mac(const uint8_t *mac,
                size_t mac_len,
                char *out,
                size_t out_len)
{
    /* Validate the input and output pointers */
    if (mac == NULL || out == NULL) {
        return false;
    }

    /* An Ethernet MAC address must contain exactly six bytes */
    if (mac_len != MAC_ADDR_LEN) {
        return false;
    }

    /* Ensure the output buffer can hold the complete string */
    if (out_len < MAC_STR_LEN) {
        return false;
    }

    /* Format the MAC address in lowercase hexadecimal */
    snprintf(out, out_len,
             "%02x:%02x:%02x:%02x:%02x:%02x",
             (unsigned int)mac[0],
             (unsigned int)mac[1],
             (unsigned int)mac[2],
             (unsigned int)mac[3],
             (unsigned int)mac[4],
             (unsigned int)mac[5]);

    return true;
}

bool format_ip(uint32_t addr,
               char *out,
               size_t out_len)
{
    /* Validate the output buffer pointer */
    if (out == NULL) {
        return false;
    }

    /* Ensure the buffer can hold the longest IPv4 address */
    if (out_len < IP_STR_LEN) {
        return false;
    }

    /* Extract and format the four IPv4 address octets */
    snprintf(out, out_len,
             "%u.%u.%u.%u",
             (unsigned int)((addr >> 24) & 0xff),
             (unsigned int)((addr >> 16) & 0xff),
             (unsigned int)((addr >> 8) & 0xff),
             (unsigned int)(addr & 0xff));

    return true;
}

bool format_tcp_flags(uint8_t flags,
                      char *out,
                      size_t out_len)
{
    /* Validate the output buffer pointer */
    if (out == NULL) {
        return false;
    }

    /* Ensure the buffer can hold all eight flags and a terminator */
    if (out_len < TCP_FLAGS_STR_LEN) {
        return false;
    }

    size_t index = 0;

    /* Append each active flag in the required order */
    if ((flags & TCP_FIN) != 0) {
        out[index++] = 'F';
    }

    if ((flags & TCP_SYN) != 0) {
        out[index++] = 'S';
    }

    if ((flags & TCP_RST) != 0) {
        out[index++] = 'R';
    }

    if ((flags & TCP_PSH) != 0) {
        out[index++] = 'P';
    }

    if ((flags & TCP_URG) != 0) {
        out[index++] = 'U';
    }

    if ((flags & TCP_ECE) != 0) {
        out[index++] = 'E';
    }

    if ((flags & TCP_CWR) != 0) {
        out[index++] = 'W';
    }

    if ((flags & TCP_ACK) != 0) {
        out[index++] = '.';
    }

    /* If no flags were set, produce "none" */
    if (index == 0) {
        out[index++] = 'n';
        out[index++] = 'o';
        out[index++] = 'n';
        out[index++] = 'e';
    }

    /* Null-terminate the resulting string */
    out[index] = '\0';

    return true;
}

bool decode_frame(const uint8_t *data,
                  size_t captured_len,
                  uint32_t original_len,
                  decoded_frame_t *decoded)
{
    /* Validate arguments */
    if (data == NULL || decoded == NULL ||
        captured_len > original_len) {
        return false;
    }

    /* Initialize a temporary decoded frame */
    decoded_frame_t temp = {0};

    ethernet_header_t ethernet = {0};

    /* Parse the Ethernet header */
    if (!parse_ethernet(data, captured_len, &ethernet)) {
        snprintf(temp.description, sizeof(temp.description),
                 "malformed Ethernet");

        *decoded = temp;
        return true;
    }

    /* Locate the Ethernet payload */
    const uint8_t *payload = data + ETHERNET_HEADER_LEN;
    size_t payload_len = captured_len - ETHERNET_HEADER_LEN;

    /* Determine whether the frame was truncated by snaplen */
    bool truncated = captured_len < original_len;

    /* -------------------- ARP -------------------- */

    if (ethernet.ethertype == ETHERTYPE_ARP) {
        arp_header_t arp = {0};

        /* Validate and parse the ARP header */
        if (!parse_arp(payload, payload_len, &arp)) {
            snprintf(temp.description, sizeof(temp.description),
                     "malformed ARP");

            *decoded = temp;
            return true;
        }

        /* Format the sender and target IPv4 addresses */
        char sender_ip[IP_STR_LEN];
        char target_ip[IP_STR_LEN];
        char sender_mac[MAC_STR_LEN];

        format_ip(arp.sender_ip, sender_ip, sizeof(sender_ip));
        format_ip(arp.target_ip, target_ip, sizeof(target_ip));

        /* Generate an ARP request description */
        if (arp.opcode == ARP_REQUEST) {
            snprintf(temp.description, sizeof(temp.description),
                     "ARP request who-has %s tell %s",
                     target_ip, sender_ip);
        }

        /* Generate an ARP reply description */
        else if (arp.opcode == ARP_REPLY) {
            format_mac(arp.sender_mac, MAC_ADDR_LEN,
                       sender_mac, sizeof(sender_mac));

            snprintf(temp.description, sizeof(temp.description),
                     "ARP reply %s is-at %s",
                     sender_ip, sender_mac);
        }

        /* Handle any other ARP opcode */
        else {
            snprintf(temp.description, sizeof(temp.description),
                     "ARP op=%u",
                     (unsigned int)arp.opcode);
        }

        *decoded = temp;
        return true;
    }

    /* -------------------- Other Ethernet types -------------------- */

    if (ethernet.ethertype != ETHERTYPE_IPV4) {
        snprintf(temp.description, sizeof(temp.description),
                 "Ethernet type=0x%04x",
                 (unsigned int)ethernet.ethertype);

        *decoded = temp;
        return true;
    }

    /* -------------------- IPv4 -------------------- */

    ipv4_header_t ipv4 = {0};

    /* Validate and parse the IPv4 header */
    if (!parse_ipv4(payload, payload_len, truncated, &ipv4)) {
        snprintf(temp.description, sizeof(temp.description),
                 "malformed IPv4");

        *decoded = temp;
        return true;
    }

    /* Format the source and destination IPv4 addresses */
    char src_ip[IP_STR_LEN];
    char dst_ip[IP_STR_LEN];

    format_ip(ipv4.src_ip, src_ip, sizeof(src_ip));
    format_ip(ipv4.dst_ip, dst_ip, sizeof(dst_ip));

    /* Verify the IPv4 header checksum before parsing further */
    if (!ipv4_checksum_valid(payload, payload_len,
                             ipv4.header_len)) {
        snprintf(temp.description, sizeof(temp.description),
                 "IPv4 %s > %s proto=%u bad-header-cksum",
                 src_ip, dst_ip,
                 (unsigned int)ipv4.protocol);

        *decoded = temp;
        return true;
    }

    /* Check for IPv4 fragmentation before transport parsing */
    if (ipv4_is_fragment(&ipv4)) {
        snprintf(temp.description, sizeof(temp.description),
                 "IPv4 %s > %s proto=%u fragment",
                 src_ip, dst_ip,
                 (unsigned int)ipv4.protocol);

        *decoded = temp;
        return true;
    }

    /* Exclude Ethernet padding from the captured IPv4 length */
    if (payload_len > ipv4.total_len) {
        payload_len = ipv4.total_len;
    }

    /* Locate the transport segment */
    const uint8_t *transport_data = payload + ipv4.header_len;

    /* Calculate the captured transport segment length */
    size_t transport_captured_len =
        payload_len - ipv4.header_len;

    /* Calculate the advertised IPv4 payload length */
    size_t ip_payload_len =
        (size_t)ipv4.total_len - ipv4.header_len;

    /* -------------------- TCP -------------------- */

    if (ipv4.protocol == PROTO_TCP) {
        tcp_header_t tcp = {0};

        /* Validate and parse the TCP header */
        if (!parse_tcp(transport_data,
                       transport_captured_len, &tcp)) {
            snprintf(temp.description, sizeof(temp.description),
                     "malformed TCP");

            *decoded = temp;
            return true;
        }

        /* Format the TCP flags */
        char flags_str[TCP_FLAGS_STR_LEN];

        format_tcp_flags(tcp.flags, flags_str, sizeof(flags_str));

        /* Calculate the advertised TCP segment length */
        uint16_t segment_len = (uint16_t)ip_payload_len;

        /* Calculate the advertised TCP payload length */
        size_t tcp_payload_len =
            ip_payload_len - tcp.header_len;

        /* Verify the TCP checksum */
        checksum_status_t status = transport_checksum(
            transport_data,
            transport_captured_len,
            segment_len,
            ipv4.src_ip,
            ipv4.dst_ip,
            PROTO_TCP,
            tcp.checksum
        );

        /* Generate the TCP description */
        snprintf(temp.description, sizeof(temp.description),
                 "TCP %s:%u > %s:%u [%s] "
                 "seq=%" PRIu32 " ack=%" PRIu32 " "
                 "win=%u len=%zu cksum=%s",
                 src_ip,
                 (unsigned int)tcp.src_port,
                 dst_ip,
                 (unsigned int)tcp.dst_port,
                 flags_str,
                 tcp.seq,
                 tcp.ack,
                 (unsigned int)tcp.window,
                 tcp_payload_len,
                 checksum_status_string(status));

        /* Store the TCP flow information */
        temp.has_flow = true;
        temp.protocol = PROTO_TCP;

        temp.src.ip = ipv4.src_ip;
        temp.src.port = tcp.src_port;

        temp.dst.ip = ipv4.dst_ip;
        temp.dst.port = tcp.dst_port;

        *decoded = temp;
        return true;
    }

    /* -------------------- UDP -------------------- */

    if (ipv4.protocol == PROTO_UDP) {
        udp_header_t udp = {0};

        /* Validate and parse the UDP header */
        if (!parse_udp(transport_data,
                       transport_captured_len,
                       ip_payload_len, &udp)) {
            snprintf(temp.description, sizeof(temp.description),
                     "malformed UDP");

            *decoded = temp;
            return true;
        }

        /* Calculate the advertised UDP payload length */
        size_t udp_payload_len =
            (size_t)udp.length - UDP_HEADER_LEN;

        /* Verify the UDP checksum */
        checksum_status_t status = transport_checksum(
            transport_data,
            transport_captured_len,
            udp.length,
            ipv4.src_ip,
            ipv4.dst_ip,
            PROTO_UDP,
            udp.checksum
        );

        /* Generate the UDP description */
        snprintf(temp.description, sizeof(temp.description),
                 "UDP %s:%u > %s:%u len=%zu cksum=%s",
                 src_ip,
                 (unsigned int)udp.src_port,
                 dst_ip,
                 (unsigned int)udp.dst_port,
                 udp_payload_len,
                 checksum_status_string(status));

        /* Store the UDP flow information */
        temp.has_flow = true;
        temp.protocol = PROTO_UDP;

        temp.src.ip = ipv4.src_ip;
        temp.src.port = udp.src_port;

        temp.dst.ip = ipv4.dst_ip;
        temp.dst.port = udp.dst_port;

        *decoded = temp;
        return true;
    }

    /* -------------------- Other IPv4 protocols -------------------- */

    snprintf(temp.description, sizeof(temp.description),
             "IPv4 %s > %s proto=%u",
             src_ip, dst_ip,
             (unsigned int)ipv4.protocol);

    *decoded = temp;

    return true;
}

bool endpoint_equal(endpoint_t a, endpoint_t b)
{
    /* Both the IP address and port number must match */
    return a.ip == b.ip && a.port == b.port;
}

bool flow_matches(const flow_t *flow,
                  uint8_t protocol,
                  endpoint_t src,
                  endpoint_t dst)
{
    /* Validate the flow pointer */
    if (flow == NULL) {
        return false;
    }

    /* TCP and UDP flows must remain separate */
    if (flow->protocol != protocol) {
        return false;
    }

    /* Check whether the packet matches the forward direction */
    if (endpoint_equal(flow->a, src) &&
        endpoint_equal(flow->b, dst)) {
        return true;
    }

    /* Check whether the packet matches the reverse direction */
    if (endpoint_equal(flow->a, dst) &&
        endpoint_equal(flow->b, src)) {
        return true;
    }

    /* Neither direction matches the existing flow */
    return false;
}

flow_table_t *flow_table_create(void)
{
    /* Allocate memory for the flow table structure */
    flow_table_t *table = malloc(sizeof(*table));

    /* Check whether memory allocation failed */
    //GCOVR_EXCL_START
    if (table == NULL) {
        return NULL;
    }
    //GCOVR_EXCL_STOP

    /* Initialize an empty flow table */
    table->flows = NULL;
    table->count = 0;
    table->capacity = 0;

    return table;
}

bool flow_table_destroy(flow_table_t **table)
{
    /* Validate the table pointer and the referenced table */
    if (table == NULL || *table == NULL) {
        return false;
    }

    /* Release the dynamically allocated flow array */
    free((*table)->flows);

    /* Release the flow table structure */
    free(*table);

    /* Prevent a dangling pointer */
    *table = NULL;

    return true;
}

size_t flow_table_count(const flow_table_t *table)
{
    /* A nonexistent table contains no flows */
    if (table == NULL) {
        return 0;
    }

    /* Return the number of stored flows */
    return table->count;
}

const flow_t *flow_table_get(const flow_table_t *table,
                            size_t index)
{
    /* Validate the table pointer */
    if (table == NULL) {
        return NULL;
    }

    /* Ensure the index refers to an existing flow */
    if (index >= table->count) {
        return NULL;
    }

    /* Return a read-only pointer to the requested flow */
    return &table->flows[index];
}

bool flow_table_add(flow_table_t *table,
                    uint8_t protocol,
                    endpoint_t src,
                    endpoint_t dst,
                    uint32_t original_len)
{
    /* Validate the table pointer */
    if (table == NULL) {
        return false;
    }

    /* Only TCP and UDP flows are supported */
    if (protocol != PROTO_TCP && protocol != PROTO_UDP) {
        return false;
    }

    /* Search for an existing bidirectional flow */
    for (size_t i = 0; i < table->count; i++) {
        if (flow_matches(&table->flows[i], protocol, src, dst)) {

            /* Prevent packet counter overflow */
            if (table->flows[i].packets == UINT64_MAX) {
                return false;
            }

            /* Prevent byte counter overflow */
            if (table->flows[i].bytes >
                UINT64_MAX - original_len) {
                return false;
            }

            /* Update the existing flow */
            table->flows[i].packets++;
            table->flows[i].bytes += original_len;

            return true;
        }
    }

    /* Expand the array if all available entries are occupied */
    if (table->count == table->capacity) {

        size_t new_capacity = 0;

        /* Calculate the new capacity safely */
        if (!flow_table_next_capacity(table->capacity,
                                      &new_capacity)) {
            return false;
        }

        /* Allocate or expand the internal array */
        flow_t *new_flows = realloc(
            table->flows,
            new_capacity * sizeof(*table->flows)
        );

        /* Check whether memory allocation failed */
        if (new_flows == NULL) { /* GCOVR_EXCL_BR_LINE */
            return false;       /* GCOVR_EXCL_LINE */
        }

        /* Update the table after successful allocation */
        table->flows = new_flows;
        table->capacity = new_capacity;
    }

    /* Initialize the new flow */
    table->flows[table->count] = (flow_t) {
        .protocol = protocol,
        .a = src,
        .b = dst,
        .packets = 1,
        .bytes = original_len
    };

    table->count++;

    return true;
}

bool flow_table_next_capacity(size_t capacity,
                              size_t *new_capacity)
{
    /* Validate the output pointer */
    if (new_capacity == NULL) {
        return false;
    }

    size_t next = 0;

    /* Determine the new capacity */
    if (capacity == 0) {
        next = 4;
    } else {

        /* Prevent overflow when doubling the capacity */
        if (capacity > SIZE_MAX / 2) {
            return false;
        }

        next = capacity * 2;
    }

    /* Prevent overflow when calculating allocation size */
    if (next > SIZE_MAX / sizeof(flow_t)) {
        return false;
    }

    /* Store the new capacity */
    *new_capacity = next;

    return true;
}

bool flow_table_print(const flow_table_t *table, FILE *out)
{
    /* Validate the table and output stream pointers */
    if (table == NULL || out == NULL) {
        return false;
    }

    /* Print each flow in first-observed order */
    for (size_t i = 0; i < table->count; i++) {
        const flow_t *flow = &table->flows[i];

        /* Determine the transport protocol name */
        const char *protocol;

        if (flow->protocol == PROTO_TCP) {
            protocol = "TCP";
        } else {
            protocol = "UDP";
        }

        /* Format both endpoint IP addresses */
        char ip_a[IP_STR_LEN];
        char ip_b[IP_STR_LEN];

        format_ip(flow->a.ip, ip_a, sizeof(ip_a));
        format_ip(flow->b.ip, ip_b, sizeof(ip_b));

        /* Print the flow summary */
        if (fprintf(out,
                    "%s %s:%u <> %s:%u "
                    "packets=%" PRIu64 " bytes=%" PRIu64 "\n",
                    protocol,
                    ip_a,
                    (unsigned int)flow->a.port,
                    ip_b,
                    (unsigned int)flow->b.port,
                    flow->packets,
                    flow->bytes) < 0) {
            return false;
        }
    }

    return true;
}

int64_t frame_elapsed_us(uint32_t first_sec,
                         uint32_t first_usec,
                         uint32_t current_sec,
                         uint32_t current_usec)
{
    /* Calculate the difference in seconds using signed arithmetic */
    int64_t elapsed_sec =
        (int64_t)current_sec - (int64_t)first_sec;

    /* Calculate the difference in microseconds */
    int64_t elapsed_usec =
        (int64_t)current_usec - (int64_t)first_usec;

    /* Convert the seconds to microseconds and combine */
    return elapsed_sec * INT64_C(1000000) + elapsed_usec;
}

int process_capture(const uint8_t *data,
                    size_t len,
                    bool summary_only,
                    FILE *out,
                    FILE *err)
{
    /* Validate the arguments */
    if (data == NULL || out == NULL || err == NULL) {
        return 2;
    }

    /* Initialize the pcap reader */
    pcap_reader_t reader = {0};

    pcap_status_t status = pcap_open(&reader, data, len);

    /* Check the global pcap header */
    if (status != PCAP_OK) {
        fprintf(err, "%s\n", pcap_error(status));
        return 2;
    }

    /* Create the flow table */
    flow_table_t *table = flow_table_create();

    if (table == NULL) { //only reachable my memory alloc failure
        fprintf(err, "Failed to create flow table\n");
        return 2;
    }

    /* Store the timestamp of the first frame */
    uint32_t first_sec = 0;
    uint32_t first_usec = 0;

    /* Process each pcap record */
    pcap_record_t record = {0};

    while ((status = pcap_next(&reader, &record)) == PCAP_OK) {

        /* Save the first frame's timestamp */
        if (reader.frame_number == 1) {
            first_sec = record.ts_sec;
            first_usec = record.ts_usec;
        }

        /* Decode the captured Ethernet frame */
        decoded_frame_t decoded = {0};

        if (!decode_frame(record.data, //don't know how to produce this (if it can be produced?)
                          record.captured_len,
                          record.original_len,
                          &decoded)) {
            fprintf(err,
                    "Frame %zu: failed to decode frame\n",
                    reader.frame_number);

            flow_table_destroy(&table);
            return 2;
        }

        /* Print the frame unless summary-only mode is enabled */
        if (!summary_only) {

            /* Calculate the relative timestamp */
            int64_t elapsed = frame_elapsed_us(
                first_sec,
                first_usec,
                record.ts_sec,
                record.ts_usec
            );

            /* Handle negative elapsed timestamps */
            const char *sign = elapsed < 0 ? "-" : "";

            int64_t magnitude =
                elapsed < 0 ? -elapsed : elapsed;

            /* Separate seconds and microseconds */
            int64_t seconds =
                magnitude / INT64_C(1000000);

            int64_t microseconds =
                magnitude % INT64_C(1000000);

            /* Print the frame number, timestamp, and description */
            if (fprintf(out,
                        "%zu %s%" PRId64 ".%06" PRId64 " %s\n",
                        reader.frame_number,
                        sign,
                        seconds,
                        microseconds,
                        decoded.description) < 0) {
                fprintf(err, "Failed to print frame\n");

                flow_table_destroy(&table);
                return 2;
            }
        }

        /* Add decoded TCP and UDP packets to the flow table */
        if (decoded.has_flow) {

            if (!flow_table_add(table, //only reachable by memory alloc failure
                                decoded.protocol,
                                decoded.src,
                                decoded.dst,
                                record.original_len)) {
                fprintf(err,
                        "Frame %zu: failed to add flow\n",
                        reader.frame_number);

                flow_table_destroy(&table);
                return 2;
            }
        }
    }

    /* Verify that the reader reached the end of the capture */
    if (status != PCAP_EOF) {
        fprintf(err,
                "Frame %zu: %s\n",
                reader.frame_number + 1,
                pcap_error(status));

        flow_table_destroy(&table);
        return 2;
    }

    /* Separate frame descriptions from the flow summary */
    if (!summary_only) {
        if (fprintf(out, "\n") < 0) {
            fprintf(err, "Failed to print summary separator\n");

            flow_table_destroy(&table);
            return 2;
        }
    }

    /* Print the flow summary */
    if (!flow_table_print(table, out)) {
        fprintf(err, "Failed to print flow summary\n");

        flow_table_destroy(&table);
        return 2;
    }

    /* Release the flow table */
    flow_table_destroy(&table);

    return 0;
}