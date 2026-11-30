#include <stdlib.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include "harness/unity.h"
#include "../src/lab.h"


void setUp(void) {
  printf("Setting up tests...\n");
}

void tearDown(void) {
  printf("Tearing down tests...\n");
}

// read_u16 tests

/* Test reading a 16-bit little endian value */
void test_read_u16_little_endian(void)
{
    uint8_t data[] = {0x12, 0x34};
    uint16_t value = 0;

    TEST_ASSERT_TRUE(
        read_u16(data, sizeof(data), PCAP_LITTLE_ENDIAN, &value)
    );

    TEST_ASSERT_EQUAL_HEX16(0x3412, value);
}


/* Test reading a 16-bit big endian value */
void test_read_u16_big_endian(void)
{
    uint8_t data[] = {0x12, 0x34};
    uint16_t value = 0;

    TEST_ASSERT_TRUE(
        read_u16(data, sizeof(data), PCAP_BIG_ENDIAN, &value)
    );

    TEST_ASSERT_EQUAL_HEX16(0x1234, value);
}


/* Test a NULL input data pointer */
void test_read_u16_null_data(void)
{
    uint16_t value = 0x1234;

    TEST_ASSERT_FALSE(
        read_u16(NULL, 2, PCAP_BIG_ENDIAN, &value)
    );

    /* Verify the output value was not modified */
    TEST_ASSERT_EQUAL_HEX16(0x1234, value);
}


/* Test a NULL output value pointer */
void test_read_u16_null_value(void)
{
    uint8_t data[] = {0x12, 0x34};

    TEST_ASSERT_FALSE(
        read_u16(data, sizeof(data), PCAP_BIG_ENDIAN, NULL)
    );
}


/* Test a buffer containing fewer than 2 bytes */
void test_read_u16_short_buffer(void)
{
    uint8_t data[] = {0x12};
    uint16_t value = 0x1234;

    TEST_ASSERT_FALSE(
        read_u16(data, sizeof(data), PCAP_BIG_ENDIAN, &value)
    );

    /* Verify the output value was not modified */
    TEST_ASSERT_EQUAL_HEX16(0x1234, value);
}


/* Test a buffer with a reported length of zero */
void test_read_u16_zero_length(void)
{
    uint8_t data[] = {0x12, 0x34};
    uint16_t value = 0x1234;

    TEST_ASSERT_FALSE(
        read_u16(data, 0, PCAP_BIG_ENDIAN, &value)
    );

    TEST_ASSERT_EQUAL_HEX16(0x1234, value);
}


/* Test an invalid byte order */
void test_read_u16_invalid_byte_order(void)
{
    uint8_t data[] = {0x12, 0x34};
    uint16_t value = 0x5678;

    TEST_ASSERT_FALSE(
        read_u16(data, sizeof(data),
                 (pcap_byte_order_t)2, &value)
    );

    TEST_ASSERT_EQUAL_HEX16(0x5678, value);
}


/* Test the minimum possible 16-bit value */
void test_read_u16_min_value(void)
{
    uint8_t data[] = {0x00, 0x00};
    uint16_t value = 0xffff;

    TEST_ASSERT_TRUE(
        read_u16(data, sizeof(data), PCAP_BIG_ENDIAN, &value)
    );

    TEST_ASSERT_EQUAL_HEX16(0x0000, value);
}


/* Test the maximum possible 16-bit value */
void test_read_u16_max_value(void)
{
    uint8_t data[] = {0xff, 0xff};
    uint16_t value = 0;

    TEST_ASSERT_TRUE(
        read_u16(data, sizeof(data), PCAP_LITTLE_ENDIAN, &value)
    );

    TEST_ASSERT_EQUAL_HEX16(0xffff, value);
}


/* Test a buffer containing more than 2 bytes */
void test_read_u16_long_buffer(void)
{
    uint8_t data[] = {0x12, 0x34, 0x56, 0x78};
    uint16_t value = 0;

    TEST_ASSERT_TRUE(
        read_u16(data, sizeof(data), PCAP_BIG_ENDIAN, &value)
    );

    /* Only the first two bytes should be used */
    TEST_ASSERT_EQUAL_HEX16(0x1234, value);
}


/* Test reading from an offset within a buffer */
void test_read_u16_buffer_offset(void)
{
    uint8_t data[] = {0xff, 0x12, 0x34};
    uint16_t value = 0;

    TEST_ASSERT_TRUE(
        read_u16(data + 1, sizeof(data) - 1,
                 PCAP_BIG_ENDIAN, &value)
    );

    TEST_ASSERT_EQUAL_HEX16(0x1234, value);
}

//read_u32 tests

/* Test reading a 32-bit little endian value */
void test_read_u32_little_endian(void)
{
    uint8_t data[] = {0x12, 0x34, 0x56, 0x78};
    uint32_t value = 0;

    TEST_ASSERT_TRUE(
        read_u32(data, sizeof(data), PCAP_LITTLE_ENDIAN, &value)
    );

    TEST_ASSERT_EQUAL_HEX32(0x78563412, value);
}


/* Test reading a 32-bit big endian value */
void test_read_u32_big_endian(void)
{
    uint8_t data[] = {0x12, 0x34, 0x56, 0x78};
    uint32_t value = 0;

    TEST_ASSERT_TRUE(
        read_u32(data, sizeof(data), PCAP_BIG_ENDIAN, &value)
    );

    TEST_ASSERT_EQUAL_HEX32(0x12345678, value);
}


/* Test a NULL input data pointer */
void test_read_u32_null_data(void)
{
    uint32_t value = 0x12345678;

    TEST_ASSERT_FALSE(
        read_u32(NULL, 4, PCAP_BIG_ENDIAN, &value)
    );

    /* Verify the output value was not modified */
    TEST_ASSERT_EQUAL_HEX32(0x12345678, value);
}


/* Test a NULL output value pointer */
void test_read_u32_null_value(void)
{
    uint8_t data[] = {0x12, 0x34, 0x56, 0x78};

    TEST_ASSERT_FALSE(
        read_u32(data, sizeof(data), PCAP_BIG_ENDIAN, NULL)
    );
}


/* Test a buffer containing fewer than 4 bytes */
void test_read_u32_short_buffer(void)
{
    uint8_t data[] = {0x12, 0x34, 0x56};
    uint32_t value = 0x12345678;

    TEST_ASSERT_FALSE(
        read_u32(data, sizeof(data), PCAP_BIG_ENDIAN, &value)
    );

    /* Verify the output value was not modified */
    TEST_ASSERT_EQUAL_HEX32(0x12345678, value);
}


/* Test a buffer with a reported length of zero */
void test_read_u32_zero_length(void)
{
    uint8_t data[] = {0x12, 0x34, 0x56, 0x78};
    uint32_t value = 0x12345678;

    TEST_ASSERT_FALSE(
        read_u32(data, 0, PCAP_BIG_ENDIAN, &value)
    );

    TEST_ASSERT_EQUAL_HEX32(0x12345678, value);
}


/* Test an invalid byte order */
void test_read_u32_invalid_byte_order(void)
{
    uint8_t data[] = {0x12, 0x34, 0x56, 0x78};
    uint32_t value = 0x87654321;

    TEST_ASSERT_FALSE(
        read_u32(data, sizeof(data),
                 (pcap_byte_order_t)2, &value)
    );

    TEST_ASSERT_EQUAL_HEX32(0x87654321, value);
}


/* Test the minimum possible 32-bit value */
void test_read_u32_min_value(void)
{
    uint8_t data[] = {0x00, 0x00, 0x00, 0x00};
    uint32_t value = 0xffffffff;

    TEST_ASSERT_TRUE(
        read_u32(data, sizeof(data), PCAP_BIG_ENDIAN, &value)
    );

    TEST_ASSERT_EQUAL_HEX32(0x00000000, value);
}


/* Test the maximum possible 32-bit value */
void test_read_u32_max_value(void)
{
    uint8_t data[] = {0xff, 0xff, 0xff, 0xff};
    uint32_t value = 0;

    TEST_ASSERT_TRUE(
        read_u32(data, sizeof(data), PCAP_LITTLE_ENDIAN, &value)
    );

    TEST_ASSERT_EQUAL_HEX32(0xffffffff, value);
}


/* Test a buffer containing more than 4 bytes */
void test_read_u32_long_buffer(void)
{
    uint8_t data[] = {0x12, 0x34, 0x56, 0x78, 0x9a, 0xbc};
    uint32_t value = 0;

    TEST_ASSERT_TRUE(
        read_u32(data, sizeof(data), PCAP_BIG_ENDIAN, &value)
    );

    /* Only the first four bytes should be used */
    TEST_ASSERT_EQUAL_HEX32(0x12345678, value);
}


/* Test reading from an offset within a buffer */
void test_read_u32_buffer_offset(void)
{
    uint8_t data[] = {0xff, 0x12, 0x34, 0x56, 0x78};
    uint32_t value = 0;

    TEST_ASSERT_TRUE(
        read_u32(data + 1, sizeof(data) - 1,
                 PCAP_BIG_ENDIAN, &value)
    );

    TEST_ASSERT_EQUAL_HEX32(0x12345678, value);
}


/* Test setting the most significant bit in big endian */
void test_read_u32_big_endian_high_bit(void)
{
    uint8_t data[] = {0x80, 0x00, 0x00, 0x00};
    uint32_t value = 0;

    TEST_ASSERT_TRUE(
        read_u32(data, sizeof(data), PCAP_BIG_ENDIAN, &value)
    );

    TEST_ASSERT_EQUAL_HEX32(0x80000000, value);
}


/* Test setting the most significant bit in little endian */
void test_read_u32_little_endian_high_bit(void)
{
    uint8_t data[] = {0x00, 0x00, 0x00, 0x80};
    uint32_t value = 0;

    TEST_ASSERT_TRUE(
        read_u32(data, sizeof(data), PCAP_LITTLE_ENDIAN, &value)
    );

    TEST_ASSERT_EQUAL_HEX32(0x80000000, value);
}


/* Test reading a little endian pcap magic number */
void test_read_u32_little_endian_pcap_magic(void)
{
    uint8_t data[] = {0xd4, 0xc3, 0xb2, 0xa1};
    uint32_t value = 0;

    TEST_ASSERT_TRUE(
        read_u32(data, sizeof(data), PCAP_LITTLE_ENDIAN, &value)
    );

    TEST_ASSERT_EQUAL_HEX32(PCAP_MAGIC, value);
}


/* Test reading a big endian pcap magic number */
void test_read_u32_big_endian_pcap_magic(void)
{
    uint8_t data[] = {0xa1, 0xb2, 0xc3, 0xd4};
    uint32_t value = 0;

    TEST_ASSERT_TRUE(
        read_u32(data, sizeof(data), PCAP_BIG_ENDIAN, &value)
    );

    TEST_ASSERT_EQUAL_HEX32(PCAP_MAGIC, value);
}

//pcap_open tests

/* Test opening a valid little endian pcap capture */
void test_pcap_open_little_endian(void)
{
    uint8_t data[] = {
        0xd4, 0xc3, 0xb2, 0xa1,  /* Magic number */
        0x02, 0x00,              /* Major version: 2 */
        0x04, 0x00,              /* Minor version: 4 */
        0x00, 0x00, 0x00, 0x00,  /* Time zone */
        0x00, 0x00, 0x00, 0x00,  /* Timestamp accuracy */
        0xff, 0xff, 0x00, 0x00,  /* Snaplen: 65535 */
        0x01, 0x00, 0x00, 0x00   /* Link type: Ethernet */
    };

    pcap_reader_t reader = {0};

    TEST_ASSERT_EQUAL_INT(
        PCAP_OK, pcap_open(&reader, data, sizeof(data))
    );

    TEST_ASSERT_EQUAL_PTR(data, reader.data);
    TEST_ASSERT_EQUAL_UINT(sizeof(data), reader.length);
    TEST_ASSERT_EQUAL_UINT(PCAP_HEADER_LEN, reader.offset);
    TEST_ASSERT_EQUAL_INT(PCAP_LITTLE_ENDIAN, reader.byte_order);
    TEST_ASSERT_EQUAL_UINT16(2, reader.major_version);
    TEST_ASSERT_EQUAL_UINT16(4, reader.minor_version);
    TEST_ASSERT_EQUAL_UINT32(65535, reader.snaplen);
    TEST_ASSERT_EQUAL_UINT32(1, reader.link_type);
    TEST_ASSERT_EQUAL_UINT(0, reader.frame_number);
}


/* Test opening a valid big endian pcap capture */
void test_pcap_open_big_endian(void)
{
    uint8_t data[] = {
        0xa1, 0xb2, 0xc3, 0xd4,  /* Magic number */
        0x00, 0x02,              /* Major version: 2 */
        0x00, 0x04,              /* Minor version: 4 */
        0x00, 0x00, 0x00, 0x00,  /* Time zone */
        0x00, 0x00, 0x00, 0x00,  /* Timestamp accuracy */
        0x00, 0x00, 0xff, 0xff,  /* Snaplen: 65535 */
        0x00, 0x00, 0x00, 0x01   /* Link type: Ethernet */
    };

    pcap_reader_t reader = {0};

    TEST_ASSERT_EQUAL_INT(
        PCAP_OK, pcap_open(&reader, data, sizeof(data))
    );

    TEST_ASSERT_EQUAL_PTR(data, reader.data);
    TEST_ASSERT_EQUAL_UINT(sizeof(data), reader.length);
    TEST_ASSERT_EQUAL_UINT(PCAP_HEADER_LEN, reader.offset);
    TEST_ASSERT_EQUAL_INT(PCAP_BIG_ENDIAN, reader.byte_order);
    TEST_ASSERT_EQUAL_UINT16(2, reader.major_version);
    TEST_ASSERT_EQUAL_UINT16(4, reader.minor_version);
    TEST_ASSERT_EQUAL_UINT32(65535, reader.snaplen);
    TEST_ASSERT_EQUAL_UINT32(1, reader.link_type);
    TEST_ASSERT_EQUAL_UINT(0, reader.frame_number);
}

/* Test a NULL reader pointer */
void test_pcap_open_null_reader(void)
{
    uint8_t data[PCAP_HEADER_LEN] = {0};

    TEST_ASSERT_EQUAL_INT(
        PCAP_ERR_INVALID_ARGUMENT,
        pcap_open(NULL, data, sizeof(data))
    );
}


/* Test a NULL data pointer */
void test_pcap_open_null_data(void)
{
    pcap_reader_t reader = {0};

    TEST_ASSERT_EQUAL_INT(
        PCAP_ERR_INVALID_ARGUMENT,
        pcap_open(&reader, NULL, PCAP_HEADER_LEN)
    );
}

/* Test a capture containing fewer than 4 bytes */
void test_pcap_open_short_magic(void)
{
    uint8_t data[] = {0xd4, 0xc3, 0xb2};
    pcap_reader_t reader = {0};

    TEST_ASSERT_EQUAL_INT(
        PCAP_ERR_SHORT_HEADER,
        pcap_open(&reader, data, sizeof(data))
    );
}


/* Test an empty capture */
void test_pcap_open_empty_capture(void)
{
    uint8_t data[1] = {0};
    pcap_reader_t reader = {0};

    TEST_ASSERT_EQUAL_INT(
        PCAP_ERR_SHORT_HEADER,
        pcap_open(&reader, data, 0)
    );
}


/* Test a file header truncated after 7 bytes */
void test_pcap_open_short_header(void)
{
    uint8_t data[] = {
        0xd4, 0xc3, 0xb2, 0xa1,  /* Valid magic number */
        0x02, 0x00,              /* Major version */
        0x04                     /* Incomplete minor version */
    };

    pcap_reader_t reader = {0};

    TEST_ASSERT_EQUAL_INT(
        PCAP_ERR_SHORT_HEADER,
        pcap_open(&reader, data, sizeof(data))
    );
}


/* Test a file header that is exactly one byte too short */
void test_pcap_open_header_23_bytes(void)
{
    uint8_t data[PCAP_HEADER_LEN - 1] = {
        0xd4, 0xc3, 0xb2, 0xa1
    };

    pcap_reader_t reader = {0};

    TEST_ASSERT_EQUAL_INT(
        PCAP_ERR_SHORT_HEADER,
        pcap_open(&reader, data, sizeof(data))
    );
}

/* Test an invalid magic number in both byte orders */
void test_pcap_open_invalid_magic(void)
{
    uint8_t data[] = {
        0x12, 0x34, 0x56, 0x78,  /* Invalid magic number */
        0x02, 0x00,
        0x04, 0x00,
        0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00,
        0xff, 0xff, 0x00, 0x00,
        0x01, 0x00, 0x00, 0x00
    };

    pcap_reader_t reader = {0};

    TEST_ASSERT_EQUAL_INT(
        PCAP_ERR_MAGIC,
        pcap_open(&reader, data, sizeof(data))
    );
}


/* Test an unsupported pcapng capture */
void test_pcap_open_pcapng(void)
{
    uint8_t data[PCAP_HEADER_LEN] = {
        0x0a, 0x0d, 0x0d, 0x0a  /* Pcapng magic number */
    };

    pcap_reader_t reader = {0};

    TEST_ASSERT_EQUAL_INT(
        PCAP_ERR_PCAPNG,
        pcap_open(&reader, data, sizeof(data))
    );
}


/* Test detecting pcapng before checking the full header length */
void test_pcap_open_short_pcapng(void)
{
    uint8_t data[] = {0x0a, 0x0d, 0x0d, 0x0a};
    pcap_reader_t reader = {0};

    TEST_ASSERT_EQUAL_INT(
        PCAP_ERR_PCAPNG,
        pcap_open(&reader, data, sizeof(data))
    );
}

/* Test an unsupported major version in little endian */
void test_pcap_open_invalid_version_le(void)
{
    uint8_t data[] = {
        0xd4, 0xc3, 0xb2, 0xa1,
        0x03, 0x00,              /* Invalid major version: 3 */
        0x04, 0x00,
        0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00,
        0xff, 0xff, 0x00, 0x00,
        0x01, 0x00, 0x00, 0x00
    };

    pcap_reader_t reader = {0};

    TEST_ASSERT_EQUAL_INT(
        PCAP_ERR_VERSION,
        pcap_open(&reader, data, sizeof(data))
    );
}


/* Test an unsupported major version in big endian */
void test_pcap_open_invalid_version_be(void)
{
    uint8_t data[] = {
        0xa1, 0xb2, 0xc3, 0xd4,
        0x00, 0x03,              /* Invalid major version: 3 */
        0x00, 0x04,
        0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0xff, 0xff,
        0x00, 0x00, 0x00, 0x01
    };

    pcap_reader_t reader = {0};

    TEST_ASSERT_EQUAL_INT(
        PCAP_ERR_VERSION,
        pcap_open(&reader, data, sizeof(data))
    );
}

/* Test an unsupported link type in little endian */
void test_pcap_open_invalid_link_type_le(void)
{
    uint8_t data[] = {
        0xd4, 0xc3, 0xb2, 0xa1,
        0x02, 0x00,
        0x04, 0x00,
        0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00,
        0xff, 0xff, 0x00, 0x00,
        0x65, 0x00, 0x00, 0x00   /* Link type: 101 */
    };

    pcap_reader_t reader = {0};

    TEST_ASSERT_EQUAL_INT(
        PCAP_ERR_LINK_TYPE,
        pcap_open(&reader, data, sizeof(data))
    );
}


/* Test an unsupported link type in big endian */
void test_pcap_open_invalid_link_type_be(void)
{
    uint8_t data[] = {
        0xa1, 0xb2, 0xc3, 0xd4,
        0x00, 0x02,
        0x00, 0x04,
        0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0xff, 0xff,
        0x00, 0x00, 0x00, 0x65   /* Link type: 101 */
    };

    pcap_reader_t reader = {0};

    TEST_ASSERT_EQUAL_INT(
        PCAP_ERR_LINK_TYPE,
        pcap_open(&reader, data, sizeof(data))
    );
}

/* Test a capture with a snaplen of 96 bytes */
void test_pcap_open_small_snaplen(void)
{
    uint8_t data[] = {
        0xd4, 0xc3, 0xb2, 0xa1,
        0x02, 0x00,
        0x04, 0x00,
        0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00,
        0x60, 0x00, 0x00, 0x00,  /* Snaplen: 96 */
        0x01, 0x00, 0x00, 0x00
    };

    pcap_reader_t reader = {0};

    TEST_ASSERT_EQUAL_INT(
        PCAP_OK, pcap_open(&reader, data, sizeof(data))
    );

    TEST_ASSERT_EQUAL_UINT32(96, reader.snaplen);
}


/* Test that the minor version is stored but not validated */
void test_pcap_open_different_minor_version(void)
{
    uint8_t data[] = {
        0xd4, 0xc3, 0xb2, 0xa1,
        0x02, 0x00,
        0x05, 0x00,              /* Minor version: 5 */
        0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00,
        0xff, 0xff, 0x00, 0x00,
        0x01, 0x00, 0x00, 0x00
    };

    pcap_reader_t reader = {0};

    TEST_ASSERT_EQUAL_INT(
        PCAP_OK, pcap_open(&reader, data, sizeof(data))
    );

    TEST_ASSERT_EQUAL_UINT16(5, reader.minor_version);
}


/* Test a capture containing data after the global header */
void test_pcap_open_with_record(void)
{
    uint8_t data[] = {
        /* Global header */
        0xd4, 0xc3, 0xb2, 0xa1,
        0x02, 0x00,
        0x04, 0x00,
        0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00,
        0xff, 0xff, 0x00, 0x00,
        0x01, 0x00, 0x00, 0x00,

        /* Record header */
        0x01, 0x00, 0x00, 0x00,  /* Timestamp seconds */
        0x00, 0x00, 0x00, 0x00,  /* Timestamp microseconds */
        0x0e, 0x00, 0x00, 0x00,  /* Captured length: 14 */
        0x0e, 0x00, 0x00, 0x00,  /* Original length: 14 */

        /* Ethernet frame */
        0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
        0x00, 0x11, 0x22, 0x33, 0x44, 0x55,
        0x86, 0xdd
    };

    pcap_reader_t reader = {0};

    TEST_ASSERT_EQUAL_INT(
        PCAP_OK, pcap_open(&reader, data, sizeof(data))
    );

    /* Opening the capture should not consume any records */
    TEST_ASSERT_EQUAL_UINT(54, reader.length);
    TEST_ASSERT_EQUAL_UINT(PCAP_HEADER_LEN, reader.offset);
    TEST_ASSERT_EQUAL_UINT(0, reader.frame_number);
    TEST_ASSERT_EQUAL_PTR(data, reader.data);
}


/* Test that opening a capture resets the reader state */
void test_pcap_open_reset_reader(void)
{
    uint8_t data[] = {
        0xd4, 0xc3, 0xb2, 0xa1,
        0x02, 0x00,
        0x04, 0x00,
        0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00,
        0xff, 0xff, 0x00, 0x00,
        0x01, 0x00, 0x00, 0x00
    };

    pcap_reader_t reader = {0};

    reader.offset = 100;
    reader.frame_number = 10;
    reader.byte_order = PCAP_BIG_ENDIAN;

    TEST_ASSERT_EQUAL_INT(
        PCAP_OK, pcap_open(&reader, data, sizeof(data))
    );

    TEST_ASSERT_EQUAL_UINT(PCAP_HEADER_LEN, reader.offset);
    TEST_ASSERT_EQUAL_UINT(0, reader.frame_number);
    TEST_ASSERT_EQUAL_INT(PCAP_LITTLE_ENDIAN, reader.byte_order);
}


/* Test that a failed open does not modify the reader */
void test_pcap_open_preserve_reader_on_failure(void)
{
    uint8_t original_data[PCAP_HEADER_LEN] = {0};

    uint8_t data[] = {
        0xd4, 0xc3, 0xb2, 0xa1,
        0x02, 0x00,
        0x04, 0x00,
        0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00,
        0xff, 0xff, 0x00, 0x00,
        0x65, 0x00, 0x00, 0x00   /* Invalid link type */
    };

    pcap_reader_t reader = {
        .data = original_data,
        .length = sizeof(original_data),
        .offset = 24,
        .byte_order = PCAP_BIG_ENDIAN,
        .major_version = 2,
        .minor_version = 4,
        .snaplen = 96,
        .link_type = 1,
        .frame_number = 5
    };

    TEST_ASSERT_EQUAL_INT(
        PCAP_ERR_LINK_TYPE,
        pcap_open(&reader, data, sizeof(data))
    );

    /* Verify that every field remains unchanged */
    TEST_ASSERT_EQUAL_PTR(original_data, reader.data);
    TEST_ASSERT_EQUAL_UINT(sizeof(original_data), reader.length);
    TEST_ASSERT_EQUAL_UINT(24, reader.offset);
    TEST_ASSERT_EQUAL_INT(PCAP_BIG_ENDIAN, reader.byte_order);
    TEST_ASSERT_EQUAL_UINT16(2, reader.major_version);
    TEST_ASSERT_EQUAL_UINT16(4, reader.minor_version);
    TEST_ASSERT_EQUAL_UINT32(96, reader.snaplen);
    TEST_ASSERT_EQUAL_UINT32(1, reader.link_type);
    TEST_ASSERT_EQUAL_UINT(5, reader.frame_number);
}


/* Test that record validation is deferred to pcap_next() */
void test_pcap_open_incomplete_record(void)
{
    uint8_t data[] = {
        /* Valid global header */
        0xd4, 0xc3, 0xb2, 0xa1,
        0x02, 0x00,
        0x04, 0x00,
        0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00,
        0xff, 0xff, 0x00, 0x00,
        0x01, 0x00, 0x00, 0x00,

        /* Incomplete record header */
        0x01, 0x00, 0x00
    };

    pcap_reader_t reader = {0};

    /* Only the global header should be validated */
    TEST_ASSERT_EQUAL_INT(
        PCAP_OK, pcap_open(&reader, data, sizeof(data))
    );

    TEST_ASSERT_EQUAL_UINT(27, reader.length);
    TEST_ASSERT_EQUAL_UINT(PCAP_HEADER_LEN, reader.offset);
    TEST_ASSERT_EQUAL_UINT(0, reader.frame_number);
}

//pcap_next tests

/* Test reading a valid little endian pcap record */
void test_pcap_next_little_endian(void)
{
    uint8_t data[] = {
        /* Global header */
        0xd4, 0xc3, 0xb2, 0xa1,
        0x02, 0x00,
        0x04, 0x00,
        0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00,
        0xff, 0xff, 0x00, 0x00,
        0x01, 0x00, 0x00, 0x00,

        /* Record header */
        0x78, 0x56, 0x34, 0x12,  /* Seconds */
        0x40, 0xe2, 0x01, 0x00,  /* Microseconds: 123456 */
        0x0e, 0x00, 0x00, 0x00,  /* Captured length: 14 */
        0x0e, 0x00, 0x00, 0x00,  /* Original length: 14 */

        /* Ethernet frame */
        0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
        0x00, 0x11, 0x22, 0x33, 0x44, 0x55,
        0x08, 0x00
    };

    pcap_reader_t reader = {0};
    pcap_record_t record = {0};

    TEST_ASSERT_EQUAL_INT(
        PCAP_OK, pcap_open(&reader, data, sizeof(data))
    );

    TEST_ASSERT_EQUAL_INT(
        PCAP_OK, pcap_next(&reader, &record)
    );

    /* Verify the record fields */
    TEST_ASSERT_EQUAL_UINT32(0x12345678, record.ts_sec);
    TEST_ASSERT_EQUAL_UINT32(123456, record.ts_usec);
    TEST_ASSERT_EQUAL_UINT32(14, record.captured_len);
    TEST_ASSERT_EQUAL_UINT32(14, record.original_len);

    /* Verify the frame data */
    TEST_ASSERT_EQUAL_PTR(data + 40, record.data);
    TEST_ASSERT_EQUAL_HEX8_ARRAY(data + 40, record.data, 14);

    /* Verify the updated reader state */
    TEST_ASSERT_EQUAL_UINT(54, reader.offset);
    TEST_ASSERT_EQUAL_UINT(1, reader.frame_number);
}

/* Test reading a valid big endian pcap record */
void test_pcap_next_big_endian(void)
{
    uint8_t data[] = {
        /* Global header */
        0xa1, 0xb2, 0xc3, 0xd4,
        0x00, 0x02,
        0x00, 0x04,
        0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0xff, 0xff,
        0x00, 0x00, 0x00, 0x01,

        /* Record header */
        0x12, 0x34, 0x56, 0x78,  /* Seconds */
        0x00, 0x01, 0xe2, 0x40,  /* Microseconds: 123456 */
        0x00, 0x00, 0x00, 0x0e,  /* Captured length: 14 */
        0x00, 0x00, 0x00, 0x0e,  /* Original length: 14 */

        /* Ethernet frame */
        0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
        0x00, 0x11, 0x22, 0x33, 0x44, 0x55,
        0x08, 0x00
    };

    pcap_reader_t reader = {0};
    pcap_record_t record = {0};

    TEST_ASSERT_EQUAL_INT(
        PCAP_OK, pcap_open(&reader, data, sizeof(data))
    );

    TEST_ASSERT_EQUAL_INT(
        PCAP_OK, pcap_next(&reader, &record)
    );

    /* Verify the record fields */
    TEST_ASSERT_EQUAL_UINT32(0x12345678, record.ts_sec);
    TEST_ASSERT_EQUAL_UINT32(123456, record.ts_usec);
    TEST_ASSERT_EQUAL_UINT32(14, record.captured_len);
    TEST_ASSERT_EQUAL_UINT32(14, record.original_len);

    /* Verify the frame data */
    TEST_ASSERT_EQUAL_PTR(data + 40, record.data);
    TEST_ASSERT_EQUAL_HEX8_ARRAY(data + 40, record.data, 14);

    /* Verify the updated reader state */
    TEST_ASSERT_EQUAL_UINT(54, reader.offset);
    TEST_ASSERT_EQUAL_UINT(1, reader.frame_number);
}

/* Test a NULL reader pointer */
void test_pcap_next_null_reader(void)
{
    pcap_record_t record = {0};

    TEST_ASSERT_EQUAL_INT(
        PCAP_ERR_INVALID_ARGUMENT,
        pcap_next(NULL, &record)
    );
}


/* Test a NULL record pointer */
void test_pcap_next_null_record(void)
{
    pcap_reader_t reader = {0};

    TEST_ASSERT_EQUAL_INT(
        PCAP_ERR_INVALID_ARGUMENT,
        pcap_next(&reader, NULL)
    );
}

/* Test a reader with a NULL data pointer */
void test_pcap_next_null_data(void)
{
    pcap_reader_t reader = {
        .data = NULL,
        .length = PCAP_HEADER_LEN,
        .offset = PCAP_HEADER_LEN,
        .byte_order = PCAP_LITTLE_ENDIAN
    };

    pcap_record_t record = {0};

    TEST_ASSERT_EQUAL_INT(
        PCAP_ERR_INVALID_ARGUMENT,
        pcap_next(&reader, &record)
    );
}

/* Test an offset smaller than the global header length */
void test_pcap_next_offset_before_header(void)
{
    uint8_t data[PCAP_HEADER_LEN] = {0};

    pcap_reader_t reader = {
        .data = data,
        .length = sizeof(data),
        .offset = PCAP_HEADER_LEN - 1,
        .byte_order = PCAP_LITTLE_ENDIAN
    };

    pcap_record_t record = {0};

    TEST_ASSERT_EQUAL_INT(
        PCAP_ERR_INVALID_ARGUMENT,
        pcap_next(&reader, &record)
    );
}

/* Test an offset greater than the capture length */
void test_pcap_next_offset_beyond_length(void)
{
    uint8_t data[PCAP_HEADER_LEN] = {0};

    pcap_reader_t reader = {
        .data = data,
        .length = sizeof(data),
        .offset = sizeof(data) + 1,
        .byte_order = PCAP_LITTLE_ENDIAN
    };

    pcap_record_t record = {0};

    TEST_ASSERT_EQUAL_INT(
        PCAP_ERR_INVALID_ARGUMENT,
        pcap_next(&reader, &record)
    );
}

/* Test a reader with an unsupported byte order */
void test_pcap_next_invalid_byte_order(void)
{
    uint8_t data[PCAP_HEADER_LEN] = {0};

    pcap_reader_t reader = {
        .data = data,
        .length = sizeof(data),
        .offset = PCAP_HEADER_LEN,
        .byte_order = (pcap_byte_order_t)2
    };

    pcap_record_t record = {0};

    TEST_ASSERT_EQUAL_INT(
        PCAP_ERR_INVALID_ARGUMENT,
        pcap_next(&reader, &record)
    );
}

/* Test reaching EOF in a capture containing no records */
void test_pcap_next_empty_capture(void)
{
    uint8_t data[] = {
        0xd4, 0xc3, 0xb2, 0xa1,
        0x02, 0x00,
        0x04, 0x00,
        0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00,
        0xff, 0xff, 0x00, 0x00,
        0x01, 0x00, 0x00, 0x00
    };

    pcap_reader_t reader = {0};
    pcap_record_t record = {0};

    TEST_ASSERT_EQUAL_INT(
        PCAP_OK, pcap_open(&reader, data, sizeof(data))
    );

    TEST_ASSERT_EQUAL_INT(
        PCAP_EOF, pcap_next(&reader, &record)
    );

    /* EOF should not modify the reader */
    TEST_ASSERT_EQUAL_UINT(PCAP_HEADER_LEN, reader.offset);
    TEST_ASSERT_EQUAL_UINT(0, reader.frame_number);
}

/* Test a capture cut off inside a record header */
void test_pcap_next_short_record_header(void)
{
    uint8_t data[] = {
        /* Valid global header */
        0xd4, 0xc3, 0xb2, 0xa1,
        0x02, 0x00,
        0x04, 0x00,
        0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00,
        0xff, 0xff, 0x00, 0x00,
        0x01, 0x00, 0x00, 0x00,

        /* Incomplete record header: 8 of 16 bytes */
        0x01, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00
    };

    pcap_reader_t reader = {0};
    pcap_record_t record = {0};

    TEST_ASSERT_EQUAL_INT(
        PCAP_OK, pcap_open(&reader, data, sizeof(data))
    );

    TEST_ASSERT_EQUAL_INT(
        PCAP_ERR_SHORT_RECORD,
        pcap_next(&reader, &record)
    );

    /* The reader must not advance after an error */
    TEST_ASSERT_EQUAL_UINT(PCAP_HEADER_LEN, reader.offset);
    TEST_ASSERT_EQUAL_UINT(0, reader.frame_number);
}


/* Test a record header that is exactly one byte too short */
void test_pcap_next_record_header_15_bytes(void)
{
    uint8_t data[PCAP_HEADER_LEN + PCAP_RECORD_LEN - 1] = {
        /* Valid global header */
        0xd4, 0xc3, 0xb2, 0xa1,
        0x02, 0x00,
        0x04, 0x00,
        0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00,
        0xff, 0xff, 0x00, 0x00,
        0x01, 0x00, 0x00, 0x00
    };

    pcap_reader_t reader = {0};
    pcap_record_t record = {0};

    TEST_ASSERT_EQUAL_INT(
        PCAP_OK, pcap_open(&reader, data, sizeof(data))
    );

    TEST_ASSERT_EQUAL_INT(
        PCAP_ERR_SHORT_RECORD,
        pcap_next(&reader, &record)
    );

    TEST_ASSERT_EQUAL_UINT(PCAP_HEADER_LEN, reader.offset);
    TEST_ASSERT_EQUAL_UINT(0, reader.frame_number);
}

/* Test a record whose captured length exceeds its original length */
void test_pcap_next_invalid_record_length(void)
{
    uint8_t data[] = {
        /* Global header */
        0xd4, 0xc3, 0xb2, 0xa1,
        0x02, 0x00,
        0x04, 0x00,
        0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00,
        0xff, 0xff, 0x00, 0x00,
        0x01, 0x00, 0x00, 0x00,

        /* Record header */
        0x01, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00,
        0x04, 0x00, 0x00, 0x00,  /* Captured length: 4 */
        0x03, 0x00, 0x00, 0x00,  /* Original length: 3 */

        /* Captured frame data */
        0x11, 0x22, 0x33, 0x44
    };

    pcap_reader_t reader = {0};
    pcap_record_t record = {0};

    TEST_ASSERT_EQUAL_INT(
        PCAP_OK, pcap_open(&reader, data, sizeof(data))
    );

    TEST_ASSERT_EQUAL_INT(
        PCAP_ERR_RECORD_LENGTH,
        pcap_next(&reader, &record)
    );

    TEST_ASSERT_EQUAL_UINT(PCAP_HEADER_LEN, reader.offset);
    TEST_ASSERT_EQUAL_UINT(0, reader.frame_number);
}

/* Test a capture cut off inside the frame data */
void test_pcap_next_short_data(void)
{
    uint8_t data[] = {
        /* Global header */
        0xd4, 0xc3, 0xb2, 0xa1,
        0x02, 0x00,
        0x04, 0x00,
        0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00,
        0xff, 0xff, 0x00, 0x00,
        0x01, 0x00, 0x00, 0x00,

        /* Record header */
        0x01, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00,
        0x04, 0x00, 0x00, 0x00,  /* Captured length: 4 */
        0x04, 0x00, 0x00, 0x00,  /* Original length: 4 */

        /* Only 3 of the 4 claimed bytes are available */
        0x11, 0x22, 0x33
    };

    pcap_reader_t reader = {0};
    pcap_record_t record = {0};

    TEST_ASSERT_EQUAL_INT(
        PCAP_OK, pcap_open(&reader, data, sizeof(data))
    );

    TEST_ASSERT_EQUAL_INT(
        PCAP_ERR_SHORT_DATA,
        pcap_next(&reader, &record)
    );

    TEST_ASSERT_EQUAL_UINT(PCAP_HEADER_LEN, reader.offset);
    TEST_ASSERT_EQUAL_UINT(0, reader.frame_number);
}


/* Test a complete record header with missing frame data */
void test_pcap_next_missing_data(void)
{
    uint8_t data[] = {
        /* Global header */
        0xd4, 0xc3, 0xb2, 0xa1,
        0x02, 0x00,
        0x04, 0x00,
        0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00,
        0xff, 0xff, 0x00, 0x00,
        0x01, 0x00, 0x00, 0x00,

        /* Record header */
        0x01, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00,
        0x0e, 0x00, 0x00, 0x00,  /* Captured length: 14 */
        0x0e, 0x00, 0x00, 0x00   /* Original length: 14 */

        /* No frame data follows */
    };

    pcap_reader_t reader = {0};
    pcap_record_t record = {0};

    TEST_ASSERT_EQUAL_INT(
        PCAP_OK, pcap_open(&reader, data, sizeof(data))
    );

    TEST_ASSERT_EQUAL_INT(
        PCAP_ERR_SHORT_DATA,
        pcap_next(&reader, &record)
    );

    TEST_ASSERT_EQUAL_UINT(PCAP_HEADER_LEN, reader.offset);
    TEST_ASSERT_EQUAL_UINT(0, reader.frame_number);
}

/* Test a record claiming UINT32_MAX captured bytes */
void test_pcap_next_maximum_record_length(void)
{
    uint8_t data[] = {
        /* Global header */
        0xd4, 0xc3, 0xb2, 0xa1,
        0x02, 0x00,
        0x04, 0x00,
        0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00,
        0xff, 0xff, 0x00, 0x00,
        0x01, 0x00, 0x00, 0x00,

        /* Record header */
        0x01, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00,
        0xff, 0xff, 0xff, 0xff,  /* Captured length */
        0xff, 0xff, 0xff, 0xff   /* Original length */
    };

    pcap_reader_t reader = {0};
    pcap_record_t record = {0};

    TEST_ASSERT_EQUAL_INT(
        PCAP_OK, pcap_open(&reader, data, sizeof(data))
    );

    TEST_ASSERT_EQUAL_INT(
        PCAP_ERR_SHORT_DATA,
        pcap_next(&reader, &record)
    );

    TEST_ASSERT_EQUAL_UINT(PCAP_HEADER_LEN, reader.offset);
    TEST_ASSERT_EQUAL_UINT(0, reader.frame_number);
}

/* Test a frame shortened by the capture snaplen */
void test_pcap_next_snaplen(void)
{
    uint8_t data[PCAP_HEADER_LEN + PCAP_RECORD_LEN + 96] = {
        /* Global header */
        0xd4, 0xc3, 0xb2, 0xa1,
        0x02, 0x00,
        0x04, 0x00,
        0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00,
        0x60, 0x00, 0x00, 0x00,  /* Snaplen: 96 */
        0x01, 0x00, 0x00, 0x00,

        /* Record header */
        0x01, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00,
        0x60, 0x00, 0x00, 0x00,  /* Captured length: 96 */
        0xdc, 0x05, 0x00, 0x00   /* Original length: 1500 */

        /* Remaining 96 bytes are initialized to zero */
    };

    pcap_reader_t reader = {0};
    pcap_record_t record = {0};

    TEST_ASSERT_EQUAL_INT(
        PCAP_OK, pcap_open(&reader, data, sizeof(data))
    );

    TEST_ASSERT_EQUAL_INT(
        PCAP_OK, pcap_next(&reader, &record)
    );

    TEST_ASSERT_EQUAL_UINT32(96, record.captured_len);
    TEST_ASSERT_EQUAL_UINT32(1500, record.original_len);
    TEST_ASSERT_EQUAL_PTR(data + 40, record.data);

    /* Advance using captured length, not original length */
    TEST_ASSERT_EQUAL_UINT(136, reader.offset);
    TEST_ASSERT_EQUAL_UINT(1, reader.frame_number);

    TEST_ASSERT_EQUAL_INT(
        PCAP_EOF, pcap_next(&reader, &record)
    );
}

/* Test a record containing zero captured bytes */
void test_pcap_next_zero_length_frame(void)
{
    uint8_t data[] = {
        /* Global header */
        0xd4, 0xc3, 0xb2, 0xa1,
        0x02, 0x00,
        0x04, 0x00,
        0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00,
        0xff, 0xff, 0x00, 0x00,
        0x01, 0x00, 0x00, 0x00,

        /* Record header */
        0x01, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00,  /* Captured length: 0 */
        0x3c, 0x00, 0x00, 0x00   /* Original length: 60 */
    };

    pcap_reader_t reader = {0};
    pcap_record_t record = {0};

    TEST_ASSERT_EQUAL_INT(
        PCAP_OK, pcap_open(&reader, data, sizeof(data))
    );

    TEST_ASSERT_EQUAL_INT(
        PCAP_OK, pcap_next(&reader, &record)
    );

    TEST_ASSERT_EQUAL_UINT32(0, record.captured_len);
    TEST_ASSERT_EQUAL_UINT32(60, record.original_len);

    /* Pointer is one past the end and must not be dereferenced */
    TEST_ASSERT_EQUAL_PTR(data + sizeof(data), record.data);

    TEST_ASSERT_EQUAL_UINT(40, reader.offset);
    TEST_ASSERT_EQUAL_UINT(1, reader.frame_number);

    TEST_ASSERT_EQUAL_INT(
        PCAP_EOF, pcap_next(&reader, &record)
    );
}

/* Test reading multiple records from the same capture */
void test_pcap_next_multiple_records(void)
{
    uint8_t data[] = {
        /* Global header */
        0xd4, 0xc3, 0xb2, 0xa1,
        0x02, 0x00,
        0x04, 0x00,
        0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00,
        0xff, 0xff, 0x00, 0x00,
        0x01, 0x00, 0x00, 0x00,

        /* First record header */
        0x01, 0x00, 0x00, 0x00,  /* Seconds: 1 */
        0x0a, 0x00, 0x00, 0x00,  /* Microseconds: 10 */
        0x04, 0x00, 0x00, 0x00,  /* Captured length: 4 */
        0x08, 0x00, 0x00, 0x00,  /* Original length: 8 */

        /* First record data */
        0x11, 0x22, 0x33, 0x44,

        /* Second record header */
        0x02, 0x00, 0x00, 0x00,  /* Seconds: 2 */
        0x14, 0x00, 0x00, 0x00,  /* Microseconds: 20 */
        0x03, 0x00, 0x00, 0x00,  /* Captured length: 3 */
        0x03, 0x00, 0x00, 0x00,  /* Original length: 3 */

        /* Second record data */
        0x55, 0x66, 0x77
    };

    uint8_t expected_first[] = {0x11, 0x22, 0x33, 0x44};
    uint8_t expected_second[] = {0x55, 0x66, 0x77};

    pcap_reader_t reader = {0};
    pcap_record_t record = {0};

    TEST_ASSERT_EQUAL_INT(
        PCAP_OK, pcap_open(&reader, data, sizeof(data))
    );

    /* Read the first record */
    TEST_ASSERT_EQUAL_INT(
        PCAP_OK, pcap_next(&reader, &record)
    );

    TEST_ASSERT_EQUAL_UINT32(1, record.ts_sec);
    TEST_ASSERT_EQUAL_UINT32(10, record.ts_usec);
    TEST_ASSERT_EQUAL_UINT32(4, record.captured_len);
    TEST_ASSERT_EQUAL_UINT32(8, record.original_len);
    TEST_ASSERT_EQUAL_PTR(data + 40, record.data);

    TEST_ASSERT_EQUAL_HEX8_ARRAY(
        expected_first, record.data, 4
    );

    TEST_ASSERT_EQUAL_UINT(44, reader.offset);
    TEST_ASSERT_EQUAL_UINT(1, reader.frame_number);

    /* Read the second record */
    TEST_ASSERT_EQUAL_INT(
        PCAP_OK, pcap_next(&reader, &record)
    );

    TEST_ASSERT_EQUAL_UINT32(2, record.ts_sec);
    TEST_ASSERT_EQUAL_UINT32(20, record.ts_usec);
    TEST_ASSERT_EQUAL_UINT32(3, record.captured_len);
    TEST_ASSERT_EQUAL_UINT32(3, record.original_len);
    TEST_ASSERT_EQUAL_PTR(data + 60, record.data);

    TEST_ASSERT_EQUAL_HEX8_ARRAY(
        expected_second, record.data, 3
    );

    TEST_ASSERT_EQUAL_UINT(63, reader.offset);
    TEST_ASSERT_EQUAL_UINT(2, reader.frame_number);

    /* Verify that the end of the capture has been reached */
    TEST_ASSERT_EQUAL_INT(
        PCAP_EOF, pcap_next(&reader, &record)
    );

    TEST_ASSERT_EQUAL_UINT(63, reader.offset);
    TEST_ASSERT_EQUAL_UINT(2, reader.frame_number);

    /* Repeated calls should continue returning EOF */
    TEST_ASSERT_EQUAL_INT(
        PCAP_EOF, pcap_next(&reader, &record)
    );

    TEST_ASSERT_EQUAL_UINT(63, reader.offset);
    TEST_ASSERT_EQUAL_UINT(2, reader.frame_number);
}

/* Test that a failed read preserves the reader and record */
void test_pcap_next_preserve_state_on_failure(void)
{
    uint8_t data[] = {
        /* Global header */
        0xd4, 0xc3, 0xb2, 0xa1,
        0x02, 0x00,
        0x04, 0x00,
        0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00,
        0xff, 0xff, 0x00, 0x00,
        0x01, 0x00, 0x00, 0x00,

        /* First record header */
        0x01, 0x00, 0x00, 0x00,
        0x0a, 0x00, 0x00, 0x00,
        0x02, 0x00, 0x00, 0x00,
        0x02, 0x00, 0x00, 0x00,

        /* Complete first record data */
        0x11, 0x22,

        /* Second record header */
        0x02, 0x00, 0x00, 0x00,
        0x14, 0x00, 0x00, 0x00,
        0x04, 0x00, 0x00, 0x00,
        0x04, 0x00, 0x00, 0x00,

        /* Incomplete second record data */
        0x33, 0x44
    };

    pcap_reader_t reader = {0};
    pcap_record_t record = {0};

    TEST_ASSERT_EQUAL_INT(
        PCAP_OK, pcap_open(&reader, data, sizeof(data))
    );

    /* Successfully read the first record */
    TEST_ASSERT_EQUAL_INT(
        PCAP_OK, pcap_next(&reader, &record)
    );

    TEST_ASSERT_EQUAL_UINT(42, reader.offset);
    TEST_ASSERT_EQUAL_UINT(1, reader.frame_number);

    /* Save the successful record and reader state */
    pcap_record_t previous_record = record;
    size_t previous_offset = reader.offset;
    size_t previous_frame_number = reader.frame_number;

    /* Attempt to read the incomplete second record */
    TEST_ASSERT_EQUAL_INT(
        PCAP_ERR_SHORT_DATA,
        pcap_next(&reader, &record)
    );

    /* Verify that the reader has not advanced */
    TEST_ASSERT_EQUAL_UINT(previous_offset, reader.offset);
    TEST_ASSERT_EQUAL_UINT(previous_frame_number,
                           reader.frame_number);

    /* Verify that the previous record remains unchanged */
    TEST_ASSERT_EQUAL_UINT32(previous_record.ts_sec,
                             record.ts_sec);

    TEST_ASSERT_EQUAL_UINT32(previous_record.ts_usec,
                             record.ts_usec);

    TEST_ASSERT_EQUAL_UINT32(previous_record.captured_len,
                             record.captured_len);

    TEST_ASSERT_EQUAL_UINT32(previous_record.original_len,
                             record.original_len);

    TEST_ASSERT_EQUAL_PTR(previous_record.data, record.data);

    /* The failing record is frame 2 */
    TEST_ASSERT_EQUAL_UINT(2, reader.frame_number + 1);
}

/* Test a record with invalid lengths and missing frame data */
void test_pcap_next_error_precedence(void)
{
    uint8_t data[] = {
        /* Global header */
        0xd4, 0xc3, 0xb2, 0xa1,
        0x02, 0x00,
        0x04, 0x00,
        0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00,
        0xff, 0xff, 0x00, 0x00,
        0x01, 0x00, 0x00, 0x00,

        /* Record header */
        0x01, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00,
        0x04, 0x00, 0x00, 0x00,  /* Captured length: 4 */
        0x02, 0x00, 0x00, 0x00   /* Original length: 2 */

        /* Missing frame data */
    };

    pcap_reader_t reader = {0};
    pcap_record_t record = {0};

    TEST_ASSERT_EQUAL_INT(
        PCAP_OK, pcap_open(&reader, data, sizeof(data))
    );

    TEST_ASSERT_EQUAL_INT(
        PCAP_ERR_RECORD_LENGTH,
        pcap_next(&reader, &record)
    );

    TEST_ASSERT_EQUAL_UINT(PCAP_HEADER_LEN, reader.offset);
    TEST_ASSERT_EQUAL_UINT(0, reader.frame_number);
}

//pcap_error tests

/* Test a successful operation */
void test_pcap_error_ok(void)
{
    TEST_ASSERT_EQUAL_STRING(
        "success",
        pcap_error(PCAP_OK)
    );
}


/* Test reaching the end of the capture */
void test_pcap_error_eof(void)
{
    TEST_ASSERT_EQUAL_STRING(
        "end of capture",
        pcap_error(PCAP_EOF)
    );
}


/* Test an invalid function argument */
void test_pcap_error_invalid_argument(void)
{
    TEST_ASSERT_EQUAL_STRING(
        "invalid argument",
        pcap_error(PCAP_ERR_INVALID_ARGUMENT)
    );
}


/* Test an incomplete pcap file header */
void test_pcap_error_short_header(void)
{
    TEST_ASSERT_EQUAL_STRING(
        "incomplete pcap file header",
        pcap_error(PCAP_ERR_SHORT_HEADER)
    );
}


/* Test an invalid pcap magic number */
void test_pcap_error_magic(void)
{
    TEST_ASSERT_EQUAL_STRING(
        "invalid pcap magic number",
        pcap_error(PCAP_ERR_MAGIC)
    );
}


/* Test an unsupported pcapng file */
void test_pcap_error_pcapng(void)
{
    TEST_ASSERT_EQUAL_STRING(
        "pcapng format is not supported",
        pcap_error(PCAP_ERR_PCAPNG)
    );
}


/* Test an unsupported pcap major version */
void test_pcap_error_version(void)
{
    TEST_ASSERT_EQUAL_STRING(
        "unsupported pcap major version",
        pcap_error(PCAP_ERR_VERSION)
    );
}


/* Test an unsupported link type */
void test_pcap_error_link_type(void)
{
    TEST_ASSERT_EQUAL_STRING(
        "unsupported pcap link type",
        pcap_error(PCAP_ERR_LINK_TYPE)
    );
}


/* Test an incomplete record header */
void test_pcap_error_short_record(void)
{
    TEST_ASSERT_EQUAL_STRING(
        "incomplete record header",
        pcap_error(PCAP_ERR_SHORT_RECORD)
    );
}


/* Test incomplete record data */
void test_pcap_error_short_data(void)
{
    TEST_ASSERT_EQUAL_STRING(
        "incomplete record data",
        pcap_error(PCAP_ERR_SHORT_DATA)
    );
}


/* Test a captured length greater than the original length */
void test_pcap_error_record_length(void)
{
    TEST_ASSERT_EQUAL_STRING(
        "captured length exceeds original length",
        pcap_error(PCAP_ERR_RECORD_LENGTH)
    );
}


/* Test an unrecognized status to cover the default case */
void test_pcap_error_unknown_status(void)
{
    TEST_ASSERT_EQUAL_STRING(
        "unknown error",
        pcap_error((pcap_status_t)99)
    );
}

//parse_ethernet tests

/* Test parsing a valid Ethernet header containing IPv4 */
void test_parse_ethernet_ipv4(void)
{
    uint8_t data[] = {
        0x00, 0x22, 0x5f, 0x4d, 0x5e, 0x6f,  /* Destination MAC */
        0x00, 0x11, 0x22, 0x33, 0x44, 0x55,  /* Source MAC */
        0x08, 0x00                           /* EtherType: IPv4 */
    };

    uint8_t expected_dst[] = {
        0x00, 0x22, 0x5f, 0x4d, 0x5e, 0x6f
    };

    uint8_t expected_src[] = {
        0x00, 0x11, 0x22, 0x33, 0x44, 0x55
    };

    ethernet_header_t header = {0};

    TEST_ASSERT_TRUE(
        parse_ethernet(data, sizeof(data), &header)
    );

    TEST_ASSERT_EQUAL_HEX8_ARRAY(
        expected_dst, header.dst_mac, MAC_ADDR_LEN
    );

    TEST_ASSERT_EQUAL_HEX8_ARRAY(
        expected_src, header.src_mac, MAC_ADDR_LEN
    );

    TEST_ASSERT_EQUAL_HEX16(ETHERTYPE_IPV4, header.ethertype);
}

/* Test parsing a valid Ethernet header containing ARP */
void test_parse_ethernet_arp(void)
{
    uint8_t data[] = {
        0xff, 0xff, 0xff, 0xff, 0xff, 0xff,  /* Broadcast MAC */
        0x00, 0x11, 0x22, 0x33, 0x44, 0x55,  /* Source MAC */
        0x08, 0x06                           /* EtherType: ARP */
    };

    uint8_t expected_dst[] = {
        0xff, 0xff, 0xff, 0xff, 0xff, 0xff
    };

    uint8_t expected_src[] = {
        0x00, 0x11, 0x22, 0x33, 0x44, 0x55
    };

    ethernet_header_t header = {0};

    TEST_ASSERT_TRUE(
        parse_ethernet(data, sizeof(data), &header)
    );

    TEST_ASSERT_EQUAL_HEX8_ARRAY(
        expected_dst, header.dst_mac, MAC_ADDR_LEN
    );

    TEST_ASSERT_EQUAL_HEX8_ARRAY(
        expected_src, header.src_mac, MAC_ADDR_LEN
    );

    TEST_ASSERT_EQUAL_HEX16(ETHERTYPE_ARP, header.ethertype);
}

/* Test parsing an Ethernet header containing IPv6 */
void test_parse_ethernet_ipv6(void)
{
    uint8_t data[] = {
        0x00, 0x22, 0x5f, 0x4d, 0x5e, 0x6f,
        0x00, 0x11, 0x22, 0x33, 0x44, 0x55,
        0x86, 0xdd  /* EtherType: IPv6 */
    };

    ethernet_header_t header = {0};

    TEST_ASSERT_TRUE(
        parse_ethernet(data, sizeof(data), &header)
    );

    TEST_ASSERT_EQUAL_HEX16(0x86dd, header.ethertype);
}


/* Test parsing an unrecognized EtherType */
void test_parse_ethernet_unknown_type(void)
{
    uint8_t data[] = {
        0x00, 0x22, 0x5f, 0x4d, 0x5e, 0x6f,
        0x00, 0x11, 0x22, 0x33, 0x44, 0x55,
        0xff, 0xff
    };

    ethernet_header_t header = {0};

    TEST_ASSERT_TRUE(
        parse_ethernet(data, sizeof(data), &header)
    );

    TEST_ASSERT_EQUAL_HEX16(0xffff, header.ethertype);
}

/* Test a NULL input data pointer */
void test_parse_ethernet_null_data(void)
{
    ethernet_header_t header = {0};

    TEST_ASSERT_FALSE(
        parse_ethernet(NULL, ETHERNET_HEADER_LEN, &header)
    );
}


/* Test a NULL output header pointer */
void test_parse_ethernet_null_header(void)
{
    uint8_t data[ETHERNET_HEADER_LEN] = {0};

    TEST_ASSERT_FALSE(
        parse_ethernet(data, sizeof(data), NULL)
    );
}

/* Test an Ethernet header that is one byte too short */
void test_parse_ethernet_short_header(void)
{
    uint8_t data[] = {
        0x00, 0x22, 0x5f, 0x4d, 0x5e, 0x6f,
        0x00, 0x11, 0x22, 0x33, 0x44, 0x55,
        0x08  /* Incomplete EtherType */
    };

    ethernet_header_t header = {0};

    TEST_ASSERT_FALSE(
        parse_ethernet(data, sizeof(data), &header)
    );
}


/* Test a frame containing zero captured bytes */
void test_parse_ethernet_zero_length(void)
{
    uint8_t data[1] = {0};
    ethernet_header_t header = {0};

    TEST_ASSERT_FALSE(
        parse_ethernet(data, 0, &header)
    );
}


/* Test a frame truncated inside the destination MAC address */
void test_parse_ethernet_incomplete_mac(void)
{
    uint8_t data[] = {
        0x00, 0x22, 0x5f
    };

    ethernet_header_t header = {0};

    TEST_ASSERT_FALSE(
        parse_ethernet(data, sizeof(data), &header)
    );
}

/* Test an Ethernet header followed by payload bytes */
void test_parse_ethernet_with_payload(void)
{
    uint8_t data[] = {
        /* Ethernet header */
        0x00, 0x22, 0x5f, 0x4d, 0x5e, 0x6f,
        0x00, 0x11, 0x22, 0x33, 0x44, 0x55,
        0x08, 0x00,

        /* Additional payload bytes */
        0x45, 0x00, 0x00, 0x28,
        0x12, 0x34, 0x56, 0x78
    };

    uint8_t expected_dst[] = {
        0x00, 0x22, 0x5f, 0x4d, 0x5e, 0x6f
    };

    uint8_t expected_src[] = {
        0x00, 0x11, 0x22, 0x33, 0x44, 0x55
    };

    ethernet_header_t header = {0};

    TEST_ASSERT_TRUE(
        parse_ethernet(data, sizeof(data), &header)
    );

    TEST_ASSERT_EQUAL_HEX8_ARRAY(
        expected_dst, header.dst_mac, MAC_ADDR_LEN
    );

    TEST_ASSERT_EQUAL_HEX8_ARRAY(
        expected_src, header.src_mac, MAC_ADDR_LEN
    );

    TEST_ASSERT_EQUAL_HEX16(ETHERTYPE_IPV4, header.ethertype);
}

/* Test parsing a padded Ethernet frame */
void test_parse_ethernet_padding(void)
{
    uint8_t data[60] = {
        /* Ethernet header: 14 bytes */
        0x00, 0x22, 0x5f, 0x4d, 0x5e, 0x6f,
        0x00, 0x11, 0x22, 0x33, 0x44, 0x55,
        0x08, 0x00,

        /* IPv4 header: 20 bytes */
        0x45, 0x00, 0x00, 0x28,
        0x00, 0x00, 0x00, 0x00,
        0x40, 0x06, 0xf9, 0x7c,
        0xc0, 0xa8, 0x01, 0x01,
        0xc0, 0xa8, 0x01, 0x02

        /* Remaining TCP header and padding initialized to zero */
    };

    ethernet_header_t header = {0};

    TEST_ASSERT_TRUE(
        parse_ethernet(data, sizeof(data), &header)
    );

    TEST_ASSERT_EQUAL_HEX16(ETHERTYPE_IPV4, header.ethertype);
}

/* Test that a malformed frame does not modify the output header */
void test_parse_ethernet_preserve_header_on_failure(void)
{
    uint8_t data[ETHERNET_HEADER_LEN - 1] = {0};

    ethernet_header_t header = {
        .dst_mac = {0x00, 0x11, 0x22, 0x33, 0x44, 0x55},
        .src_mac = {0x66, 0x77, 0x88, 0x99, 0xaa, 0xbb},
        .ethertype = ETHERTYPE_ARP
    };

    ethernet_header_t previous_header = header;

    TEST_ASSERT_FALSE(
        parse_ethernet(data, sizeof(data), &header)
    );

    TEST_ASSERT_EQUAL_HEX8_ARRAY(
        previous_header.dst_mac,
        header.dst_mac,
        MAC_ADDR_LEN
    );

    TEST_ASSERT_EQUAL_HEX8_ARRAY(
        previous_header.src_mac,
        header.src_mac,
        MAC_ADDR_LEN
    );

    TEST_ASSERT_EQUAL_HEX16(
        previous_header.ethertype,
        header.ethertype
    );
}

//parse_arp tests

/* Test parsing a valid ARP request */
void test_parse_arp_request(void)
{
    uint8_t data[] = {
        0x00, 0x01,                          /* Hardware type: Ethernet */
        0x08, 0x00,                          /* Protocol type: IPv4 */
        0x06,                                /* Hardware address length */
        0x04,                                /* Protocol address length */
        0x00, 0x01,                          /* Opcode: Request */
        0x00, 0x11, 0x22, 0x33, 0x44, 0x55,  /* Sender MAC */
        0x44, 0x55, 0x02, 0x65,              /* Sender IP: 68.85.2.101 */
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00,  /* Target MAC */
        0x44, 0x55, 0x02, 0x01               /* Target IP: 68.85.2.1 */
    };

    uint8_t expected_sender_mac[] = {
        0x00, 0x11, 0x22, 0x33, 0x44, 0x55
    };

    uint8_t expected_target_mac[] = {
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00
    };

    arp_header_t header = {0};

    TEST_ASSERT_TRUE(
        parse_arp(data, sizeof(data), &header)
    );

    TEST_ASSERT_EQUAL_UINT16(ARP_HW_ETHERNET, header.hardware_type);
    TEST_ASSERT_EQUAL_HEX16(ETHERTYPE_IPV4, header.protocol_type);
    TEST_ASSERT_EQUAL_UINT8(6, header.hardware_len);
    TEST_ASSERT_EQUAL_UINT8(4, header.protocol_len);
    TEST_ASSERT_EQUAL_UINT16(ARP_REQUEST, header.opcode);

    TEST_ASSERT_EQUAL_HEX8_ARRAY(
        expected_sender_mac, header.sender_mac, MAC_ADDR_LEN
    );

    TEST_ASSERT_EQUAL_HEX32(0x44550265, header.sender_ip);

    TEST_ASSERT_EQUAL_HEX8_ARRAY(
        expected_target_mac, header.target_mac, MAC_ADDR_LEN
    );

    TEST_ASSERT_EQUAL_HEX32(0x44550201, header.target_ip);
}

/* Test parsing a valid ARP reply */
void test_parse_arp_reply(void)
{
    uint8_t data[] = {
        0x00, 0x01,                          /* Hardware type: Ethernet */
        0x08, 0x00,                          /* Protocol type: IPv4 */
        0x06,                                /* Hardware address length */
        0x04,                                /* Protocol address length */
        0x00, 0x02,                          /* Opcode: Reply */
        0x00, 0x22, 0x5f, 0x4d, 0x5e, 0x6f,  /* Sender MAC */
        0x44, 0x55, 0x02, 0x01,              /* Sender IP: 68.85.2.1 */
        0x00, 0x11, 0x22, 0x33, 0x44, 0x55,  /* Target MAC */
        0x44, 0x55, 0x02, 0x65               /* Target IP: 68.85.2.101 */
    };

    uint8_t expected_sender_mac[] = {
        0x00, 0x22, 0x5f, 0x4d, 0x5e, 0x6f
    };

    uint8_t expected_target_mac[] = {
        0x00, 0x11, 0x22, 0x33, 0x44, 0x55
    };

    arp_header_t header = {0};

    TEST_ASSERT_TRUE(
        parse_arp(data, sizeof(data), &header)
    );

    TEST_ASSERT_EQUAL_UINT16(ARP_HW_ETHERNET, header.hardware_type);
    TEST_ASSERT_EQUAL_HEX16(ETHERTYPE_IPV4, header.protocol_type);
    TEST_ASSERT_EQUAL_UINT8(6, header.hardware_len);
    TEST_ASSERT_EQUAL_UINT8(4, header.protocol_len);
    TEST_ASSERT_EQUAL_UINT16(ARP_REPLY, header.opcode);

    TEST_ASSERT_EQUAL_HEX8_ARRAY(
        expected_sender_mac, header.sender_mac, MAC_ADDR_LEN
    );

    TEST_ASSERT_EQUAL_HEX32(0x44550201, header.sender_ip);

    TEST_ASSERT_EQUAL_HEX8_ARRAY(
        expected_target_mac, header.target_mac, MAC_ADDR_LEN
    );

    TEST_ASSERT_EQUAL_HEX32(0x44550265, header.target_ip);
}

/* Test parsing an ARP message with an unrecognized opcode */
void test_parse_arp_unknown_opcode(void)
{
    uint8_t data[] = {
        0x00, 0x01,
        0x08, 0x00,
        0x06,
        0x04,
        0x12, 0x34,                          /* Opcode: 4660 */
        0x00, 0x11, 0x22, 0x33, 0x44, 0x55,
        0xc0, 0xa8, 0x01, 0x01,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0xc0, 0xa8, 0x01, 0x02
    };

    arp_header_t header = {0};

    TEST_ASSERT_TRUE(
        parse_arp(data, sizeof(data), &header)
    );

    TEST_ASSERT_EQUAL_UINT16(4660, header.opcode);
}

/* Test a NULL input data pointer */
void test_parse_arp_null_data(void)
{
    arp_header_t header = {0};

    TEST_ASSERT_FALSE(
        parse_arp(NULL, ARP_HEADER_LEN, &header)
    );
}


/* Test a NULL output header pointer */
void test_parse_arp_null_header(void)
{
    uint8_t data[ARP_HEADER_LEN] = {0};

    TEST_ASSERT_FALSE(
        parse_arp(data, sizeof(data), NULL)
    );
}

/* Test an ARP header that is exactly one byte too short */
void test_parse_arp_short_header(void)
{
    uint8_t data[] = {
        0x00, 0x01,
        0x08, 0x00,
        0x06,
        0x04,
        0x00, 0x01,
        0x00, 0x11, 0x22, 0x33, 0x44, 0x55,
        0xc0, 0xa8, 0x01, 0x01,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0xc0, 0xa8, 0x01                    /* Incomplete target IP */
    };

    arp_header_t header = {0};

    TEST_ASSERT_FALSE(
        parse_arp(data, sizeof(data), &header)
    );
}


/* Test an ARP message containing zero captured bytes */
void test_parse_arp_zero_length(void)
{
    uint8_t data[1] = {0};
    arp_header_t header = {0};

    TEST_ASSERT_FALSE(
        parse_arp(data, 0, &header)
    );
}


/* Test an ARP message truncated inside the fixed header */
void test_parse_arp_incomplete_fixed_header(void)
{
    uint8_t data[] = {
        0x00, 0x01,
        0x08, 0x00,
        0x06
    };

    arp_header_t header = {0};

    TEST_ASSERT_FALSE(
        parse_arp(data, sizeof(data), &header)
    );
}

/* Test an unsupported ARP hardware type */
void test_parse_arp_invalid_hardware_type(void)
{
    uint8_t data[] = {
        0x00, 0x02,                          /* Invalid hardware type */
        0x08, 0x00,
        0x06,
        0x04,
        0x00, 0x01,
        0x00, 0x11, 0x22, 0x33, 0x44, 0x55,
        0xc0, 0xa8, 0x01, 0x01,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0xc0, 0xa8, 0x01, 0x02
    };

    arp_header_t header = {0};

    TEST_ASSERT_FALSE(
        parse_arp(data, sizeof(data), &header)
    );
}

/* Test an unsupported ARP protocol type */
void test_parse_arp_invalid_protocol_type(void)
{
    uint8_t data[] = {
        0x00, 0x01,
        0x86, 0xdd,                          /* Invalid protocol: IPv6 */
        0x06,
        0x04,
        0x00, 0x01,
        0x00, 0x11, 0x22, 0x33, 0x44, 0x55,
        0xc0, 0xa8, 0x01, 0x01,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0xc0, 0xa8, 0x01, 0x02
    };

    arp_header_t header = {0};

    TEST_ASSERT_FALSE(
        parse_arp(data, sizeof(data), &header)
    );
}

/* Test an invalid hardware address length */
void test_parse_arp_invalid_hardware_len(void)
{
    uint8_t data[] = {
        0x00, 0x01,
        0x08, 0x00,
        0x05,                                /* Invalid hardware length */
        0x04,
        0x00, 0x01,
        0x00, 0x11, 0x22, 0x33, 0x44, 0x55,
        0xc0, 0xa8, 0x01, 0x01,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0xc0, 0xa8, 0x01, 0x02
    };

    arp_header_t header = {0};

    TEST_ASSERT_FALSE(
        parse_arp(data, sizeof(data), &header)
    );
}

/* Test an invalid protocol address length */
void test_parse_arp_invalid_protocol_len(void)
{
    uint8_t data[] = {
        0x00, 0x01,
        0x08, 0x00,
        0x06,
        0x05,                                /* Invalid protocol length */
        0x00, 0x01,
        0x00, 0x11, 0x22, 0x33, 0x44, 0x55,
        0xc0, 0xa8, 0x01, 0x01,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0xc0, 0xa8, 0x01, 0x02
    };

    arp_header_t header = {0};

    TEST_ASSERT_FALSE(
        parse_arp(data, sizeof(data), &header)
    );
}

/* Test parsing an ARP message followed by Ethernet padding */
void test_parse_arp_padding(void)
{
    uint8_t data[46] = {
        /* ARP header: 28 bytes */
        0x00, 0x01,
        0x08, 0x00,
        0x06,
        0x04,
        0x00, 0x02,
        0x00, 0x22, 0x5f, 0x4d, 0x5e, 0x6f,
        0x44, 0x55, 0x02, 0x01,
        0x00, 0x11, 0x22, 0x33, 0x44, 0x55,
        0x44, 0x55, 0x02, 0x65,

        /* Ethernet padding: 18 bytes */
        0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
        0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
        0xff, 0xff, 0xff, 0xff, 0xff, 0xff
    };

    uint8_t expected_sender_mac[] = {
        0x00, 0x22, 0x5f, 0x4d, 0x5e, 0x6f
    };

    uint8_t expected_target_mac[] = {
        0x00, 0x11, 0x22, 0x33, 0x44, 0x55
    };

    arp_header_t header = {0};

    TEST_ASSERT_TRUE(
        parse_arp(data, sizeof(data), &header)
    );

    TEST_ASSERT_EQUAL_UINT16(ARP_REPLY, header.opcode);
    TEST_ASSERT_EQUAL_HEX32(0x44550201, header.sender_ip);
    TEST_ASSERT_EQUAL_HEX32(0x44550265, header.target_ip);

    TEST_ASSERT_EQUAL_HEX8_ARRAY(
        expected_sender_mac, header.sender_mac, MAC_ADDR_LEN
    );

    TEST_ASSERT_EQUAL_HEX8_ARRAY(
        expected_target_mac, header.target_mac, MAC_ADDR_LEN
    );
}

/* Test the minimum and maximum IPv4 address values */
void test_parse_arp_ip_boundaries(void)
{
    uint8_t data[] = {
        0x00, 0x01,
        0x08, 0x00,
        0x06,
        0x04,
        0x00, 0x01,
        0x00, 0x11, 0x22, 0x33, 0x44, 0x55,
        0x00, 0x00, 0x00, 0x00,              /* Sender IP: 0.0.0.0 */
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0xff, 0xff, 0xff, 0xff               /* Target IP: 255.255.255.255 */
    };

    arp_header_t header = {0};

    TEST_ASSERT_TRUE(
        parse_arp(data, sizeof(data), &header)
    );

    TEST_ASSERT_EQUAL_HEX32(0x00000000, header.sender_ip);
    TEST_ASSERT_EQUAL_HEX32(0xffffffff, header.target_ip);
}

/* Test that a malformed ARP message does not modify the output */
void test_parse_arp_preserve_header_on_failure(void)
{
    uint8_t data[] = {
        0x00, 0x01,
        0x08, 0x00,
        0x06,
        0x05,                                /* Invalid protocol length */
        0x00, 0x01,
        0x00, 0x11, 0x22, 0x33, 0x44, 0x55,
        0xc0, 0xa8, 0x01, 0x01,
        0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
        0xc0, 0xa8, 0x01, 0x02
    };

    arp_header_t header = {
        .hardware_type = ARP_HW_ETHERNET,
        .protocol_type = ETHERTYPE_IPV4,
        .hardware_len = 6,
        .protocol_len = 4,
        .opcode = ARP_REPLY,
        .sender_mac = {0x00, 0x22, 0x5f, 0x4d, 0x5e, 0x6f},
        .sender_ip = 0x44550201,
        .target_mac = {0x00, 0x11, 0x22, 0x33, 0x44, 0x55},
        .target_ip = 0x44550265
    };

    arp_header_t previous_header = header;

    TEST_ASSERT_FALSE(
        parse_arp(data, sizeof(data), &header)
    );

    /* Verify that every field remains unchanged */
    TEST_ASSERT_EQUAL_UINT16(
        previous_header.hardware_type, header.hardware_type
    );

    TEST_ASSERT_EQUAL_HEX16(
        previous_header.protocol_type, header.protocol_type
    );

    TEST_ASSERT_EQUAL_UINT8(
        previous_header.hardware_len, header.hardware_len
    );

    TEST_ASSERT_EQUAL_UINT8(
        previous_header.protocol_len, header.protocol_len
    );

    TEST_ASSERT_EQUAL_UINT16(
        previous_header.opcode, header.opcode
    );

    TEST_ASSERT_EQUAL_HEX8_ARRAY(
        previous_header.sender_mac,
        header.sender_mac,
        MAC_ADDR_LEN
    );

    TEST_ASSERT_EQUAL_HEX32(
        previous_header.sender_ip, header.sender_ip
    );

    TEST_ASSERT_EQUAL_HEX8_ARRAY(
        previous_header.target_mac,
        header.target_mac,
        MAC_ADDR_LEN
    );

    TEST_ASSERT_EQUAL_HEX32(
        previous_header.target_ip, header.target_ip
    );
}

// parse_ipv4 tests

/* Test parsing a valid IPv4 header without options */
void test_parse_ipv4_valid_header(void)
{
    uint8_t data[40] = {
        0x45,                    /* Version: 4, IHL: 5 */
        0x10,                    /* Type of Service */
        0x00, 0x28,              /* Total length: 40 */
        0x12, 0x34,              /* Identification */
        0x40, 0x00,              /* Don't Fragment flag */
        0x40,                    /* TTL: 64 */
        0x06,                    /* Protocol: TCP */
        0xab, 0xcd,              /* Checksum */
        0x44, 0x55, 0x02, 0x65,  /* Source IP: 68.85.2.101 */
        0x40, 0xe9, 0xa9, 0x69   /* Destination IP: 64.233.169.105 */

        /* Remaining 20 payload bytes initialized to zero */
    };

    ipv4_header_t header = {0};

    TEST_ASSERT_TRUE(
        parse_ipv4(data, sizeof(data), false, &header)
    );

    /* Verify every parsed field */
    TEST_ASSERT_EQUAL_UINT8(4, header.version);
    TEST_ASSERT_EQUAL_UINT8(5, header.ihl);
    TEST_ASSERT_EQUAL_UINT8(20, header.header_len);
    TEST_ASSERT_EQUAL_HEX8(0x10, header.tos);
    TEST_ASSERT_EQUAL_UINT16(40, header.total_len);
    TEST_ASSERT_EQUAL_HEX16(0x1234, header.identification);
    TEST_ASSERT_EQUAL_HEX16(0x4000, header.flags_fragment);
    TEST_ASSERT_EQUAL_UINT8(64, header.ttl);
    TEST_ASSERT_EQUAL_UINT8(PROTO_TCP, header.protocol);
    TEST_ASSERT_EQUAL_HEX16(0xabcd, header.checksum);
    TEST_ASSERT_EQUAL_HEX32(0x44550265, header.src_ip);
    TEST_ASSERT_EQUAL_HEX32(0x40e9a969, header.dst_ip);
}

/* Test a NULL input data pointer */
void test_parse_ipv4_null_data(void)
{
    ipv4_header_t header = {0};

    TEST_ASSERT_FALSE(
        parse_ipv4(NULL, IPV4_MIN_HEADER_LEN, false, &header)
    );
}


/* Test a NULL output header pointer */
void test_parse_ipv4_null_header(void)
{
    uint8_t data[IPV4_MIN_HEADER_LEN] = {0};

    TEST_ASSERT_FALSE(
        parse_ipv4(data, sizeof(data), false, NULL)
    );
}

/* Test an IPv4 header that is exactly one byte too short */
void test_parse_ipv4_short_header(void)
{
    uint8_t data[] = {
        0x45,
        0x00,
        0x00, 0x14,
        0x12, 0x34,
        0x00, 0x00,
        0x40,
        0x06,
        0xab, 0xcd,
        0xc0, 0xa8, 0x01, 0x01,
        0xc0, 0xa8, 0x01       /* Incomplete destination IP */
    };

    ipv4_header_t header = {0};

    TEST_ASSERT_FALSE(
        parse_ipv4(data, sizeof(data), false, &header)
    );
}


/* Test an IPv4 datagram containing zero captured bytes */
void test_parse_ipv4_zero_length(void)
{
    uint8_t data[1] = {0};
    ipv4_header_t header = {0};

    TEST_ASSERT_FALSE(
        parse_ipv4(data, 0, false, &header)
    );
}


/* Test an incomplete minimum header caused by snaplen */
void test_parse_ipv4_truncated_minimum_header(void)
{
    uint8_t data[IPV4_MIN_HEADER_LEN - 1] = {
        0x45,
        0x00,
        0x00, 0x28
    };

    ipv4_header_t header = {0};

    /* Snaplen truncation does not excuse an incomplete header */
    TEST_ASSERT_FALSE(
        parse_ipv4(data, sizeof(data), true, &header)
    );
}

/* Test a header with an invalid IP version */
void test_parse_ipv4_invalid_version(void)
{
    uint8_t data[] = {
        0x65,                    /* Version: 6, IHL: 5 */
        0x00,
        0x00, 0x14,
        0x12, 0x34,
        0x00, 0x00,
        0x40,
        0x06,
        0xab, 0xcd,
        0xc0, 0xa8, 0x01, 0x01,
        0xc0, 0xa8, 0x01, 0x02
    };

    ipv4_header_t header = {0};

    TEST_ASSERT_FALSE(
        parse_ipv4(data, sizeof(data), false, &header)
    );
}

/* Test an IPv4 header with an IHL smaller than 5 */
void test_parse_ipv4_invalid_ihl(void)
{
    uint8_t data[] = {
        0x44,                    /* Version: 4, invalid IHL: 4 */
        0x00,
        0x00, 0x14,
        0x12, 0x34,
        0x00, 0x00,
        0x40,
        0x06,
        0xab, 0xcd,
        0xc0, 0xa8, 0x01, 0x01,
        0xc0, 0xa8, 0x01, 0x02
    };

    ipv4_header_t header = {0};

    TEST_ASSERT_FALSE(
        parse_ipv4(data, sizeof(data), false, &header)
    );
}


/* Test an IPv4 header with an IHL of zero */
void test_parse_ipv4_zero_ihl(void)
{
    uint8_t data[IPV4_MIN_HEADER_LEN] = {
        0x40,                    /* Version: 4, invalid IHL: 0 */
        0x00,
        0x00, 0x14
    };

    ipv4_header_t header = {0};

    TEST_ASSERT_FALSE(
        parse_ipv4(data, sizeof(data), false, &header)
    );
}

/* Test an IPv4 header with incomplete options */
void test_parse_ipv4_incomplete_options(void)
{
    uint8_t data[] = {
        0x46,                    /* Version: 4, IHL: 6 (24 bytes) */
        0x00,
        0x00, 0x18,              /* Total length: 24 */
        0x12, 0x34,
        0x00, 0x00,
        0x40,
        0x06,
        0xab, 0xcd,
        0xc0, 0xa8, 0x01, 0x01,
        0xc0, 0xa8, 0x01, 0x02,

        /* Only 3 of the 4 option bytes are available */
        0x01, 0x01, 0x00
    };

    ipv4_header_t header = {0};

    TEST_ASSERT_FALSE(
        parse_ipv4(data, sizeof(data), false, &header)
    );
}


/* Test incomplete IPv4 options caused by snaplen */
void test_parse_ipv4_truncated_options(void)
{
    uint8_t data[] = {
        0x46,                    /* Header length: 24 */
        0x00,
        0x00, 0x2c,              /* Total length: 44 */
        0x12, 0x34,
        0x00, 0x00,
        0x40,
        0x06,
        0xab, 0xcd,
        0xc0, 0xa8, 0x01, 0x01,
        0xc0, 0xa8, 0x01, 0x02

        /* All 4 option bytes are missing */
    };

    ipv4_header_t header = {0};

    /* A complete IPv4 header is required even with snaplen */
    TEST_ASSERT_FALSE(
        parse_ipv4(data, sizeof(data), true, &header)
    );
}

/* Test a total length smaller than the minimum header length */
void test_parse_ipv4_total_length_too_small(void)
{
    uint8_t data[] = {
        0x45,                    /* Header length: 20 */
        0x00,
        0x00, 0x13,              /* Invalid total length: 19 */
        0x12, 0x34,
        0x00, 0x00,
        0x40,
        0x06,
        0xab, 0xcd,
        0xc0, 0xa8, 0x01, 0x01,
        0xc0, 0xa8, 0x01, 0x02
    };

    ipv4_header_t header = {0};

    TEST_ASSERT_FALSE(
        parse_ipv4(data, sizeof(data), false, &header)
    );
}


/* Test an IPv4 total length of zero */
void test_parse_ipv4_zero_total_length(void)
{
    uint8_t data[IPV4_MIN_HEADER_LEN] = {
        0x45,
        0x00,
        0x00, 0x00              /* Invalid total length: 0 */
    };

    ipv4_header_t header = {0};

    TEST_ASSERT_FALSE(
        parse_ipv4(data, sizeof(data), false, &header)
    );
}


/* Test a total length smaller than a header containing options */
void test_parse_ipv4_total_length_smaller_than_options_header(void)
{
    uint8_t data[] = {
        0x46,                    /* Header length: 24 */
        0x00,
        0x00, 0x14,              /* Invalid total length: 20 */
        0x12, 0x34,
        0x00, 0x00,
        0x40,
        0x06,
        0xab, 0xcd,
        0xc0, 0xa8, 0x01, 0x01,
        0xc0, 0xa8, 0x01, 0x02,

        /* Complete IPv4 options */
        0x01, 0x01, 0x00, 0x00
    };

    ipv4_header_t header = {0};

    TEST_ASSERT_FALSE(
        parse_ipv4(data, sizeof(data), false, &header)
    );
}

/* Test missing IPv4 payload bytes without snaplen truncation */
void test_parse_ipv4_total_length_exceeds_capture(void)
{
    uint8_t data[30] = {
        0x45,
        0x00,
        0x00, 0x28,              /* Total length: 40 */
        0x12, 0x34,
        0x00, 0x00,
        0x40,
        0x06,
        0xab, 0xcd,
        0xc0, 0xa8, 0x01, 0x01,
        0xc0, 0xa8, 0x01, 0x02

        /* Only 10 of the 20 payload bytes are available */
    };

    ipv4_header_t header = {0};

    TEST_ASSERT_FALSE(
        parse_ipv4(data, sizeof(data), false, &header)
    );
}

/* Test a valid IPv4 header with a snaplen-truncated payload */
void test_parse_ipv4_snaplen(void)
{
    uint8_t data[30] = {
        0x45,
        0x00,
        0x00, 0x28,              /* Total length: 40 */
        0x12, 0x34,
        0x00, 0x00,
        0x40,
        0x06,
        0xab, 0xcd,
        0xc0, 0xa8, 0x01, 0x01,
        0xc0, 0xa8, 0x01, 0x02

        /* Only 10 of the 20 payload bytes are available */
    };

    ipv4_header_t header = {0};

    TEST_ASSERT_TRUE(
        parse_ipv4(data, sizeof(data), true, &header)
    );

    TEST_ASSERT_EQUAL_UINT8(4, header.version);
    TEST_ASSERT_EQUAL_UINT8(5, header.ihl);
    TEST_ASSERT_EQUAL_UINT8(20, header.header_len);

    /* Total length must retain the value advertised by the header */
    TEST_ASSERT_EQUAL_UINT16(40, header.total_len);

    TEST_ASSERT_EQUAL_UINT8(PROTO_TCP, header.protocol);
    TEST_ASSERT_EQUAL_HEX32(0xc0a80101, header.src_ip);
    TEST_ASSERT_EQUAL_HEX32(0xc0a80102, header.dst_ip);
}

/* Test parsing an IPv4 header containing four option bytes */
void test_parse_ipv4_with_options(void)
{
    uint8_t data[] = {
        0x46,                    /* Version: 4, IHL: 6 */
        0x00,
        0x00, 0x20,              /* Total length: 32 */
        0x12, 0x34,
        0x00, 0x00,
        0x40,
        0x11,                    /* Protocol: UDP */
        0xab, 0xcd,
        0xc0, 0xa8, 0x01, 0x01,
        0xc0, 0xa8, 0x01, 0x02,

        /* IPv4 options: 4 bytes */
        0x01, 0x01, 0x00, 0x00,

        /* UDP header: 8 bytes */
        0x12, 0x34,              /* Source port */
        0x00, 0x35,              /* Destination port: 53 */
        0x00, 0x08,              /* UDP length: 8 */
        0x00, 0x00               /* UDP checksum */
    };

    ipv4_header_t header = {0};

    TEST_ASSERT_TRUE(
        parse_ipv4(data, sizeof(data), false, &header)
    );

    TEST_ASSERT_EQUAL_UINT8(4, header.version);
    TEST_ASSERT_EQUAL_UINT8(6, header.ihl);
    TEST_ASSERT_EQUAL_UINT8(24, header.header_len);
    TEST_ASSERT_EQUAL_UINT16(32, header.total_len);
    TEST_ASSERT_EQUAL_UINT8(PROTO_UDP, header.protocol);

    TEST_ASSERT_EQUAL_HEX32(0xc0a80101, header.src_ip);
    TEST_ASSERT_EQUAL_HEX32(0xc0a80102, header.dst_ip);

    /* Verify the location of the transport header */
    TEST_ASSERT_EQUAL_HEX8(0x12, data[header.header_len]);
    TEST_ASSERT_EQUAL_HEX8(0x34, data[header.header_len + 1]);
}

/* Test an IPv4 header with no payload */
void test_parse_ipv4_minimum_header(void)
{
    uint8_t data[] = {
        0x45,                    /* IHL: 5 */
        0x00,
        0x00, 0x14,              /* Total length: 20 */
        0x12, 0x34,
        0x00, 0x00,
        0x40,
        0x01,                    /* Protocol: ICMP */
        0xab, 0xcd,
        0xc0, 0xa8, 0x01, 0x01,
        0xc0, 0xa8, 0x01, 0x02
    };

    ipv4_header_t header = {0};

    TEST_ASSERT_TRUE(
        parse_ipv4(data, sizeof(data), false, &header)
    );

    TEST_ASSERT_EQUAL_UINT8(5, header.ihl);
    TEST_ASSERT_EQUAL_UINT8(20, header.header_len);
    TEST_ASSERT_EQUAL_UINT16(20, header.total_len);
}


/* Test the maximum possible IPv4 header length */
void test_parse_ipv4_maximum_header(void)
{
    uint8_t data[60] = {
        0x4f,                    /* Version: 4, IHL: 15 */
        0x00,
        0x00, 0x3c,              /* Total length: 60 */
        0x12, 0x34,
        0x00, 0x00,
        0x40,
        0x01,
        0xab, 0xcd,
        0xc0, 0xa8, 0x01, 0x01,
        0xc0, 0xa8, 0x01, 0x02

        /* Remaining 40 option bytes initialized to zero */
    };

    ipv4_header_t header = {0};

    TEST_ASSERT_TRUE(
        parse_ipv4(data, sizeof(data), false, &header)
    );

    TEST_ASSERT_EQUAL_UINT8(15, header.ihl);
    TEST_ASSERT_EQUAL_UINT8(60, header.header_len);
    TEST_ASSERT_EQUAL_UINT16(60, header.total_len);
}

/* Test an IPv4 datagram followed by Ethernet padding */
void test_parse_ipv4_ethernet_padding(void)
{
    uint8_t data[46] = {
        /* IPv4 header: 20 bytes */
        0x45,
        0x00,
        0x00, 0x28,              /* Total length: 40 */
        0x12, 0x34,
        0x40, 0x00,
        0x40,
        0x06,
        0xab, 0xcd,
        0xc0, 0xa8, 0x01, 0x01,
        0xc0, 0xa8, 0x01, 0x02,

        /* TCP header: 20 bytes */
        0x12, 0x34,
        0x00, 0x50,
        0x00, 0x00, 0x00, 0x01,
        0x00, 0x00, 0x00, 0x00,
        0x50, 0x02,
        0xff, 0xff,
        0x00, 0x00,
        0x00, 0x00,

        /* Ethernet padding: 6 bytes */
        0xff, 0xff, 0xff, 0xff, 0xff, 0xff
    };

    ipv4_header_t header = {0};

    TEST_ASSERT_TRUE(
        parse_ipv4(data, sizeof(data), false, &header)
    );

    TEST_ASSERT_EQUAL_UINT8(20, header.header_len);

    /* Total length must exclude Ethernet padding */
    TEST_ASSERT_EQUAL_UINT16(40, header.total_len);

    /* IPv4 payload length must be 20, not 26 */
    TEST_ASSERT_EQUAL_UINT(
        20, header.total_len - header.header_len
    );
}

/* Test an IPv4 header with the More Fragments flag set */
void test_parse_ipv4_more_fragments(void)
{
    uint8_t data[28] = {
        0x45,
        0x00,
        0x00, 0x1c,
        0x12, 0x34,
        0x20, 0x00,              /* MF flag set */
        0x40,
        0x11,
        0xab, 0xcd,
        0xc0, 0xa8, 0x01, 0x01,
        0xc0, 0xa8, 0x01, 0x02
    };

    ipv4_header_t header = {0};

    TEST_ASSERT_TRUE(
        parse_ipv4(data, sizeof(data), false, &header)
    );

    TEST_ASSERT_EQUAL_HEX16(0x2000, header.flags_fragment);
}


/* Test an IPv4 header with a nonzero fragment offset */
void test_parse_ipv4_fragment_offset(void)
{
    uint8_t data[28] = {
        0x45,
        0x00,
        0x00, 0x1c,
        0x12, 0x34,
        0x00, 0x10,              /* Fragment offset: 16 */
        0x40,
        0x11,
        0xab, 0xcd,
        0xc0, 0xa8, 0x01, 0x01,
        0xc0, 0xa8, 0x01, 0x02
    };

    ipv4_header_t header = {0};

    TEST_ASSERT_TRUE(
        parse_ipv4(data, sizeof(data), false, &header)
    );

    TEST_ASSERT_EQUAL_HEX16(0x0010, header.flags_fragment);
}

/* Test an IPv4 datagram with an unsupported protocol number */
void test_parse_ipv4_unknown_protocol(void)
{
    uint8_t data[] = {
        0x45,
        0x00,
        0x00, 0x14,
        0x12, 0x34,
        0x00, 0x00,
        0x40,
        0xff,                    /* Protocol: 255 */
        0xab, 0xcd,
        0xc0, 0xa8, 0x01, 0x01,
        0xc0, 0xa8, 0x01, 0x02
    };

    ipv4_header_t header = {0};

    TEST_ASSERT_TRUE(
        parse_ipv4(data, sizeof(data), false, &header)
    );

    TEST_ASSERT_EQUAL_UINT8(255, header.protocol);
}

/* Test that checksum validation is deferred */
void test_parse_ipv4_invalid_checksum(void)
{
    uint8_t data[] = {
        0x45,
        0x00,
        0x00, 0x14,
        0x12, 0x34,
        0x00, 0x00,
        0x40,
        0x06,
        0x00, 0x00,              /* Incorrect checksum */
        0xc0, 0xa8, 0x01, 0x01,
        0xc0, 0xa8, 0x01, 0x02
    };

    ipv4_header_t header = {0};

    TEST_ASSERT_TRUE(
        parse_ipv4(data, sizeof(data), false, &header)
    );

    TEST_ASSERT_EQUAL_HEX16(0x0000, header.checksum);
}

/* Test the minimum and maximum IPv4 address values */
void test_parse_ipv4_ip_boundaries(void)
{
    uint8_t data[] = {
        0x45,
        0x00,
        0x00, 0x14,
        0x12, 0x34,
        0x00, 0x00,
        0x40,
        0x11,
        0xab, 0xcd,
        0x00, 0x00, 0x00, 0x00,  /* Source: 0.0.0.0 */
        0xff, 0xff, 0xff, 0xff   /* Destination: 255.255.255.255 */
    };

    ipv4_header_t header = {0};

    TEST_ASSERT_TRUE(
        parse_ipv4(data, sizeof(data), false, &header)
    );

    TEST_ASSERT_EQUAL_HEX32(0x00000000, header.src_ip);
    TEST_ASSERT_EQUAL_HEX32(0xffffffff, header.dst_ip);
}

/* Test the maximum IPv4 total length with snaplen truncation */
void test_parse_ipv4_maximum_total_length(void)
{
    uint8_t data[] = {
        0x45,
        0x00,
        0xff, 0xff,              /* Total length: 65535 */
        0x12, 0x34,
        0x00, 0x00,
        0x40,
        0x06,
        0xab, 0xcd,
        0xc0, 0xa8, 0x01, 0x01,
        0xc0, 0xa8, 0x01, 0x02
    };

    ipv4_header_t header = {0};

    /* Accept when the capture was shortened by snaplen */
    TEST_ASSERT_TRUE(
        parse_ipv4(data, sizeof(data), true, &header)
    );

    TEST_ASSERT_EQUAL_UINT16(65535, header.total_len);
    TEST_ASSERT_EQUAL_UINT8(20, header.header_len);

    /* Reject the same datagram without snaplen truncation */
    TEST_ASSERT_FALSE(
        parse_ipv4(data, sizeof(data), false, &header)
    );
}

/* Test that a malformed IPv4 header does not modify the output */
void test_parse_ipv4_preserve_header_on_failure(void)
{
    uint8_t data[] = {
        0x45,
        0x00,
        0x00, 0x13,              /* Invalid total length: 19 */
        0x12, 0x34,
        0x00, 0x00,
        0x40,
        0x06,
        0xab, 0xcd,
        0xc0, 0xa8, 0x01, 0x01,
        0xc0, 0xa8, 0x01, 0x02
    };

    ipv4_header_t header = {
        .version = 4,
        .ihl = 6,
        .header_len = 24,
        .tos = 0x10,
        .total_len = 100,
        .identification = 0x5678,
        .flags_fragment = 0x4000,
        .ttl = 128,
        .protocol = PROTO_UDP,
        .checksum = 0x9876,
        .src_ip = 0x44550265,
        .dst_ip = 0x40e9a969
    };

    ipv4_header_t previous_header = header;

    TEST_ASSERT_FALSE(
        parse_ipv4(data, sizeof(data), false, &header)
    );

    /* Verify that every field remains unchanged */
    TEST_ASSERT_EQUAL_UINT8(
        previous_header.version, header.version
    );

    TEST_ASSERT_EQUAL_UINT8(
        previous_header.ihl, header.ihl
    );

    TEST_ASSERT_EQUAL_UINT8(
        previous_header.header_len, header.header_len
    );

    TEST_ASSERT_EQUAL_HEX8(
        previous_header.tos, header.tos
    );

    TEST_ASSERT_EQUAL_UINT16(
        previous_header.total_len, header.total_len
    );

    TEST_ASSERT_EQUAL_HEX16(
        previous_header.identification, header.identification
    );

    TEST_ASSERT_EQUAL_HEX16(
        previous_header.flags_fragment, header.flags_fragment
    );

    TEST_ASSERT_EQUAL_UINT8(
        previous_header.ttl, header.ttl
    );

    TEST_ASSERT_EQUAL_UINT8(
        previous_header.protocol, header.protocol
    );

    TEST_ASSERT_EQUAL_HEX16(
        previous_header.checksum, header.checksum
    );

    TEST_ASSERT_EQUAL_HEX32(
        previous_header.src_ip, header.src_ip
    );

    TEST_ASSERT_EQUAL_HEX32(
        previous_header.dst_ip, header.dst_ip
    );
}

//parse_tcp tests

/* Test parsing a valid TCP header without options */
void test_parse_tcp_valid_header(void)
{
    uint8_t data[] = {
        0xc0, 0x00,              /* Source port: 49152 */
        0x00, 0x50,              /* Destination port: 80 */
        0x12, 0x34, 0x56, 0x78,  /* Sequence number */
        0x9a, 0xbc, 0xde, 0xf0,  /* Acknowledgment number */
        0x50,                    /* Data offset: 5 */
        0x12,                    /* SYN and ACK flags */
        0xfa, 0xf0,              /* Window: 64240 */
        0xab, 0xcd,              /* Checksum */
        0x00, 0x00               /* Urgent pointer */
    };

    tcp_header_t header = {0};

    TEST_ASSERT_TRUE(
        parse_tcp(data, sizeof(data), &header)
    );

    /* Verify every parsed field */
    TEST_ASSERT_EQUAL_UINT16(49152, header.src_port);
    TEST_ASSERT_EQUAL_UINT16(80, header.dst_port);
    TEST_ASSERT_EQUAL_HEX32(0x12345678, header.seq);
    TEST_ASSERT_EQUAL_HEX32(0x9abcdef0, header.ack);
    TEST_ASSERT_EQUAL_UINT8(5, header.data_offset);
    TEST_ASSERT_EQUAL_UINT8(20, header.header_len);
    TEST_ASSERT_EQUAL_HEX8(TCP_SYN | TCP_ACK, header.flags);
    TEST_ASSERT_EQUAL_UINT16(64240, header.window);
    TEST_ASSERT_EQUAL_HEX16(0xabcd, header.checksum);
    TEST_ASSERT_EQUAL_UINT16(0, header.urgent_ptr);
}

/* Test a NULL input data pointer */
void test_parse_tcp_null_data(void)
{
    tcp_header_t header = {0};

    TEST_ASSERT_FALSE(
        parse_tcp(NULL, TCP_MIN_HEADER_LEN, &header)
    );
}


/* Test a NULL output header pointer */
void test_parse_tcp_null_header(void)
{
    uint8_t data[TCP_MIN_HEADER_LEN] = {0};

    TEST_ASSERT_FALSE(
        parse_tcp(data, sizeof(data), NULL)
    );
}

/* Test a TCP header that is exactly one byte too short */
void test_parse_tcp_short_header(void)
{
    uint8_t data[] = {
        0xc0, 0x00,
        0x00, 0x50,
        0x12, 0x34, 0x56, 0x78,
        0x9a, 0xbc, 0xde, 0xf0,
        0x50,
        0x12,
        0xfa, 0xf0,
        0xab, 0xcd,
        0x00                     /* Incomplete urgent pointer */
    };

    tcp_header_t header = {0};

    TEST_ASSERT_FALSE(
        parse_tcp(data, sizeof(data), &header)
    );
}


/* Test a TCP segment containing zero captured bytes */
void test_parse_tcp_zero_length(void)
{
    uint8_t data[1] = {0};
    tcp_header_t header = {0};

    TEST_ASSERT_FALSE(
        parse_tcp(data, 0, &header)
    );
}


/* Test a TCP segment truncated inside the sequence number */
void test_parse_tcp_incomplete_fixed_header(void)
{
    uint8_t data[] = {
        0xc0, 0x00,
        0x00, 0x50,
        0x12, 0x34
    };

    tcp_header_t header = {0};

    TEST_ASSERT_FALSE(
        parse_tcp(data, sizeof(data), &header)
    );
}

/* Test a TCP header with a data offset smaller than 5 */
void test_parse_tcp_invalid_data_offset(void)
{
    uint8_t data[] = {
        0xc0, 0x00,
        0x00, 0x50,
        0x12, 0x34, 0x56, 0x78,
        0x9a, 0xbc, 0xde, 0xf0,
        0x40,                    /* Invalid data offset: 4 */
        0x12,
        0xfa, 0xf0,
        0xab, 0xcd,
        0x00, 0x00
    };

    tcp_header_t header = {0};

    TEST_ASSERT_FALSE(
        parse_tcp(data, sizeof(data), &header)
    );
}


/* Test a TCP header with a data offset of zero */
void test_parse_tcp_zero_data_offset(void)
{
    uint8_t data[TCP_MIN_HEADER_LEN] = {0};

    tcp_header_t header = {0};

    TEST_ASSERT_FALSE(
        parse_tcp(data, sizeof(data), &header)
    );
}

/* Test a TCP header with incomplete options */
void test_parse_tcp_incomplete_options(void)
{
    uint8_t data[] = {
        0xc0, 0x00,
        0x00, 0x50,
        0x12, 0x34, 0x56, 0x78,
        0x9a, 0xbc, 0xde, 0xf0,
        0x60,                    /* Data offset: 6 (24 bytes) */
        0x12,
        0xfa, 0xf0,
        0xab, 0xcd,
        0x00, 0x00,

        /* Only 3 of the 4 option bytes are available */
        0x01, 0x01, 0x00
    };

    tcp_header_t header = {0};

    TEST_ASSERT_FALSE(
        parse_tcp(data, sizeof(data), &header)
    );
}


/* Test a TCP header whose option bytes are entirely missing */
void test_parse_tcp_missing_options(void)
{
    uint8_t data[] = {
        0xc0, 0x00,
        0x00, 0x50,
        0x12, 0x34, 0x56, 0x78,
        0x9a, 0xbc, 0xde, 0xf0,
        0x60,                    /* Header length: 24 */
        0x12,
        0xfa, 0xf0,
        0xab, 0xcd,
        0x00, 0x00

        /* All four option bytes are missing */
    };

    tcp_header_t header = {0};

    TEST_ASSERT_FALSE(
        parse_tcp(data, sizeof(data), &header)
    );
}


/* Test a maximum-length TCP header that is one byte too short */
void test_parse_tcp_incomplete_maximum_header(void)
{
    uint8_t data[59] = {
        0xc0, 0x00,
        0x00, 0x50,
        0x12, 0x34, 0x56, 0x78,
        0x9a, 0xbc, 0xde, 0xf0,
        0xf0,                    /* Data offset: 15 (60 bytes) */
        0x12,
        0xfa, 0xf0,
        0xab, 0xcd,
        0x00, 0x00

        /* Remaining 39 option bytes initialized to zero */
    };

    tcp_header_t header = {0};

    TEST_ASSERT_FALSE(
        parse_tcp(data, sizeof(data), &header)
    );
}

/* Test parsing a TCP header containing four option bytes */
void test_parse_tcp_with_options(void)
{
    uint8_t data[] = {
        0xc0, 0x00,
        0x00, 0x50,
        0x12, 0x34, 0x56, 0x78,
        0x00, 0x00, 0x00, 0x00,
        0x60,                    /* Data offset: 6 */
        0x02,                    /* SYN flag */
        0xfa, 0xf0,
        0xab, 0xcd,
        0x00, 0x00,

        /* Maximum Segment Size option */
        0x02, 0x04, 0x05, 0xb4,

        /* Additional payload */
        0x11, 0x22, 0x33, 0x44
    };

    tcp_header_t header = {0};

    TEST_ASSERT_TRUE(
        parse_tcp(data, sizeof(data), &header)
    );

    TEST_ASSERT_EQUAL_UINT16(49152, header.src_port);
    TEST_ASSERT_EQUAL_UINT16(80, header.dst_port);
    TEST_ASSERT_EQUAL_HEX32(0x12345678, header.seq);
    TEST_ASSERT_EQUAL_UINT32(0, header.ack);
    TEST_ASSERT_EQUAL_UINT8(6, header.data_offset);
    TEST_ASSERT_EQUAL_UINT8(24, header.header_len);
    TEST_ASSERT_EQUAL_HEX8(TCP_SYN, header.flags);
    TEST_ASSERT_EQUAL_UINT16(64240, header.window);
    TEST_ASSERT_EQUAL_HEX16(0xabcd, header.checksum);

    /* Verify the location of the TCP payload */
    TEST_ASSERT_EQUAL_HEX8(0x11, data[header.header_len]);
    TEST_ASSERT_EQUAL_HEX8(0x22, data[header.header_len + 1]);
}


/* Test a TCP header with options but no payload */
void test_parse_tcp_options_no_payload(void)
{
    uint8_t data[] = {
        0xc0, 0x00,
        0x00, 0x50,
        0x12, 0x34, 0x56, 0x78,
        0x00, 0x00, 0x00, 0x00,
        0x60,                    /* Data offset: 6 */
        0x02,
        0xfa, 0xf0,
        0xab, 0xcd,
        0x00, 0x00,

        /* Complete four-byte option */
        0x02, 0x04, 0x05, 0xb4
    };

    tcp_header_t header = {0};

    TEST_ASSERT_TRUE(
        parse_tcp(data, sizeof(data), &header)
    );

    TEST_ASSERT_EQUAL_UINT8(6, header.data_offset);
    TEST_ASSERT_EQUAL_UINT8(24, header.header_len);
}

/* Test the maximum possible TCP header length */
void test_parse_tcp_maximum_header(void)
{
    uint8_t data[60] = {
        0xc0, 0x00,
        0x00, 0x50,
        0x12, 0x34, 0x56, 0x78,
        0x9a, 0xbc, 0xde, 0xf0,
        0xf0,                    /* Data offset: 15 */
        0x12,
        0xfa, 0xf0,
        0xab, 0xcd,
        0x00, 0x00

        /* Remaining 40 option bytes initialized to zero */
    };

    tcp_header_t header = {0};

    TEST_ASSERT_TRUE(
        parse_tcp(data, sizeof(data), &header)
    );

    TEST_ASSERT_EQUAL_UINT8(15, header.data_offset);
    TEST_ASSERT_EQUAL_UINT8(60, header.header_len);
}

/* Test parsing a TCP segment containing payload bytes */
void test_parse_tcp_with_payload(void)
{
    uint8_t data[] = {
        /* TCP header */
        0xc0, 0x00,
        0x00, 0x50,
        0x12, 0x34, 0x56, 0x78,
        0x9a, 0xbc, 0xde, 0xf0,
        0x50,
        0x18,                    /* PSH and ACK flags */
        0xfa, 0xf0,
        0xab, 0xcd,
        0x00, 0x00,

        /* Payload: "GET " */
        0x47, 0x45, 0x54, 0x20
    };

    tcp_header_t header = {0};

    TEST_ASSERT_TRUE(
        parse_tcp(data, sizeof(data), &header)
    );

    TEST_ASSERT_EQUAL_UINT8(20, header.header_len);
    TEST_ASSERT_EQUAL_HEX8(TCP_PSH | TCP_ACK, header.flags);
    TEST_ASSERT_EQUAL_UINT16(49152, header.src_port);
    TEST_ASSERT_EQUAL_UINT16(80, header.dst_port);
    TEST_ASSERT_EQUAL_HEX16(0xabcd, header.checksum);

    /* Verify that header length does not include payload */
    TEST_ASSERT_EQUAL_HEX8(0x47, data[header.header_len]);
}

/* Test a TCP header with no flags set */
void test_parse_tcp_no_flags(void)
{
    uint8_t data[TCP_MIN_HEADER_LEN] = {
        0xc0, 0x00,
        0x00, 0x50,
        0x00, 0x00, 0x00, 0x01,
        0x00, 0x00, 0x00, 0x00,
        0x50,
        0x00,                    /* No flags */
        0xfa, 0xf0,
        0xab, 0xcd,
        0x00, 0x00
    };

    tcp_header_t header = {0};

    TEST_ASSERT_TRUE(
        parse_tcp(data, sizeof(data), &header)
    );

    TEST_ASSERT_EQUAL_HEX8(0x00, header.flags);
}

/* Test a TCP header with all eight flags set */
void test_parse_tcp_all_flags(void)
{
    uint8_t data[TCP_MIN_HEADER_LEN] = {
        0xc0, 0x00,
        0x00, 0x50,
        0x12, 0x34, 0x56, 0x78,
        0x9a, 0xbc, 0xde, 0xf0,
        0x50,
        0xff,                    /* All flags set */
        0xfa, 0xf0,
        0xab, 0xcd,
        0x00, 0x10
    };

    tcp_header_t header = {0};

    TEST_ASSERT_TRUE(
        parse_tcp(data, sizeof(data), &header)
    );

    TEST_ASSERT_EQUAL_HEX8(0xff, header.flags);

    TEST_ASSERT_EQUAL_HEX8(
        TCP_FIN | TCP_SYN | TCP_RST | TCP_PSH |
        TCP_ACK | TCP_URG | TCP_ECE | TCP_CWR,
        header.flags
    );
}

/* Test that only the upper four bits determine the data offset */
void test_parse_tcp_data_offset_lower_bits(void)
{
    uint8_t data[] = {
        0xc0, 0x00,
        0x00, 0x50,
        0x12, 0x34, 0x56, 0x78,
        0x9a, 0xbc, 0xde, 0xf0,
        0x5f,                    /* Offset: 5, lower bits set */
        0x10,                    /* ACK flag */
        0xfa, 0xf0,
        0xab, 0xcd,
        0x00, 0x00
    };

    tcp_header_t header = {0};

    TEST_ASSERT_TRUE(
        parse_tcp(data, sizeof(data), &header)
    );

    TEST_ASSERT_EQUAL_UINT8(5, header.data_offset);
    TEST_ASSERT_EQUAL_UINT8(20, header.header_len);
    TEST_ASSERT_EQUAL_HEX8(TCP_ACK, header.flags);
}

/* Test minimum and maximum sequence and acknowledgment numbers */
void test_parse_tcp_sequence_ack_boundaries(void)
{
    uint8_t data[] = {
        0xc0, 0x00,
        0x00, 0x50,
        0xff, 0xff, 0xff, 0xff,  /* Sequence: UINT32_MAX */
        0x00, 0x00, 0x00, 0x00,  /* Acknowledgment: 0 */
        0x50,
        0x10,
        0xfa, 0xf0,
        0xab, 0xcd,
        0x00, 0x00
    };

    tcp_header_t header = {0};

    TEST_ASSERT_TRUE(
        parse_tcp(data, sizeof(data), &header)
    );

    TEST_ASSERT_EQUAL_UINT32(UINT32_MAX, header.seq);
    TEST_ASSERT_EQUAL_UINT32(0, header.ack);

    /* Reverse the boundary values */
    data[4] = 0x00;
    data[5] = 0x00;
    data[6] = 0x00;
    data[7] = 0x00;

    data[8] = 0xff;
    data[9] = 0xff;
    data[10] = 0xff;
    data[11] = 0xff;

    TEST_ASSERT_TRUE(
        parse_tcp(data, sizeof(data), &header)
    );

    TEST_ASSERT_EQUAL_UINT32(0, header.seq);
    TEST_ASSERT_EQUAL_UINT32(UINT32_MAX, header.ack);
}

/* Test minimum and maximum TCP port numbers */
void test_parse_tcp_port_boundaries(void)
{
    uint8_t data[] = {
        0x00, 0x00,              /* Source port: 0 */
        0xff, 0xff,              /* Destination port: 65535 */
        0x12, 0x34, 0x56, 0x78,
        0x9a, 0xbc, 0xde, 0xf0,
        0x50,
        0x10,
        0xfa, 0xf0,
        0xab, 0xcd,
        0x00, 0x00
    };

    tcp_header_t header = {0};

    TEST_ASSERT_TRUE(
        parse_tcp(data, sizeof(data), &header)
    );

    TEST_ASSERT_EQUAL_UINT16(0, header.src_port);
    TEST_ASSERT_EQUAL_UINT16(UINT16_MAX, header.dst_port);
}

/* Test a TCP header advertising a zero window */
void test_parse_tcp_zero_window(void)
{
    uint8_t data[] = {
        0xc0, 0x00,
        0x00, 0x50,
        0x12, 0x34, 0x56, 0x78,
        0x9a, 0xbc, 0xde, 0xf0,
        0x50,
        0x10,
        0x00, 0x00,              /* Window: 0 */
        0xab, 0xcd,
        0x00, 0x00
    };

    tcp_header_t header = {0};

    TEST_ASSERT_TRUE(
        parse_tcp(data, sizeof(data), &header)
    );

    TEST_ASSERT_EQUAL_UINT16(0, header.window);
}


/* Test the maximum possible raw TCP window size */
void test_parse_tcp_maximum_window(void)
{
    uint8_t data[] = {
        0xc0, 0x00,
        0x00, 0x50,
        0x12, 0x34, 0x56, 0x78,
        0x9a, 0xbc, 0xde, 0xf0,
        0x50,
        0x10,
        0xff, 0xff,              /* Window: 65535 */
        0xab, 0xcd,
        0x00, 0x00
    };

    tcp_header_t header = {0};

    TEST_ASSERT_TRUE(
        parse_tcp(data, sizeof(data), &header)
    );

    TEST_ASSERT_EQUAL_UINT16(UINT16_MAX, header.window);
}

/* Test extracting a nonzero TCP urgent pointer */
void test_parse_tcp_urgent_pointer(void)
{
    uint8_t data[] = {
        0xc0, 0x00,
        0x00, 0x50,
        0x12, 0x34, 0x56, 0x78,
        0x9a, 0xbc, 0xde, 0xf0,
        0x50,
        0x30,                    /* URG and ACK flags */
        0xfa, 0xf0,
        0xab, 0xcd,
        0x12, 0x34               /* Urgent pointer: 4660 */
    };

    tcp_header_t header = {0};

    TEST_ASSERT_TRUE(
        parse_tcp(data, sizeof(data), &header)
    );

    TEST_ASSERT_EQUAL_HEX8(TCP_URG | TCP_ACK, header.flags);
    TEST_ASSERT_EQUAL_UINT16(4660, header.urgent_ptr);
}

/* Test that a zero TCP checksum does not cause parsing to fail */
void test_parse_tcp_zero_checksum(void)
{
    uint8_t data[] = {
        0xc0, 0x00,
        0x00, 0x50,
        0x12, 0x34, 0x56, 0x78,
        0x9a, 0xbc, 0xde, 0xf0,
        0x50,
        0x10,
        0xfa, 0xf0,
        0x00, 0x00,              /* Checksum field: 0 */
        0x00, 0x00
    };

    tcp_header_t header = {0};

    TEST_ASSERT_TRUE(
        parse_tcp(data, sizeof(data), &header)
    );

    TEST_ASSERT_EQUAL_HEX16(0x0000, header.checksum);
}

/* Test that a malformed TCP header does not modify the output */
void test_parse_tcp_preserve_header_on_failure(void)
{
    uint8_t data[] = {
        0xc0, 0x00,
        0x00, 0x50,
        0x12, 0x34, 0x56, 0x78,
        0x9a, 0xbc, 0xde, 0xf0,
        0x60,                    /* Claims a 24-byte header */
        0x12,
        0xfa, 0xf0,
        0xab, 0xcd,
        0x00, 0x00

        /* Missing TCP options */
    };

    tcp_header_t header = {
        .src_port = 12345,
        .dst_port = 443,
        .seq = 0x87654321,
        .ack = 0xabcdef12,
        .data_offset = 5,
        .header_len = 20,
        .flags = TCP_PSH | TCP_ACK,
        .window = 1024,
        .checksum = 0x9876,
        .urgent_ptr = 10
    };

    tcp_header_t previous_header = header;

    TEST_ASSERT_FALSE(
        parse_tcp(data, sizeof(data), &header)
    );

    /* Verify that every field remains unchanged */
    TEST_ASSERT_EQUAL_UINT16(
        previous_header.src_port, header.src_port
    );

    TEST_ASSERT_EQUAL_UINT16(
        previous_header.dst_port, header.dst_port
    );

    TEST_ASSERT_EQUAL_HEX32(
        previous_header.seq, header.seq
    );

    TEST_ASSERT_EQUAL_HEX32(
        previous_header.ack, header.ack
    );

    TEST_ASSERT_EQUAL_UINT8(
        previous_header.data_offset, header.data_offset
    );

    TEST_ASSERT_EQUAL_UINT8(
        previous_header.header_len, header.header_len
    );

    TEST_ASSERT_EQUAL_HEX8(
        previous_header.flags, header.flags
    );

    TEST_ASSERT_EQUAL_UINT16(
        previous_header.window, header.window
    );

    TEST_ASSERT_EQUAL_HEX16(
        previous_header.checksum, header.checksum
    );

    TEST_ASSERT_EQUAL_UINT16(
        previous_header.urgent_ptr, header.urgent_ptr
    );
}

/* Test parsing a valid UDP header with payload */
void test_parse_udp_valid_header(void)
{
    uint8_t data[] = {
        0xc0, 0x00,              /* Source port: 49152 */
        0x00, 0x35,              /* Destination port: 53 */
        0x00, 0x0c,              /* UDP length: 12 */
        0xab, 0xcd,              /* Checksum */

        /* Payload: 4 bytes */
        0x11, 0x22, 0x33, 0x44
    };

    udp_header_t header = {0};

    TEST_ASSERT_TRUE(
        parse_udp(data, sizeof(data), 12, &header)
    );

    /* Verify every parsed field */
    TEST_ASSERT_EQUAL_UINT16(49152, header.src_port);
    TEST_ASSERT_EQUAL_UINT16(53, header.dst_port);
    TEST_ASSERT_EQUAL_UINT16(12, header.length);
    TEST_ASSERT_EQUAL_HEX16(0xabcd, header.checksum);
}

/* Test a NULL input data pointer */
void test_parse_udp_null_data(void)
{
    udp_header_t header = {0};

    TEST_ASSERT_FALSE(
        parse_udp(NULL, UDP_HEADER_LEN, 8, &header)
    );
}


/* Test a NULL output header pointer */
void test_parse_udp_null_header(void)
{
    uint8_t data[UDP_HEADER_LEN] = {0};

    TEST_ASSERT_FALSE(
        parse_udp(data, sizeof(data), 8, NULL)
    );
}

/* Test a UDP header that is exactly one byte too short */
void test_parse_udp_short_header(void)
{
    uint8_t data[] = {
        0xc0, 0x00,
        0x00, 0x35,
        0x00, 0x08,
        0xab                     /* Incomplete checksum */
    };

    udp_header_t header = {0};

    TEST_ASSERT_FALSE(
        parse_udp(data, sizeof(data), 8, &header)
    );
}


/* Test a UDP datagram containing zero captured bytes */
void test_parse_udp_zero_captured_length(void)
{
    uint8_t data[1] = {0};

    udp_header_t header = {0};

    TEST_ASSERT_FALSE(
        parse_udp(data, 0, 8, &header)
    );
}


/* Test a UDP header truncated inside the length field */
void test_parse_udp_incomplete_header(void)
{
    uint8_t data[] = {
        0xc0, 0x00,
        0x00, 0x35,
        0x00
    };

    udp_header_t header = {0};

    TEST_ASSERT_FALSE(
        parse_udp(data, sizeof(data), 12, &header)
    );
}

/* Test a UDP length smaller than the minimum header length */
void test_parse_udp_length_too_small(void)
{
    uint8_t data[] = {
        0xc0, 0x00,
        0x00, 0x35,
        0x00, 0x07,              /* Invalid UDP length: 7 */
        0xab, 0xcd
    };

    udp_header_t header = {0};

    TEST_ASSERT_FALSE(
        parse_udp(data, sizeof(data), 8, &header)
    );
}


/* Test a UDP length field containing zero */
void test_parse_udp_zero_length_field(void)
{
    uint8_t data[] = {
        0xc0, 0x00,
        0x00, 0x35,
        0x00, 0x00,              /* Invalid UDP length: 0 */
        0xab, 0xcd
    };

    udp_header_t header = {0};

    TEST_ASSERT_FALSE(
        parse_udp(data, sizeof(data), 8, &header)
    );
}

/* Test a UDP length greater than the IPv4 payload length */
void test_parse_udp_length_exceeds_ip_payload(void)
{
    uint8_t data[] = {
        0xc0, 0x00,
        0x00, 0x35,
        0x00, 0x0d,              /* Invalid UDP length: 13 */
        0xab, 0xcd,

        /* Payload: 4 bytes */
        0x11, 0x22, 0x33, 0x44
    };

    udp_header_t header = {0};

    /* IPv4 advertises only 12 bytes of payload */
    TEST_ASSERT_FALSE(
        parse_udp(data, sizeof(data), 12, &header)
    );
}


/* Test an IPv4 payload length smaller than a UDP header */
void test_parse_udp_ip_payload_too_small(void)
{
    uint8_t data[] = {
        0xc0, 0x00,
        0x00, 0x35,
        0x00, 0x08,              /* UDP length: 8 */
        0xab, 0xcd
    };

    udp_header_t header = {0};

    TEST_ASSERT_FALSE(
        parse_udp(data, sizeof(data), 7, &header)
    );
}


/* Test an IPv4 payload length of zero */
void test_parse_udp_zero_ip_payload(void)
{
    uint8_t data[] = {
        0xc0, 0x00,
        0x00, 0x35,
        0x00, 0x08,
        0xab, 0xcd
    };

    udp_header_t header = {0};

    TEST_ASSERT_FALSE(
        parse_udp(data, sizeof(data), 0, &header)
    );
}

/* Test a valid UDP datagram containing no payload */
void test_parse_udp_minimum_length(void)
{
    uint8_t data[] = {
        0xc0, 0x00,              /* Source port: 49152 */
        0x00, 0x35,              /* Destination port: 53 */
        0x00, 0x08,              /* UDP length: 8 */
        0xab, 0xcd
    };

    udp_header_t header = {0};

    TEST_ASSERT_TRUE(
        parse_udp(data, sizeof(data), 8, &header)
    );

    TEST_ASSERT_EQUAL_UINT16(49152, header.src_port);
    TEST_ASSERT_EQUAL_UINT16(53, header.dst_port);
    TEST_ASSERT_EQUAL_UINT16(8, header.length);
    TEST_ASSERT_EQUAL_HEX16(0xabcd, header.checksum);

    /* Verify that the advertised payload length is zero */
    TEST_ASSERT_EQUAL_UINT(
        0, header.length - UDP_HEADER_LEN
    );
}

/* Test a UDP datagram with a partially captured payload */
void test_parse_udp_snaplen(void)
{
    uint8_t data[] = {
        0xc0, 0x00,
        0x00, 0x35,
        0x00, 0x14,              /* UDP length: 20 */
        0xab, 0xcd,

        /* Only 4 of the 12 payload bytes were captured */
        0x11, 0x22, 0x33, 0x44
    };

    udp_header_t header = {0};

    TEST_ASSERT_TRUE(
        parse_udp(data, sizeof(data), 20, &header)
    );

    TEST_ASSERT_EQUAL_UINT16(49152, header.src_port);
    TEST_ASSERT_EQUAL_UINT16(53, header.dst_port);

    /* Preserve the advertised length, not the captured length */
    TEST_ASSERT_EQUAL_UINT16(20, header.length);

    TEST_ASSERT_EQUAL_HEX16(0xabcd, header.checksum);

    /* Advertised payload length: 12 bytes */
    TEST_ASSERT_EQUAL_UINT(
        12, header.length - UDP_HEADER_LEN
    );
}


/* Test a datagram whose entire payload was omitted by snaplen */
void test_parse_udp_snaplen_header_only(void)
{
    uint8_t data[] = {
        0xc0, 0x00,
        0x00, 0x35,
        0x00, 0x14,              /* UDP length: 20 */
        0xab, 0xcd

        /* None of the 12 payload bytes were captured */
    };

    udp_header_t header = {0};

    TEST_ASSERT_TRUE(
        parse_udp(data, sizeof(data), 20, &header)
    );

    TEST_ASSERT_EQUAL_UINT16(20, header.length);
    TEST_ASSERT_EQUAL_HEX16(0xabcd, header.checksum);
}


/* Test a truncated datagram with an invalid advertised length */
void test_parse_udp_snaplen_invalid_length(void)
{
    uint8_t data[] = {
        0xc0, 0x00,
        0x00, 0x35,
        0x00, 0x18,              /* Invalid UDP length: 24 */
        0xab, 0xcd,

        /* Partially captured payload */
        0x11, 0x22, 0x33, 0x44
    };

    udp_header_t header = {0};

    /* UDP length exceeds the advertised IPv4 payload of 20 */
    TEST_ASSERT_FALSE(
        parse_udp(data, sizeof(data), 20, &header)
    );
}

/* Test a UDP length smaller than the IPv4 payload length */
void test_parse_udp_length_less_than_ip_payload(void)
{
    uint8_t data[] = {
        0xc0, 0x00,
        0x00, 0x35,
        0x00, 0x0c,              /* UDP length: 12 */
        0xab, 0xcd,

        /* UDP payload: 4 bytes */
        0x11, 0x22, 0x33, 0x44,

        /* Additional IPv4 payload bytes beyond UDP length */
        0xff, 0xff, 0xff, 0xff
    };

    udp_header_t header = {0};

    TEST_ASSERT_TRUE(
        parse_udp(data, sizeof(data), 16, &header)
    );

    /* Preserve UDP length rather than IPv4 payload length */
    TEST_ASSERT_EQUAL_UINT16(12, header.length);

    TEST_ASSERT_EQUAL_UINT(
        4, header.length - UDP_HEADER_LEN
    );
}

/* Test a UDP datagram with no checksum */
void test_parse_udp_zero_checksum(void)
{
    uint8_t data[] = {
        0xc0, 0x00,
        0x00, 0x35,
        0x00, 0x08,
        0x00, 0x00               /* Checksum not computed */
    };

    udp_header_t header = {0};

    TEST_ASSERT_TRUE(
        parse_udp(data, sizeof(data), 8, &header)
    );

    TEST_ASSERT_EQUAL_HEX16(0x0000, header.checksum);
}


/* Test the maximum possible UDP checksum field value */
void test_parse_udp_maximum_checksum(void)
{
    uint8_t data[] = {
        0xc0, 0x00,
        0x00, 0x35,
        0x00, 0x08,
        0xff, 0xff
    };

    udp_header_t header = {0};

    TEST_ASSERT_TRUE(
        parse_udp(data, sizeof(data), 8, &header)
    );

    TEST_ASSERT_EQUAL_HEX16(0xffff, header.checksum);
}


/* Test that checksum verification is deferred */
void test_parse_udp_nonzero_checksum(void)
{
    uint8_t data[] = {
        0xc0, 0x00,
        0x00, 0x35,
        0x00, 0x08,
        0x12, 0x34
    };

    udp_header_t header = {0};

    TEST_ASSERT_TRUE(
        parse_udp(data, sizeof(data), 8, &header)
    );

    TEST_ASSERT_EQUAL_HEX16(0x1234, header.checksum);
}

/* Test the minimum and maximum UDP port values */
void test_parse_udp_port_boundaries(void)
{
    uint8_t data[] = {
        0x00, 0x00,              /* Source port: 0 */
        0xff, 0xff,              /* Destination port: 65535 */
        0x00, 0x08,
        0xab, 0xcd
    };

    udp_header_t header = {0};

    TEST_ASSERT_TRUE(
        parse_udp(data, sizeof(data), 8, &header)
    );

    TEST_ASSERT_EQUAL_UINT16(0, header.src_port);
    TEST_ASSERT_EQUAL_UINT16(UINT16_MAX, header.dst_port);

    /* Reverse the boundary values */
    data[0] = 0xff;
    data[1] = 0xff;
    data[2] = 0x00;
    data[3] = 0x00;

    TEST_ASSERT_TRUE(
        parse_udp(data, sizeof(data), 8, &header)
    );

    TEST_ASSERT_EQUAL_UINT16(UINT16_MAX, header.src_port);
    TEST_ASSERT_EQUAL_UINT16(0, header.dst_port);
}

/* Test the maximum UDP length possible over IPv4 */
void test_parse_udp_maximum_ipv4_udp_length(void)
{
    uint8_t data[] = {
        0xc0, 0x00,
        0x00, 0x35,
        0xff, 0xeb,              /* UDP length: 65515 */
        0xab, 0xcd
    };

    udp_header_t header = {0};

    /* Simulate a capture containing only the UDP header */
    TEST_ASSERT_TRUE(
        parse_udp(data, sizeof(data), 65515, &header)
    );

    TEST_ASSERT_EQUAL_UINT16(65515, header.length);

    TEST_ASSERT_EQUAL_UINT(
        65507, header.length - UDP_HEADER_LEN
    );
}


/* Test a maximum UDP length field exceeding the IPv4 limit */
void test_parse_udp_length_field_over_ipv4_limit(void)
{
    uint8_t data[] = {
        0xc0, 0x00,
        0x00, 0x35,
        0xff, 0xff,              /* UDP length: 65535 */
        0xab, 0xcd
    };

    udp_header_t header = {0};

    TEST_ASSERT_FALSE(
        parse_udp(data, sizeof(data), 65515, &header)
    );
}

/* Test a UDP datagram containing an odd-length payload */
void test_parse_udp_odd_payload_length(void)
{
    uint8_t data[] = {
        0xc0, 0x00,
        0x00, 0x35,
        0x00, 0x0b,              /* UDP length: 11 */
        0xab, 0xcd,

        /* Payload: 3 bytes */
        0x11, 0x22, 0x33
    };

    udp_header_t header = {0};

    TEST_ASSERT_TRUE(
        parse_udp(data, sizeof(data), 11, &header)
    );

    TEST_ASSERT_EQUAL_UINT16(11, header.length);

    TEST_ASSERT_EQUAL_UINT(
        3, header.length - UDP_HEADER_LEN
    );
}

/* Test that a malformed UDP header does not modify the output */
void test_parse_udp_preserve_header_on_failure(void)
{
    uint8_t data[] = {
        0xc0, 0x00,
        0x00, 0x35,
        0x00, 0x14,              /* Invalid UDP length: 20 */
        0xab, 0xcd
    };

    udp_header_t header = {
        .src_port = 12345,
        .dst_port = 67,
        .length = 16,
        .checksum = 0x9876
    };

    udp_header_t previous_header = header;

    /* UDP length exceeds the IPv4 payload length */
    TEST_ASSERT_FALSE(
        parse_udp(data, sizeof(data), 12, &header)
    );

    /* Verify that every field remains unchanged */
    TEST_ASSERT_EQUAL_UINT16(
        previous_header.src_port, header.src_port
    );

    TEST_ASSERT_EQUAL_UINT16(
        previous_header.dst_port, header.dst_port
    );

    TEST_ASSERT_EQUAL_UINT16(
        previous_header.length, header.length
    );

    TEST_ASSERT_EQUAL_HEX16(
        previous_header.checksum, header.checksum
    );
}

/* Test a NULL IPv4 header pointer */
void test_ipv4_is_fragment_null_header(void)
{
    TEST_ASSERT_FALSE(ipv4_is_fragment(NULL));
}

/* Test a datagram with no flags and a zero fragment offset */
void test_ipv4_is_fragment_unfragmented(void)
{
    ipv4_header_t header = {
        .flags_fragment = 0x0000
    };

    TEST_ASSERT_FALSE(ipv4_is_fragment(&header));
}

/* Test a datagram with the More Fragments flag set */
void test_ipv4_is_fragment_more_fragments(void)
{
    ipv4_header_t header = {
        .flags_fragment = IPV4_MORE_FRAGMENTS
    };

    TEST_ASSERT_TRUE(ipv4_is_fragment(&header));
}

/* Test a datagram with a nonzero fragment offset */
void test_ipv4_is_fragment_nonzero_offset(void)
{
    ipv4_header_t header = {
        .flags_fragment = 0x0010
    };

    TEST_ASSERT_TRUE(ipv4_is_fragment(&header));
}

/* Test a datagram with both MF and a nonzero fragment offset */
void test_ipv4_is_fragment_mf_and_offset(void)
{
    ipv4_header_t header = {
        .flags_fragment = IPV4_MORE_FRAGMENTS | 0x0010
    };

    TEST_ASSERT_TRUE(ipv4_is_fragment(&header));
}

/* Test a datagram with only the Don't Fragment flag set */
void test_ipv4_is_fragment_dont_fragment(void)
{
    ipv4_header_t header = {
        .flags_fragment = 0x4000
    };

    TEST_ASSERT_FALSE(ipv4_is_fragment(&header));
}

/* Test a datagram with only the reserved flag set */
void test_ipv4_is_fragment_reserved_flag(void)
{
    ipv4_header_t header = {
        .flags_fragment = 0x8000
    };

    TEST_ASSERT_FALSE(ipv4_is_fragment(&header));
}

/* Test the smallest possible nonzero fragment offset */
void test_ipv4_is_fragment_minimum_offset(void)
{
    ipv4_header_t header = {
        .flags_fragment = 0x0001
    };

    TEST_ASSERT_TRUE(ipv4_is_fragment(&header));
}

/* Test the maximum possible fragment offset */
void test_ipv4_is_fragment_maximum_offset(void)
{
    ipv4_header_t header = {
        .flags_fragment = IPV4_FRAGMENT_OFFSET
    };

    TEST_ASSERT_TRUE(ipv4_is_fragment(&header));
}

/* Test DF with a nonzero fragment offset */
void test_ipv4_is_fragment_df_and_offset(void)
{
    ipv4_header_t header = {
        .flags_fragment = 0x4001
    };

    TEST_ASSERT_TRUE(ipv4_is_fragment(&header));
}

/* Test the maximum possible flags_fragment value */
void test_ipv4_is_fragment_all_bits_set(void)
{
    ipv4_header_t header = {
        .flags_fragment = UINT16_MAX
    };

    TEST_ASSERT_TRUE(ipv4_is_fragment(&header));
}

/* Test that fragmentation detection does not modify the header */
void test_ipv4_is_fragment_preserve_header(void)
{
    ipv4_header_t header = {
        .flags_fragment = 0x2010
    };

    uint16_t previous_flags = header.flags_fragment;

    TEST_ASSERT_TRUE(ipv4_is_fragment(&header));

    TEST_ASSERT_EQUAL_HEX16(
        previous_flags, header.flags_fragment
    );
}


/* Test a NULL pointer with a nonzero length */
void test_internet_checksum_null_data(void)
{
    TEST_ASSERT_EQUAL_HEX16(
        0x0000, internet_checksum(NULL, 1)
    );
}


/* Test a NULL pointer with a zero length */
void test_internet_checksum_null_zero_length(void)
{
    TEST_ASSERT_EQUAL_HEX16(
        0xffff, internet_checksum(NULL, 0)
    );
}

/* Test a non-NULL pointer with a zero length */
void test_internet_checksum_zero_length(void)
{
    uint8_t data[] = {0xab};

    TEST_ASSERT_EQUAL_HEX16(
        0xffff, internet_checksum(data, 0)
    );
}

/* Test a single zero byte */
void test_internet_checksum_single_zero_byte(void)
{
    uint8_t data[] = {0x00};

    TEST_ASSERT_EQUAL_HEX16(
        0xffff, internet_checksum(data, sizeof(data))
    );
}


/* Test a single nonzero byte */
void test_internet_checksum_single_byte(void)
{
    uint8_t data[] = {0x01};

    TEST_ASSERT_EQUAL_HEX16(
        0xfeff, internet_checksum(data, sizeof(data))
    );
}


/* Test the maximum possible single-byte value */
void test_internet_checksum_single_maximum_byte(void)
{
    uint8_t data[] = {0xff};

    TEST_ASSERT_EQUAL_HEX16(
        0x00ff, internet_checksum(data, sizeof(data))
    );
}

/* Test a single complete 16-bit word */
void test_internet_checksum_single_word(void)
{
    uint8_t data[] = {
        0x12, 0x34
    };

    TEST_ASSERT_EQUAL_HEX16(
        0xedcb, internet_checksum(data, sizeof(data))
    );
}

/* Test an even-length input containing multiple words */
void test_internet_checksum_even_length(void)
{
    uint8_t data[] = {
        0x12, 0x34,
        0x56, 0x78
    };

    TEST_ASSERT_EQUAL_HEX16(
        0x9753, internet_checksum(data, sizeof(data))
    );
}

/* Test an odd-length input requiring zero padding */
void test_internet_checksum_odd_length(void)
{
    uint8_t data[] = {
        0x12, 0x34, 0x56
    };

    TEST_ASSERT_EQUAL_HEX16(
        0x97cb, internet_checksum(data, sizeof(data))
    );
}

/* Test an even-length input containing only zeros */
void test_internet_checksum_all_zeros_even(void)
{
    uint8_t data[] = {
        0x00, 0x00,
        0x00, 0x00
    };

    TEST_ASSERT_EQUAL_HEX16(
        0xffff, internet_checksum(data, sizeof(data))
    );
}


/* Test an odd-length input containing only zeros */
void test_internet_checksum_all_zeros_odd(void)
{
    uint8_t data[] = {
        0x00, 0x00, 0x00
    };

    TEST_ASSERT_EQUAL_HEX16(
        0xffff, internet_checksum(data, sizeof(data))
    );
}

/* Test a single word with all bits set */
void test_internet_checksum_maximum_word(void)
{
    uint8_t data[] = {
        0xff, 0xff
    };

    TEST_ASSERT_EQUAL_HEX16(
        0x0000, internet_checksum(data, sizeof(data))
    );
}


/* Test multiple words with all bits set */
void test_internet_checksum_all_ones_even(void)
{
    uint8_t data[] = {
        0xff, 0xff,
        0xff, 0xff
    };

    TEST_ASSERT_EQUAL_HEX16(
        0x0000, internet_checksum(data, sizeof(data))
    );
}

/* Test a sum that generates a carry beyond 16 bits */
void test_internet_checksum_carry(void)
{
    uint8_t data[] = {
        0xff, 0xff,
        0x00, 0x02
    };

    TEST_ASSERT_EQUAL_HEX16(
        0xfffd, internet_checksum(data, sizeof(data))
    );
}

/* Test multiple words that generate repeated carries */
void test_internet_checksum_repeated_carry(void)
{
    uint8_t data[] = {
        0xff, 0xff,
        0xff, 0xff,
        0xff, 0xff,
        0x00, 0x01
    };

    TEST_ASSERT_EQUAL_HEX16(
        0xfffe, internet_checksum(data, sizeof(data))
    );
}

/* Test a carry generated when processing the final odd byte */
void test_internet_checksum_odd_length_carry(void)
{
    uint8_t data[] = {
        0xff, 0xff, 0xff
    };

    TEST_ASSERT_EQUAL_HEX16(
        0x00ff, internet_checksum(data, sizeof(data))
    );
}

/* Test a known Internet checksum example from RFC 1071 */
void test_internet_checksum_rfc1071_example(void)
{
    uint8_t data[] = {
        0x00, 0x01,
        0xf2, 0x03,
        0xf4, 0xf5,
        0xf6, 0xf7
    };

    TEST_ASSERT_EQUAL_HEX16(
        0x220d, internet_checksum(data, sizeof(data))
    );
}

/* Test verification of data containing a valid checksum */
void test_internet_checksum_valid_checksum(void)
{
    uint8_t data[] = {
        0x12, 0x34,              /* Original data */
        0xed, 0xcb               /* Correct checksum */
    };

    TEST_ASSERT_EQUAL_HEX16(
        0x0000, internet_checksum(data, sizeof(data))
    );
}

/* Test verification of data containing an incorrect checksum */
void test_internet_checksum_invalid_checksum(void)
{
    uint8_t data[] = {
        0x12, 0x34,              /* Original data */
        0xed, 0xca               /* Incorrect checksum */
    };

    TEST_ASSERT_EQUAL_HEX16(
        0x0001, internet_checksum(data, sizeof(data))
    );
}

/* Test detecting corruption in checksummed data */
void test_internet_checksum_corrupted_data(void)
{
    uint8_t data[] = {
        0x12, 0x34,
        0xed, 0xcb
    };

    /* Verify the original data */
    TEST_ASSERT_EQUAL_HEX16(
        0x0000, internet_checksum(data, sizeof(data))
    );

    /* Corrupt one bit of the original data */
    data[1] ^= 0x01;

    /* The previously valid checksum should no longer verify */
    TEST_ASSERT_EQUAL_HEX16(
        0xfffe, internet_checksum(data, sizeof(data))
    );
}

/* Test generating, storing, and verifying a checksum */
void test_internet_checksum_generate_and_verify(void)
{
    uint8_t data[] = {
        0x12, 0x34,
        0x56, 0x78,
        0x00, 0x00               /* Empty checksum field */
    };

    /* Generate the checksum */
    uint16_t checksum = internet_checksum(data, sizeof(data));

    TEST_ASSERT_EQUAL_HEX16(0x9753, checksum);

    /* Store the checksum in network byte order */
    data[4] = (uint8_t)(checksum >> 8);
    data[5] = (uint8_t)(checksum & 0xff);

    TEST_ASSERT_EQUAL_HEX8(0x97, data[4]);
    TEST_ASSERT_EQUAL_HEX8(0x53, data[5]);

    /* Verify the complete data including the checksum */
    TEST_ASSERT_EQUAL_HEX16(
        0x0000, internet_checksum(data, sizeof(data))
    );
}

/* Test that odd-length checksum calculation preserves the input */
void test_internet_checksum_preserve_data(void)
{
    uint8_t data[] = {
        0x12, 0x34, 0x56
    };

    uint8_t expected[] = {
        0x12, 0x34, 0x56
    };

    TEST_ASSERT_EQUAL_HEX16(
        0x97cb, internet_checksum(data, sizeof(data))
    );

    /* Verify that the original bytes remain unchanged */
    TEST_ASSERT_EQUAL_HEX8_ARRAY(
        expected, data, sizeof(data)
    );
}

/* Test that bytes beyond the specified length are ignored */
void test_internet_checksum_ignore_extra_bytes(void)
{
    uint8_t data[] = {
        0x12, 0x34, 0x56,
        0xff                     /* Outside the specified length */
    };

    /* Calculate the checksum of only the first three bytes */
    TEST_ASSERT_EQUAL_HEX16(
        0x97cb, internet_checksum(data, 3)
    );

    /* Verify that the extra byte was not overwritten */
    TEST_ASSERT_EQUAL_HEX8(0xff, data[3]);
}

/* Test checksum calculation with a large input */
void test_internet_checksum_large_input(void)
{
    static uint8_t data[140000];

    /* Fill the buffer with maximum 16-bit word values */
    memset(data, 0xff, sizeof(data));

    TEST_ASSERT_EQUAL_HEX16(
        0x0000, internet_checksum(data, sizeof(data))
    );
}


/* Test an IPv4 header containing a valid checksum */
void test_ipv4_checksum_valid_correct_checksum(void)
{
    uint8_t data[] = {
        0x45,                    /* Version: 4, IHL: 5 */
        0x00,                    /* Type of Service */
        0x00, 0x28,              /* Total length: 40 */
        0x12, 0x34,              /* Identification */
        0x40, 0x00,              /* Don't Fragment flag */
        0x40,                    /* TTL: 64 */
        0x06,                    /* Protocol: TCP */
        0xa5, 0x48,              /* Valid checksum */
        0xc0, 0xa8, 0x01, 0x01,  /* Source IP: 192.168.1.1 */
        0xc0, 0xa8, 0x01, 0x02   /* Destination IP: 192.168.1.2 */
    };

    TEST_ASSERT_TRUE(
        ipv4_checksum_valid(data, sizeof(data), 20)
    );
}

/* Test an IPv4 header containing an incorrect checksum */
void test_ipv4_checksum_valid_incorrect_checksum(void)
{
    uint8_t data[] = {
        0x45,
        0x00,
        0x00, 0x28,
        0x12, 0x34,
        0x40, 0x00,
        0x40,
        0x06,
        0xa5, 0x49,              /* Incorrect checksum */
        0xc0, 0xa8, 0x01, 0x01,
        0xc0, 0xa8, 0x01, 0x02
    };

    TEST_ASSERT_FALSE(
        ipv4_checksum_valid(data, sizeof(data), 20)
    );
}

/* Test a NULL input data pointer */
void test_ipv4_checksum_valid_null_data(void)
{
    TEST_ASSERT_FALSE(
        ipv4_checksum_valid(NULL, 20, 20)
    );
}

/* Test a header length that is exactly one byte too small */
void test_ipv4_checksum_valid_header_too_small(void)
{
    uint8_t data[20] = {0};

    TEST_ASSERT_FALSE(
        ipv4_checksum_valid(data, sizeof(data), 19)
    );
}


/* Test a header length of zero */
void test_ipv4_checksum_valid_zero_header_length(void)
{
    uint8_t data[20] = {0};

    TEST_ASSERT_FALSE(
        ipv4_checksum_valid(data, sizeof(data), 0)
    );
}


/* Test an aligned header length below the minimum */
void test_ipv4_checksum_valid_small_aligned_header(void)
{
    uint8_t data[20] = {0};

    TEST_ASSERT_FALSE(
        ipv4_checksum_valid(data, sizeof(data), 16)
    );
}

/* Test a header length exceeding the IPv4 maximum */
void test_ipv4_checksum_valid_header_too_large(void)
{
    uint8_t data[64] = {0};

    TEST_ASSERT_FALSE(
        ipv4_checksum_valid(data, sizeof(data), 64)
    );
}


/* Test a header length exactly one byte above the maximum */
void test_ipv4_checksum_valid_header_above_maximum(void)
{
    uint8_t data[61] = {0};

    TEST_ASSERT_FALSE(
        ipv4_checksum_valid(data, sizeof(data), 61)
    );
}


/* Test an extremely large header length */
void test_ipv4_checksum_valid_header_size_max(void)
{
    uint8_t data[20] = {0};

    TEST_ASSERT_FALSE(
        ipv4_checksum_valid(data, sizeof(data), SIZE_MAX)
    );
}

/* Test an unaligned IPv4 header length */
void test_ipv4_checksum_valid_unaligned_header(void)
{
    uint8_t data[21] = {0};

    TEST_ASSERT_FALSE(
        ipv4_checksum_valid(data, sizeof(data), 21)
    );
}


/* Test an unaligned header length near the maximum */
void test_ipv4_checksum_valid_unaligned_maximum(void)
{
    uint8_t data[59] = {0};

    TEST_ASSERT_FALSE(
        ipv4_checksum_valid(data, sizeof(data), 59)
    );
}

/* Test an incomplete minimum-length IPv4 header */
void test_ipv4_checksum_valid_incomplete_header(void)
{
    uint8_t data[19] = {0};

    TEST_ASSERT_FALSE(
        ipv4_checksum_valid(data, sizeof(data), 20)
    );
}


/* Test zero captured bytes */
void test_ipv4_checksum_valid_zero_captured_length(void)
{
    uint8_t data[1] = {0};

    TEST_ASSERT_FALSE(
        ipv4_checksum_valid(data, 0, 20)
    );
}


/* Test a header with incomplete IPv4 options */
void test_ipv4_checksum_valid_incomplete_options(void)
{
    uint8_t data[23] = {
        0x46                     /* IHL: 6 (24 bytes) */
    };

    TEST_ASSERT_FALSE(
        ipv4_checksum_valid(data, sizeof(data), 24)
    );
}


/* Test an incomplete maximum-length IPv4 header */
void test_ipv4_checksum_valid_incomplete_maximum(void)
{
    uint8_t data[59] = {
        0x4f                     /* IHL: 15 (60 bytes) */
    };

    TEST_ASSERT_FALSE(
        ipv4_checksum_valid(data, sizeof(data), 60)
    );
}

/* Test a valid IPv4 checksum covering header options */
void test_ipv4_checksum_valid_with_options(void)
{
    uint8_t data[] = {
        0x46,                    /* Version: 4, IHL: 6 */
        0x00,
        0x00, 0x2c,              /* Total length: 44 */
        0x12, 0x34,
        0x40, 0x00,
        0x40,
        0x06,
        0xa3, 0x43,              /* Valid checksum */
        0xc0, 0xa8, 0x01, 0x01,
        0xc0, 0xa8, 0x01, 0x02,

        /* IPv4 options: 4 bytes */
        0x01, 0x01, 0x00, 0x00
    };

    TEST_ASSERT_TRUE(
        ipv4_checksum_valid(data, sizeof(data), 24)
    );

    /* Verifying only the first 20 bytes must fail */
    TEST_ASSERT_FALSE(
        ipv4_checksum_valid(data, sizeof(data), 20)
    );
}

/* Test detection of corruption inside IPv4 options */
void test_ipv4_checksum_valid_corrupted_options(void)
{
    uint8_t data[] = {
        0x46,
        0x00,
        0x00, 0x2c,
        0x12, 0x34,
        0x40, 0x00,
        0x40,
        0x06,
        0xa3, 0x43,
        0xc0, 0xa8, 0x01, 0x01,
        0xc0, 0xa8, 0x01, 0x02,
        0x01, 0x01, 0x00, 0x00
    };

    /* Verify the original header */
    TEST_ASSERT_TRUE(
        ipv4_checksum_valid(data, sizeof(data), 24)
    );

    /* Corrupt one bit in the options */
    data[20] ^= 0x01;

    /* The checksum should no longer verify */
    TEST_ASSERT_FALSE(
        ipv4_checksum_valid(data, sizeof(data), 24)
    );
}

/* Test a valid checksum for a 60-byte IPv4 header */
void test_ipv4_checksum_valid_maximum_header(void)
{
    uint8_t data[60] = {
        0x4f,                    /* Version: 4, IHL: 15 */
        0x00,
        0x00, 0x3c,              /* Total length: 60 */
        0x12, 0x34,
        0x40, 0x00,
        0x40,
        0x06,
        0x9b, 0x34,              /* Valid checksum */
        0xc0, 0xa8, 0x01, 0x01,
        0xc0, 0xa8, 0x01, 0x02

        /* Remaining 40 option bytes initialized to zero */
    };

    TEST_ASSERT_TRUE(
        ipv4_checksum_valid(data, sizeof(data), 60)
    );

    /* Corrupt the final option byte */
    data[59] = 0x01;

    TEST_ASSERT_FALSE(
        ipv4_checksum_valid(data, sizeof(data), 60)
    );
}

/* Test that IPv4 payload bytes are excluded from verification */
void test_ipv4_checksum_valid_ignore_payload(void)
{
    uint8_t data[40] = {
        /* IPv4 header: 20 bytes */
        0x45,
        0x00,
        0x00, 0x28,
        0x12, 0x34,
        0x40, 0x00,
        0x40,
        0x06,
        0xa5, 0x48,
        0xc0, 0xa8, 0x01, 0x01,
        0xc0, 0xa8, 0x01, 0x02,

        /* IPv4 payload: 20 bytes */
        0x11, 0x22, 0x33, 0x44,
        0x55, 0x66, 0x77, 0x88,
        0x99, 0xaa, 0xbb, 0xcc,
        0xdd, 0xee, 0xff, 0x00,
        0x12, 0x34, 0x56, 0x78
    };

    TEST_ASSERT_TRUE(
        ipv4_checksum_valid(data, sizeof(data), 20)
    );

    /* Modify the first and last payload bytes */
    data[20] ^= 0xff;
    data[39] ^= 0xff;

    /* Payload corruption must not affect the IPv4 checksum */
    TEST_ASSERT_TRUE(
        ipv4_checksum_valid(data, sizeof(data), 20)
    );
}

/* Test verification of a partially captured IPv4 datagram */
void test_ipv4_checksum_valid_snaplen(void)
{
    uint8_t data[30] = {
        0x45,
        0x00,
        0x00, 0x28,              /* Total length: 40 */
        0x12, 0x34,
        0x40, 0x00,
        0x40,
        0x06,
        0xa5, 0x48,
        0xc0, 0xa8, 0x01, 0x01,
        0xc0, 0xa8, 0x01, 0x02,

        /* Only 10 of the 20 payload bytes were captured */
        0x11, 0x22, 0x33, 0x44,
        0x55, 0x66, 0x77, 0x88,
        0x99, 0xaa
    };

    TEST_ASSERT_TRUE(
        ipv4_checksum_valid(data, sizeof(data), 20)
    );

    /* Verification also succeeds if no payload was captured */
    TEST_ASSERT_TRUE(
        ipv4_checksum_valid(data, 20, 20)
    );
}

/* Test that Ethernet padding is excluded from verification */
void test_ipv4_checksum_valid_ignore_padding(void)
{
    uint8_t data[46] = {
        /* IPv4 header: 20 bytes */
        0x45,
        0x00,
        0x00, 0x28,
        0x12, 0x34,
        0x40, 0x00,
        0x40,
        0x06,
        0xa5, 0x48,
        0xc0, 0xa8, 0x01, 0x01,
        0xc0, 0xa8, 0x01, 0x02,

        /* IPv4 payload: 20 bytes */
        0x11, 0x22, 0x33, 0x44,
        0x55, 0x66, 0x77, 0x88,
        0x99, 0xaa, 0xbb, 0xcc,
        0xdd, 0xee, 0xff, 0x00,
        0x12, 0x34, 0x56, 0x78,

        /* Ethernet padding: 6 bytes */
        0x11, 0x22, 0x33, 0x44, 0x55, 0x66
    };

    TEST_ASSERT_TRUE(
        ipv4_checksum_valid(data, sizeof(data), 20)
    );

    /* Modify the Ethernet padding */
    data[40] ^= 0xff;
    data[45] ^= 0xff;

    TEST_ASSERT_TRUE(
        ipv4_checksum_valid(data, sizeof(data), 20)
    );
}

/* Test detection of corruption in an IPv4 header field */
void test_ipv4_checksum_valid_corrupted_header(void)
{
    uint8_t data[] = {
        0x45,
        0x00,
        0x00, 0x28,
        0x12, 0x34,
        0x40, 0x00,
        0x40,                    /* TTL: 64 */
        0x06,
        0xa5, 0x48,
        0xc0, 0xa8, 0x01, 0x01,
        0xc0, 0xa8, 0x01, 0x02
    };

    /* Verify the original header */
    TEST_ASSERT_TRUE(
        ipv4_checksum_valid(data, sizeof(data), 20)
    );

    /* Modify the TTL without updating the checksum */
    data[8] = 0x3f;

    TEST_ASSERT_FALSE(
        ipv4_checksum_valid(data, sizeof(data), 20)
    );

    /* Restore the original TTL */
    data[8] = 0x40;

    TEST_ASSERT_TRUE(
        ipv4_checksum_valid(data, sizeof(data), 20)
    );
}

/* Test an incorrect IPv4 checksum field containing zero */
void test_ipv4_checksum_valid_zero_checksum(void)
{
    uint8_t data[] = {
        0x45,
        0x00,
        0x00, 0x28,
        0x12, 0x34,
        0x40, 0x00,
        0x40,
        0x06,
        0x00, 0x00,              /* Incorrect checksum */
        0xc0, 0xa8, 0x01, 0x01,
        0xc0, 0xa8, 0x01, 0x02
    };

    TEST_ASSERT_FALSE(
        ipv4_checksum_valid(data, sizeof(data), 20)
    );
}

/* Test a legitimate IPv4 checksum value of zero */
void test_ipv4_checksum_valid_correct_zero_checksum(void)
{
    uint8_t data[] = {
        0x45,
        0x00,
        0x00, 0x28,
        0xb7, 0x7c,              /* Identification: adjusted */
        0x40, 0x00,
        0x40,
        0x06,
        0x00, 0x00,              /* Valid zero checksum */
        0xc0, 0xa8, 0x01, 0x01,
        0xc0, 0xa8, 0x01, 0x02
    };

    TEST_ASSERT_TRUE(
        ipv4_checksum_valid(data, sizeof(data), 20)
    );
}

/* Test generating and verifying an IPv4 header checksum */
void test_ipv4_checksum_valid_generated_checksum(void)
{
    uint8_t data[] = {
        0x45,
        0x00,
        0x00, 0x28,
        0x12, 0x34,
        0x40, 0x00,
        0x40,
        0x06,
        0x00, 0x00,              /* Empty checksum field */
        0xc0, 0xa8, 0x01, 0x01,
        0xc0, 0xa8, 0x01, 0x02
    };

    /* Generate the checksum */
    uint16_t checksum = internet_checksum(data, sizeof(data));

    TEST_ASSERT_EQUAL_HEX16(0xa548, checksum);

    /* Store the checksum in network byte order */
    data[10] = (uint8_t)(checksum >> 8);
    data[11] = (uint8_t)(checksum & 0xff);

    TEST_ASSERT_EQUAL_HEX8(0xa5, data[10]);
    TEST_ASSERT_EQUAL_HEX8(0x48, data[11]);

    /* Verify the completed IPv4 header */
    TEST_ASSERT_TRUE(
        ipv4_checksum_valid(data, sizeof(data), 20)
    );
}

/* Test that checksum verification preserves the input buffer */
void test_ipv4_checksum_valid_preserve_data(void)
{
    uint8_t data[] = {
        0x45,
        0x00,
        0x00, 0x28,
        0x12, 0x34,
        0x40, 0x00,
        0x40,
        0x06,
        0xa5, 0x48,
        0xc0, 0xa8, 0x01, 0x01,
        0xc0, 0xa8, 0x01, 0x02
    };

    uint8_t expected[sizeof(data)];

    /* Save the original header */
    memcpy(expected, data, sizeof(data));

    TEST_ASSERT_TRUE(
        ipv4_checksum_valid(data, sizeof(data), 20)
    );

    /* Verify that every byte remains unchanged */
    TEST_ASSERT_EQUAL_HEX8_ARRAY(
        expected, data, sizeof(data)
    );
}

/* Test a TCP segment containing a valid checksum */
void test_transport_checksum_tcp_valid(void)
{
    uint8_t data[] = {
        0xc0, 0x00,              /* Source port: 49152 */
        0x00, 0x50,              /* Destination port: 80 */
        0x12, 0x34, 0x56, 0x78,  /* Sequence number */
        0x9a, 0xbc, 0xde, 0xf0,  /* Acknowledgment number */
        0x50,                    /* Data offset: 5 */
        0x12,                    /* SYN and ACK flags */
        0xfa, 0xf0,              /* Window size */
        0x8e, 0xe3,              /* Valid TCP checksum */
        0x00, 0x00               /* Urgent pointer */
    };

    TEST_ASSERT_EQUAL_INT(
        CHECKSUM_OK,
        transport_checksum(
            data, sizeof(data), 20,
            0xc0a80101,          /* Source: 192.168.1.1 */
            0xc0a80102,          /* Destination: 192.168.1.2 */
            PROTO_TCP, 0x8ee3
        )
    );
}

/* Test a TCP segment containing an incorrect checksum */
void test_transport_checksum_tcp_invalid(void)
{
    uint8_t data[] = {
        0xc0, 0x00,
        0x00, 0x50,
        0x12, 0x34, 0x56, 0x78,
        0x9a, 0xbc, 0xde, 0xf0,
        0x50,
        0x12,
        0xfa, 0xf0,
        0x8e, 0xe4,              /* Incorrect checksum */
        0x00, 0x00
    };

    TEST_ASSERT_EQUAL_INT(
        CHECKSUM_BAD,
        transport_checksum(
            data, sizeof(data), 20,
            0xc0a80101, 0xc0a80102,
            PROTO_TCP, 0x8ee4
        )
    );
}

/* Test a UDP datagram containing a valid checksum */
void test_transport_checksum_udp_valid(void)
{
    uint8_t data[] = {
        0xc0, 0x00,              /* Source port: 49152 */
        0x00, 0x35,              /* Destination port: 53 */
        0x00, 0x0c,              /* UDP length: 12 */
        0x77, 0xe6,              /* Valid UDP checksum */

        /* Payload: 4 bytes */
        0x11, 0x22, 0x33, 0x44
    };

    TEST_ASSERT_EQUAL_INT(
        CHECKSUM_OK,
        transport_checksum(
            data, sizeof(data), 12,
            0xc0a80101, 0xc0a80102,
            PROTO_UDP, 0x77e6
        )
    );
}

/* Test a UDP datagram containing an incorrect checksum */
void test_transport_checksum_udp_invalid(void)
{
    uint8_t data[] = {
        0xc0, 0x00,
        0x00, 0x35,
        0x00, 0x0c,
        0x77, 0xe7,              /* Incorrect checksum */
        0x11, 0x22, 0x33, 0x44
    };

    TEST_ASSERT_EQUAL_INT(
        CHECKSUM_BAD,
        transport_checksum(
            data, sizeof(data), 12,
            0xc0a80101, 0xc0a80102,
            PROTO_UDP, 0x77e7
        )
    );
}

/* Test a NULL transport segment pointer */
void test_transport_checksum_null_data(void)
{
    TEST_ASSERT_EQUAL_INT(
        CHECKSUM_BAD,
        transport_checksum(
            NULL, 20, 20,
            0xc0a80101, 0xc0a80102,
            PROTO_TCP, 0x8ee3
        )
    );
}

/* Test an unsupported transport protocol */
void test_transport_checksum_invalid_protocol(void)
{
    uint8_t data[20] = {0};

    TEST_ASSERT_EQUAL_INT(
        CHECKSUM_BAD,
        transport_checksum(
            data, sizeof(data), 20,
            0xc0a80101, 0xc0a80102,
            1,                   /* ICMP */
            0x1234
        )
    );
}

/* Test a TCP segment length smaller than 20 bytes */
void test_transport_checksum_tcp_short_segment(void)
{
    uint8_t data[19] = {0};

    TEST_ASSERT_EQUAL_INT(
        CHECKSUM_BAD,
        transport_checksum(
            data, sizeof(data), 19,
            0xc0a80101, 0xc0a80102,
            PROTO_TCP, 0x1234
        )
    );
}


/* Test a TCP segment length of zero */
void test_transport_checksum_tcp_zero_length(void)
{
    uint8_t data[1] = {0};

    TEST_ASSERT_EQUAL_INT(
        CHECKSUM_BAD,
        transport_checksum(
            data, 0, 0,
            0xc0a80101, 0xc0a80102,
            PROTO_TCP, 0x1234
        )
    );
}

/* Test a UDP segment length smaller than eight bytes */
void test_transport_checksum_udp_short_segment(void)
{
    uint8_t data[7] = {0};

    TEST_ASSERT_EQUAL_INT(
        CHECKSUM_BAD,
        transport_checksum(
            data, sizeof(data), 7,
            0xc0a80101, 0xc0a80102,
            PROTO_UDP, 0x1234
        )
    );
}


/* Test a UDP segment length of zero */
void test_transport_checksum_udp_zero_length(void)
{
    uint8_t data[1] = {0};

    TEST_ASSERT_EQUAL_INT(
        CHECKSUM_BAD,
        transport_checksum(
            data, 0, 0,
            0xc0a80101, 0xc0a80102,
            PROTO_UDP, 0x1234
        )
    );
}

/* Test a UDP datagram with an omitted checksum */
void test_transport_checksum_udp_none(void)
{
    uint8_t data[] = {
        0xc0, 0x00,
        0x00, 0x35,
        0x00, 0x0c,
        0x00, 0x00,              /* Omitted checksum */
        0x11, 0x22, 0x33, 0x44
    };

    TEST_ASSERT_EQUAL_INT(
        CHECKSUM_NONE,
        transport_checksum(
            data, sizeof(data), 12,
            0xc0a80101, 0xc0a80102,
            PROTO_UDP, 0x0000
        )
    );
}

/* Test a TCP segment with an incorrect zero checksum */
void test_transport_checksum_tcp_zero_invalid(void)
{
    uint8_t data[] = {
        0xc0, 0x00,
        0x00, 0x50,
        0x12, 0x34, 0x56, 0x78,
        0x9a, 0xbc, 0xde, 0xf0,
        0x50,
        0x12,
        0xfa, 0xf0,
        0x00, 0x00,              /* Incorrect zero checksum */
        0x00, 0x00
    };

    TEST_ASSERT_EQUAL_INT(
        CHECKSUM_BAD,
        transport_checksum(
            data, sizeof(data), 20,
            0xc0a80101, 0xc0a80102,
            PROTO_TCP, 0x0000
        )
    );
}

/* Test a TCP segment with a legitimate zero checksum */
void test_transport_checksum_tcp_zero_valid(void)
{
    uint8_t data[] = {
        0xc0, 0x00,
        0x00, 0x50,
        0x12, 0x34, 0x56, 0x78,
        0x9a, 0xbc, 0xde, 0xf0,
        0x50,
        0x12,
        0xfa, 0xf0,
        0x00, 0x00,              /* Valid zero checksum */
        0x8e, 0xe3               /* Adjusted urgent pointer */
    };

    TEST_ASSERT_EQUAL_INT(
        CHECKSUM_OK,
        transport_checksum(
            data, sizeof(data), 20,
            0xc0a80101, 0xc0a80102,
            PROTO_TCP, 0x0000
        )
    );
}

/* Test a partially captured TCP segment */
void test_transport_checksum_tcp_partial(void)
{
    uint8_t data[] = {
        0xc0, 0x00,
        0x00, 0x50,
        0x12, 0x34, 0x56, 0x78,
        0x9a, 0xbc, 0xde, 0xf0,
        0x50,
        0x12,
        0xfa, 0xf0,
        0x4a, 0xbe,
        0x00, 0x00,

        /* Only one of three payload bytes was captured */
        0x11
    };

    TEST_ASSERT_EQUAL_INT(
        CHECKSUM_PARTIAL,
        transport_checksum(
            data, sizeof(data), 23,
            0xc0a80101, 0xc0a80102,
            PROTO_TCP, 0x4abe
        )
    );
}

/* Test a partially captured UDP datagram */
void test_transport_checksum_udp_partial(void)
{
    uint8_t data[] = {
        0xc0, 0x00,
        0x00, 0x35,
        0x00, 0x0c,              /* Advertised length: 12 */
        0x77, 0xe6,

        /* Only two of four payload bytes were captured */
        0x11, 0x22
    };

    TEST_ASSERT_EQUAL_INT(
        CHECKSUM_PARTIAL,
        transport_checksum(
            data, sizeof(data), 12,
            0xc0a80101, 0xc0a80102,
            PROTO_UDP, 0x77e6
        )
    );
}

/* Test a partially captured UDP datagram with no checksum */
void test_transport_checksum_udp_partial_none(void)
{
    uint8_t data[] = {
        0xc0, 0x00,
        0x00, 0x35,
        0x00, 0x0c,
        0x00, 0x00,

        /* Partially captured payload */
        0x11, 0x22
    };

    TEST_ASSERT_EQUAL_INT(
        CHECKSUM_NONE,
        transport_checksum(
            data, sizeof(data), 12,
            0xc0a80101, 0xc0a80102,
            PROTO_UDP, 0x0000
        )
    );
}

/* Test a valid TCP checksum with an odd-length payload */
void test_transport_checksum_tcp_odd_length(void)
{
    uint8_t data[] = {
        0xc0, 0x00,
        0x00, 0x50,
        0x12, 0x34, 0x56, 0x78,
        0x9a, 0xbc, 0xde, 0xf0,
        0x50,
        0x12,
        0xfa, 0xf0,
        0x4a, 0xbe,              /* Valid checksum */
        0x00, 0x00,

        /* Payload: 3 bytes */
        0x11, 0x22, 0x33
    };

    TEST_ASSERT_EQUAL_INT(
        CHECKSUM_OK,
        transport_checksum(
            data, sizeof(data), 23,
            0xc0a80101, 0xc0a80102,
            PROTO_TCP, 0x4abe
        )
    );
}

/* Test a valid UDP checksum with an odd-length payload */
void test_transport_checksum_udp_odd_length(void)
{
    uint8_t data[] = {
        0xc0, 0x00,
        0x00, 0x35,
        0x00, 0x0b,              /* UDP length: 11 */
        0x78, 0x2c,              /* Valid checksum */

        /* Payload: 3 bytes */
        0x11, 0x22, 0x33
    };

    TEST_ASSERT_EQUAL_INT(
        CHECKSUM_OK,
        transport_checksum(
            data, sizeof(data), 11,
            0xc0a80101, 0xc0a80102,
            PROTO_UDP, 0x782c
        )
    );
}

/* Test a valid checksum for the minimum UDP datagram length */
void test_transport_checksum_udp_minimum_length(void)
{
    uint8_t data[] = {
        0xc0, 0x00,
        0x00, 0x35,
        0x00, 0x08,              /* UDP length: 8 */
        0xbc, 0x54               /* Valid checksum */
    };

    TEST_ASSERT_EQUAL_INT(
        CHECKSUM_OK,
        transport_checksum(
            data, sizeof(data), 8,
            0xc0a80101, 0xc0a80102,
            PROTO_UDP, 0xbc54
        )
    );
}

/* Test that changing the source IP invalidates the checksum */
void test_transport_checksum_invalid_source_ip(void)
{
    uint8_t data[] = {
        0xc0, 0x00,
        0x00, 0x35,
        0x00, 0x0c,
        0x77, 0xe6,
        0x11, 0x22, 0x33, 0x44
    };

    /* Verify the original source IP */
    TEST_ASSERT_EQUAL_INT(
        CHECKSUM_OK,
        transport_checksum(
            data, sizeof(data), 12,
            0xc0a80101, 0xc0a80102,
            PROTO_UDP, 0x77e6
        )
    );

    /* Change the source IP to 192.168.1.3 */
    TEST_ASSERT_EQUAL_INT(
        CHECKSUM_BAD,
        transport_checksum(
            data, sizeof(data), 12,
            0xc0a80103, 0xc0a80102,
            PROTO_UDP, 0x77e6
        )
    );
}

/* Test that changing the destination IP invalidates the checksum */
void test_transport_checksum_invalid_destination_ip(void)
{
    uint8_t data[] = {
        0xc0, 0x00,
        0x00, 0x35,
        0x00, 0x0c,
        0x77, 0xe6,
        0x11, 0x22, 0x33, 0x44
    };

    /* Verify the original destination IP */
    TEST_ASSERT_EQUAL_INT(
        CHECKSUM_OK,
        transport_checksum(
            data, sizeof(data), 12,
            0xc0a80101, 0xc0a80102,
            PROTO_UDP, 0x77e6
        )
    );

    /* Change the destination IP to 192.168.1.3 */
    TEST_ASSERT_EQUAL_INT(
        CHECKSUM_BAD,
        transport_checksum(
            data, sizeof(data), 12,
            0xc0a80101, 0xc0a80103,
            PROTO_UDP, 0x77e6
        )
    );
}

/* Test that the protocol number influences the checksum */
void test_transport_checksum_protocol_mismatch(void)
{
    uint8_t data[] = {
        0xc0, 0x00,
        0x00, 0x50,
        0x12, 0x34, 0x56, 0x78,
        0x9a, 0xbc, 0xde, 0xf0,
        0x50,
        0x12,
        0xfa, 0xf0,
        0x8e, 0xe3,
        0x00, 0x00
    };

    /* Verify using the correct protocol number */
    TEST_ASSERT_EQUAL_INT(
        CHECKSUM_OK,
        transport_checksum(
            data, sizeof(data), 20,
            0xc0a80101, 0xc0a80102,
            PROTO_TCP, 0x8ee3
        )
    );

    /* Verify using a different pseudo header protocol number */
    TEST_ASSERT_EQUAL_INT(
        CHECKSUM_BAD,
        transport_checksum(
            data, sizeof(data), 20,
            0xc0a80101, 0xc0a80102,
            PROTO_UDP, 0x8ee3
        )
    );
}

/* Test that an incorrect segment length invalidates the checksum */
void test_transport_checksum_length_mismatch(void)
{
    uint8_t data[] = {
        0xc0, 0x00,
        0x00, 0x35,
        0x00, 0x0c,
        0x77, 0xe6,
        0x11, 0x22, 0x33, 0x44
    };

    /* Verify using the correct length */
    TEST_ASSERT_EQUAL_INT(
        CHECKSUM_OK,
        transport_checksum(
            data, sizeof(data), 12,
            0xc0a80101, 0xc0a80102,
            PROTO_UDP, 0x77e6
        )
    );

    /* Verify using an incorrect segment length */
    TEST_ASSERT_EQUAL_INT(
        CHECKSUM_BAD,
        transport_checksum(
            data, sizeof(data), 10,
            0xc0a80101, 0xc0a80102,
            PROTO_UDP, 0x77e6
        )
    );
}

/* Test detection of corruption within a TCP payload */
void test_transport_checksum_tcp_corrupted_payload(void)
{
    uint8_t data[] = {
        0xc0, 0x00,
        0x00, 0x50,
        0x12, 0x34, 0x56, 0x78,
        0x9a, 0xbc, 0xde, 0xf0,
        0x50,
        0x12,
        0xfa, 0xf0,
        0x4a, 0xbe,
        0x00, 0x00,

        /* Payload */
        0x11, 0x22, 0x33
    };

    TEST_ASSERT_EQUAL_INT(
        CHECKSUM_OK,
        transport_checksum(
            data, sizeof(data), 23,
            0xc0a80101, 0xc0a80102,
            PROTO_TCP, 0x4abe
        )
    );

    /* Corrupt the final payload byte */
    data[22] ^= 0x01;

    TEST_ASSERT_EQUAL_INT(
        CHECKSUM_BAD,
        transport_checksum(
            data, sizeof(data), 23,
            0xc0a80101, 0xc0a80102,
            PROTO_TCP, 0x4abe
        )
    );
}

/* Test detection of corruption within a UDP payload */
void test_transport_checksum_udp_corrupted_payload(void)
{
    uint8_t data[] = {
        0xc0, 0x00,
        0x00, 0x35,
        0x00, 0x0c,
        0x77, 0xe6,
        0x11, 0x22, 0x33, 0x44
    };

    TEST_ASSERT_EQUAL_INT(
        CHECKSUM_OK,
        transport_checksum(
            data, sizeof(data), 12,
            0xc0a80101, 0xc0a80102,
            PROTO_UDP, 0x77e6
        )
    );

    /* Corrupt the first payload byte */
    data[8] ^= 0x01;

    TEST_ASSERT_EQUAL_INT(
        CHECKSUM_BAD,
        transport_checksum(
            data, sizeof(data), 12,
            0xc0a80101, 0xc0a80102,
            PROTO_UDP, 0x77e6
        )
    );
}

/* Test that bytes beyond the TCP segment are ignored */
void test_transport_checksum_tcp_ignore_padding(void)
{
    uint8_t data[] = {
        /* TCP header: 20 bytes */
        0xc0, 0x00,
        0x00, 0x50,
        0x12, 0x34, 0x56, 0x78,
        0x9a, 0xbc, 0xde, 0xf0,
        0x50,
        0x12,
        0xfa, 0xf0,
        0x8e, 0xe3,
        0x00, 0x00,

        /* Additional padding bytes */
        0x11, 0x22, 0x33, 0x44, 0x55, 0x66
    };

    TEST_ASSERT_EQUAL_INT(
        CHECKSUM_OK,
        transport_checksum(
            data, sizeof(data), 20,
            0xc0a80101, 0xc0a80102,
            PROTO_TCP, 0x8ee3
        )
    );

    /* Modify padding without affecting checksum verification */
    data[20] ^= 0xff;
    data[25] ^= 0xff;

    TEST_ASSERT_EQUAL_INT(
        CHECKSUM_OK,
        transport_checksum(
            data, sizeof(data), 20,
            0xc0a80101, 0xc0a80102,
            PROTO_TCP, 0x8ee3
        )
    );
}

/* Test that bytes beyond the UDP length are ignored */
void test_transport_checksum_udp_ignore_padding(void)
{
    uint8_t data[] = {
        /* UDP header and payload: 12 bytes */
        0xc0, 0x00,
        0x00, 0x35,
        0x00, 0x0c,
        0x77, 0xe6,
        0x11, 0x22, 0x33, 0x44,

        /* Additional bytes outside UDP length */
        0x55, 0x66, 0x77, 0x88
    };

    TEST_ASSERT_EQUAL_INT(
        CHECKSUM_OK,
        transport_checksum(
            data, sizeof(data), 12,
            0xc0a80101, 0xc0a80102,
            PROTO_UDP, 0x77e6
        )
    );

    /* Modify the additional bytes */
    data[12] ^= 0xff;
    data[15] ^= 0xff;

    TEST_ASSERT_EQUAL_INT(
        CHECKSUM_OK,
        transport_checksum(
            data, sizeof(data), 12,
            0xc0a80101, 0xc0a80102,
            PROTO_UDP, 0x77e6
        )
    );
}

/* Test odd-length checksum calculation with extra captured bytes */
void test_transport_checksum_odd_length_ignore_extra(void)
{
    uint8_t data[] = {
        0xc0, 0x00,
        0x00, 0x35,
        0x00, 0x0b,
        0x78, 0x2c,

        /* UDP payload: 3 bytes */
        0x11, 0x22, 0x33,

        /* Byte outside the advertised UDP length */
        0xff
    };

    TEST_ASSERT_EQUAL_INT(
        CHECKSUM_OK,
        transport_checksum(
            data, sizeof(data), 11,
            0xc0a80101, 0xc0a80102,
            PROTO_UDP, 0x782c
        )
    );

    TEST_ASSERT_EQUAL_HEX8(0xff, data[11]);
}

/* Test checksum calculation with maximum-value payload bytes */
void test_transport_checksum_repeated_carry(void)
{
    uint8_t data[] = {
        0xc0, 0x00,
        0x00, 0x50,
        0x12, 0x34, 0x56, 0x78,
        0x9a, 0xbc, 0xde, 0xf0,
        0x50,
        0x12,
        0xfa, 0xf0,
        0x8e, 0xe1,              /* Valid checksum */
        0x00, 0x00,

        /* Maximum-value 16-bit payload word */
        0xff, 0xff
    };

    TEST_ASSERT_EQUAL_INT(
        CHECKSUM_OK,
        transport_checksum(
            data, sizeof(data), 22,
            0xc0a80101, 0xc0a80102,
            PROTO_TCP, 0x8ee1
        )
    );
}

/* Test malformed UDP length with an omitted checksum */
void test_transport_checksum_udp_invalid_length_none(void)
{
    uint8_t data[] = {
        0xc0, 0x00,
        0x00, 0x35,
        0x00, 0x07,              /* Invalid UDP length */
        0x00, 0x00               /* Omitted checksum */
    };

    TEST_ASSERT_EQUAL_INT(
        CHECKSUM_BAD,
        transport_checksum(
            data, sizeof(data), 7,
            0xc0a80101, 0xc0a80102,
            PROTO_UDP, 0x0000
        )
    );
}

/* Test a valid advertised segment length with zero captured bytes */
void test_transport_checksum_zero_captured_length(void)
{
    uint8_t data[1] = {0};

    TEST_ASSERT_EQUAL_INT(
        CHECKSUM_PARTIAL,
        transport_checksum(
            data, 0, 20,
            0xc0a80101, 0xc0a80102,
            PROTO_TCP, 0x1234
        )
    );
}

/* Test that transport checksum verification preserves the input */
void test_transport_checksum_preserve_data(void)
{
    uint8_t data[] = {
        0xc0, 0x00,
        0x00, 0x35,
        0x00, 0x0b,
        0x78, 0x2c,
        0x11, 0x22, 0x33
    };

    uint8_t expected[sizeof(data)];

    /* Save the original UDP datagram */
    memcpy(expected, data, sizeof(data));

    TEST_ASSERT_EQUAL_INT(
        CHECKSUM_OK,
        transport_checksum(
            data, sizeof(data), 11,
            0xc0a80101, 0xc0a80102,
            PROTO_UDP, 0x782c
        )
    );

    /* Verify that every original byte remains unchanged */
    TEST_ASSERT_EQUAL_HEX8_ARRAY(
        expected, data, sizeof(data)
    );
}


/* Test the string representation of CHECKSUM_OK */
void test_checksum_status_string_ok(void)
{
    TEST_ASSERT_EQUAL_STRING(
        "ok", checksum_status_string(CHECKSUM_OK)
    );
}

/* Test the string representation of CHECKSUM_BAD */
void test_checksum_status_string_bad(void)
{
    TEST_ASSERT_EQUAL_STRING(
        "bad", checksum_status_string(CHECKSUM_BAD)
    );
}

/* Test the string representation of CHECKSUM_NONE */
void test_checksum_status_string_none(void)
{
    TEST_ASSERT_EQUAL_STRING(
        "none", checksum_status_string(CHECKSUM_NONE)
    );
}

/* Test the string representation of CHECKSUM_PARTIAL */
void test_checksum_status_string_partial(void)
{
    TEST_ASSERT_EQUAL_STRING(
        "partial", checksum_status_string(CHECKSUM_PARTIAL)
    );
}

/* Test an unrecognized checksum status */
void test_checksum_status_string_unknown(void)
{
    TEST_ASSERT_EQUAL_STRING(
        "unknown", checksum_status_string((checksum_status_t)99)
    );
}


/* Test formatting a valid Ethernet MAC address */
void test_format_mac_valid(void)
{
    uint8_t mac[] = {
        0x00, 0x22, 0x5f, 0x4d, 0x5e, 0x6f
    };

    char out[MAC_STR_LEN] = {0};

    TEST_ASSERT_TRUE(
        format_mac(mac, sizeof(mac), out, sizeof(out))
    );

    TEST_ASSERT_EQUAL_STRING("00:22:5f:4d:5e:6f", out);
}

/* Test a NULL MAC address pointer */
void test_format_mac_null_mac(void)
{
    char out[MAC_STR_LEN] = {0};

    TEST_ASSERT_FALSE(
        format_mac(NULL, MAC_ADDR_LEN, out, sizeof(out))
    );
}


/* Test a NULL output buffer pointer */
void test_format_mac_null_out(void)
{
    uint8_t mac[] = {
        0x00, 0x22, 0x5f, 0x4d, 0x5e, 0x6f
    };

    TEST_ASSERT_FALSE(
        format_mac(mac, sizeof(mac), NULL, MAC_STR_LEN)
    );
}

/* Test a MAC address that is one byte too short */
void test_format_mac_short_mac(void)
{
    uint8_t mac[] = {
        0x00, 0x22, 0x5f, 0x4d, 0x5e
    };

    char out[MAC_STR_LEN] = {0};

    TEST_ASSERT_FALSE(
        format_mac(mac, sizeof(mac), out, sizeof(out))
    );
}


/* Test a MAC address that is one byte too long */
void test_format_mac_long_mac(void)
{
    uint8_t mac[] = {
        0x00, 0x22, 0x5f, 0x4d, 0x5e, 0x6f, 0xff
    };

    char out[MAC_STR_LEN] = {0};

    TEST_ASSERT_FALSE(
        format_mac(mac, sizeof(mac), out, sizeof(out))
    );
}


/* Test a MAC address length of zero */
void test_format_mac_zero_mac_length(void)
{
    uint8_t mac[MAC_ADDR_LEN] = {0};

    char out[MAC_STR_LEN] = {0};

    TEST_ASSERT_FALSE(
        format_mac(mac, 0, out, sizeof(out))
    );
}

/* Test an output buffer that is one byte too small */
void test_format_mac_short_output(void)
{
    uint8_t mac[] = {
        0x00, 0x22, 0x5f, 0x4d, 0x5e, 0x6f
    };

    char out[MAC_STR_LEN - 1] = {0};

    TEST_ASSERT_FALSE(
        format_mac(mac, sizeof(mac), out, sizeof(out))
    );
}


/* Test an output buffer with a specified length of zero */
void test_format_mac_zero_output_length(void)
{
    uint8_t mac[] = {
        0x00, 0x22, 0x5f, 0x4d, 0x5e, 0x6f
    };

    char out[MAC_STR_LEN] = {0};

    TEST_ASSERT_FALSE(
        format_mac(mac, sizeof(mac), out, 0)
    );
}


/* Test an output buffer containing only one byte */
void test_format_mac_single_byte_output(void)
{
    uint8_t mac[] = {
        0x00, 0x22, 0x5f, 0x4d, 0x5e, 0x6f
    };

    char out[1] = {0};

    TEST_ASSERT_FALSE(
        format_mac(mac, sizeof(mac), out, sizeof(out))
    );
}

/* Test the minimum valid output buffer size */
void test_format_mac_exact_output_size(void)
{
    uint8_t mac[] = {
        0x12, 0x34, 0x56, 0x78, 0x9a, 0xbc
    };

    char out[MAC_STR_LEN];

    /* Initialize the buffer with nonzero characters */
    memset(out, 'X', sizeof(out));

    TEST_ASSERT_TRUE(
        format_mac(mac, sizeof(mac), out, sizeof(out))
    );

    TEST_ASSERT_EQUAL_CHAR('\0', out[MAC_STR_LEN - 1]);

    TEST_ASSERT_EQUAL_STRING("12:34:56:78:9a:bc", out);

    TEST_ASSERT_EQUAL_UINT(17, strlen(out));
}

/* Test an output buffer larger than the required size */
void test_format_mac_large_output(void)
{
    uint8_t mac[] = {
        0x12, 0x34, 0x56, 0x78, 0x9a, 0xbc
    };

    char out[32];

    memset(out, 'X', sizeof(out));

    TEST_ASSERT_TRUE(
        format_mac(mac, sizeof(mac), out, sizeof(out))
    );

    TEST_ASSERT_EQUAL_CHAR('\0', out[17]);
    TEST_ASSERT_EQUAL_STRING("12:34:56:78:9a:bc", out);

    /* Verify that bytes beyond the string remain unchanged */
    for (size_t i = MAC_STR_LEN; i < sizeof(out); i++) {
        TEST_ASSERT_EQUAL_CHAR('X', out[i]);
    }
}

/* Test that single-digit hexadecimal values have leading zeros */
void test_format_mac_leading_zeros(void)
{
    uint8_t mac[] = {
        0x00, 0x01, 0x02, 0x09, 0x0a, 0x0f
    };

    char out[MAC_STR_LEN] = {0};

    TEST_ASSERT_TRUE(
        format_mac(mac, sizeof(mac), out, sizeof(out))
    );

    TEST_ASSERT_EQUAL_STRING("00:01:02:09:0a:0f", out);
    TEST_ASSERT_EQUAL_UINT(17, strlen(out));
}

/* Test that hexadecimal letters are formatted in lowercase */
void test_format_mac_lowercase(void)
{
    uint8_t mac[] = {
        0xab, 0xcd, 0xef, 0xfa, 0xbc, 0xde
    };

    char out[MAC_STR_LEN] = {0};

    TEST_ASSERT_TRUE(
        format_mac(mac, sizeof(mac), out, sizeof(out))
    );

    TEST_ASSERT_EQUAL_STRING("ab:cd:ef:fa:bc:de", out);
}

/* Test formatting the minimum MAC address value */
void test_format_mac_all_zeros(void)
{
    uint8_t mac[MAC_ADDR_LEN] = {0};

    char out[MAC_STR_LEN] = {0};

    TEST_ASSERT_TRUE(
        format_mac(mac, sizeof(mac), out, sizeof(out))
    );

    TEST_ASSERT_EQUAL_STRING("00:00:00:00:00:00", out);
}

/* Test formatting the Ethernet broadcast MAC address */
void test_format_mac_broadcast(void)
{
    uint8_t mac[] = {
        0xff, 0xff, 0xff, 0xff, 0xff, 0xff
    };

    char out[MAC_STR_LEN] = {0};

    TEST_ASSERT_TRUE(
        format_mac(mac, sizeof(mac), out, sizeof(out))
    );

    TEST_ASSERT_EQUAL_STRING("ff:ff:ff:ff:ff:ff", out);
}

/* Test the positions of the colon separators */
void test_format_mac_separators(void)
{
    uint8_t mac[] = {
        0x12, 0x34, 0x56, 0x78, 0x9a, 0xbc
    };

    char out[MAC_STR_LEN] = {0};

    TEST_ASSERT_TRUE(
        format_mac(mac, sizeof(mac), out, sizeof(out))
    );

    TEST_ASSERT_EQUAL_CHAR(':', out[2]);
    TEST_ASSERT_EQUAL_CHAR(':', out[5]);
    TEST_ASSERT_EQUAL_CHAR(':', out[8]);
    TEST_ASSERT_EQUAL_CHAR(':', out[11]);
    TEST_ASSERT_EQUAL_CHAR(':', out[14]);

    /* Verify that no trailing colon is included */
    TEST_ASSERT_EQUAL_CHAR('b', out[15]);
    TEST_ASSERT_EQUAL_CHAR('c', out[16]);
    TEST_ASSERT_EQUAL_CHAR('\0', out[17]);
}

/* Test that a NULL input does not modify the output buffer */
void test_format_mac_preserve_output_null_mac(void)
{
    char out[MAC_STR_LEN] = "unchanged";

    TEST_ASSERT_FALSE(
        format_mac(NULL, MAC_ADDR_LEN, out, sizeof(out))
    );

    TEST_ASSERT_EQUAL_STRING("unchanged", out);
}


/* Test that an invalid MAC length does not modify the output */
void test_format_mac_preserve_output_invalid_mac_length(void)
{
    uint8_t mac[] = {
        0x00, 0x22, 0x5f, 0x4d, 0x5e
    };

    char out[MAC_STR_LEN] = "unchanged";

    TEST_ASSERT_FALSE(
        format_mac(mac, sizeof(mac), out, sizeof(out))
    );

    TEST_ASSERT_EQUAL_STRING("unchanged", out);
}


/* Test that an insufficient output buffer remains unchanged */
void test_format_mac_preserve_output_short_buffer(void)
{
    uint8_t mac[] = {
        0x00, 0x22, 0x5f, 0x4d, 0x5e, 0x6f
    };

    char out[MAC_STR_LEN - 1] = "unchanged";

    TEST_ASSERT_FALSE(
        format_mac(mac, sizeof(mac), out, sizeof(out))
    );

    TEST_ASSERT_EQUAL_STRING("unchanged", out);
}

/* Test that formatting does not modify the input MAC address */
void test_format_mac_preserve_input(void)
{
    uint8_t mac[] = {
        0x00, 0x22, 0x5f, 0x4d, 0x5e, 0x6f
    };

    uint8_t expected[] = {
        0x00, 0x22, 0x5f, 0x4d, 0x5e, 0x6f
    };

    char out[MAC_STR_LEN] = {0};

    TEST_ASSERT_TRUE(
        format_mac(mac, sizeof(mac), out, sizeof(out))
    );

    TEST_ASSERT_EQUAL_HEX8_ARRAY(
        expected, mac, MAC_ADDR_LEN
    );
}

/* Test formatting a valid IPv4 address */
void test_format_ip_valid(void)
{
    uint32_t addr = 0xc0a8010a;
    char out[IP_STR_LEN] = {0};

    TEST_ASSERT_TRUE(
        format_ip(addr, out, sizeof(out))
    );

    TEST_ASSERT_EQUAL_STRING("192.168.1.10", out);
}

/* Test a NULL output buffer pointer */
void test_format_ip_null_out(void)
{
    uint32_t addr = 0xc0a8010a;

    TEST_ASSERT_FALSE(
        format_ip(addr, NULL, IP_STR_LEN)
    );
}

/* Test an output buffer that is one byte too small */
void test_format_ip_short_output(void)
{
    uint32_t addr = 0xffffffff;
    char out[IP_STR_LEN - 1] = {0};

    TEST_ASSERT_FALSE(
        format_ip(addr, out, sizeof(out))
    );
}


/* Test an output buffer with a specified length of zero */
void test_format_ip_zero_output_length(void)
{
    uint32_t addr = 0xc0a8010a;
    char out[IP_STR_LEN] = {0};

    TEST_ASSERT_FALSE(
        format_ip(addr, out, 0)
    );
}


/* Test an output buffer containing only one byte */
void test_format_ip_single_byte_output(void)
{
    uint32_t addr = 0xc0a8010a;
    char out[1] = {0};

    TEST_ASSERT_FALSE(
        format_ip(addr, out, sizeof(out))
    );
}

/* Test the minimum valid output buffer size */
void test_format_ip_exact_output_size(void)
{
    uint32_t addr = 0xffffffff;
    char out[IP_STR_LEN];

    /* Initialize the buffer with nonzero characters */
    memset(out, 'X', sizeof(out));

    TEST_ASSERT_TRUE(
        format_ip(addr, out, sizeof(out))
    );

    TEST_ASSERT_EQUAL_CHAR('\0', out[IP_STR_LEN - 1]);
    TEST_ASSERT_EQUAL_STRING("255.255.255.255", out);
    TEST_ASSERT_EQUAL_UINT(15, strlen(out));
}

/* Test an output buffer larger than the required size */
void test_format_ip_large_output(void)
{
    uint32_t addr = 0xffffffff;
    char out[32];

    memset(out, 'X', sizeof(out));

    TEST_ASSERT_TRUE(
        format_ip(addr, out, sizeof(out))
    );

    TEST_ASSERT_EQUAL_CHAR('\0', out[15]);
    TEST_ASSERT_EQUAL_STRING("255.255.255.255", out);

    /* Verify that bytes beyond the string remain unchanged */
    for (size_t i = IP_STR_LEN; i < sizeof(out); i++) {
        TEST_ASSERT_EQUAL_CHAR('X', out[i]);
    }
}

/* Test formatting the minimum IPv4 address */
void test_format_ip_all_zeros(void)
{
    uint32_t addr = 0x00000000;
    char out[IP_STR_LEN] = {0};

    TEST_ASSERT_TRUE(
        format_ip(addr, out, sizeof(out))
    );

    TEST_ASSERT_EQUAL_STRING("0.0.0.0", out);
    TEST_ASSERT_EQUAL_UINT(7, strlen(out));
}

/* Test formatting the maximum IPv4 address */
void test_format_ip_broadcast(void)
{
    uint32_t addr = UINT32_MAX;
    char out[IP_STR_LEN] = {0};

    TEST_ASSERT_TRUE(
        format_ip(addr, out, sizeof(out))
    );

    TEST_ASSERT_EQUAL_STRING("255.255.255.255", out);
    TEST_ASSERT_EQUAL_UINT(15, strlen(out));
}

/* Test that IPv4 octets are formatted in the correct order */
void test_format_ip_byte_order(void)
{
    uint32_t addr = 0x01020304;
    char out[IP_STR_LEN] = {0};

    TEST_ASSERT_TRUE(
        format_ip(addr, out, sizeof(out))
    );

    TEST_ASSERT_EQUAL_STRING("1.2.3.4", out);
}


/* Test byte order with octets containing their highest bit set */
void test_format_ip_high_byte_values(void)
{
    uint32_t addr = 0x80a0c0e0;
    char out[IP_STR_LEN] = {0};

    TEST_ASSERT_TRUE(
        format_ip(addr, out, sizeof(out))
    );

    TEST_ASSERT_EQUAL_STRING("128.160.192.224", out);
}

/* Test extraction of the first IPv4 octet */
void test_format_ip_first_octet(void)
{
    char out[IP_STR_LEN] = {0};

    TEST_ASSERT_TRUE(
        format_ip(0xff000000, out, sizeof(out))
    );

    TEST_ASSERT_EQUAL_STRING("255.0.0.0", out);
}


/* Test extraction of the second IPv4 octet */
void test_format_ip_second_octet(void)
{
    char out[IP_STR_LEN] = {0};

    TEST_ASSERT_TRUE(
        format_ip(0x00ff0000, out, sizeof(out))
    );

    TEST_ASSERT_EQUAL_STRING("0.255.0.0", out);
}


/* Test extraction of the third IPv4 octet */
void test_format_ip_third_octet(void)
{
    char out[IP_STR_LEN] = {0};

    TEST_ASSERT_TRUE(
        format_ip(0x0000ff00, out, sizeof(out))
    );

    TEST_ASSERT_EQUAL_STRING("0.0.255.0", out);
}


/* Test extraction of the fourth IPv4 octet */
void test_format_ip_fourth_octet(void)
{
    char out[IP_STR_LEN] = {0};

    TEST_ASSERT_TRUE(
        format_ip(0x000000ff, out, sizeof(out))
    );

    TEST_ASSERT_EQUAL_STRING("0.0.0.255", out);
}

/* Test that IPv4 octets do not contain leading zeros */
void test_format_ip_no_leading_zeros(void)
{
    uint32_t addr = 0x01090a00;
    char out[IP_STR_LEN] = {0};

    TEST_ASSERT_TRUE(
        format_ip(addr, out, sizeof(out))
    );

    TEST_ASSERT_EQUAL_STRING("1.9.10.0", out);
}

/* Test octets at decimal digit boundaries */
void test_format_ip_decimal_boundaries(void)
{
    uint32_t addr = 0x090a6364;
    char out[IP_STR_LEN] = {0};

    TEST_ASSERT_TRUE(
        format_ip(addr, out, sizeof(out))
    );

    TEST_ASSERT_EQUAL_STRING("9.10.99.100", out);
}

/* Test formatting an IPv4 loopback address */
void test_format_ip_loopback(void)
{
    uint32_t addr = 0x7f000001;
    char out[IP_STR_LEN] = {0};

    TEST_ASSERT_TRUE(
        format_ip(addr, out, sizeof(out))
    );

    TEST_ASSERT_EQUAL_STRING("127.0.0.1", out);
}

/* Test formatting an IPv4 multicast address */
void test_format_ip_multicast(void)
{
    uint32_t addr = 0xe0000001;
    char out[IP_STR_LEN] = {0};

    TEST_ASSERT_TRUE(
        format_ip(addr, out, sizeof(out))
    );

    TEST_ASSERT_EQUAL_STRING("224.0.0.1", out);
}

/* Test null termination when the address uses fewer than 15 characters */
void test_format_ip_short_string_termination(void)
{
    uint32_t addr = 0x01020304;
    char out[IP_STR_LEN];

    memset(out, 'X', sizeof(out));

    TEST_ASSERT_TRUE(
        format_ip(addr, out, sizeof(out))
    );

    TEST_ASSERT_EQUAL_CHAR('\0', out[7]);
    TEST_ASSERT_EQUAL_STRING("1.2.3.4", out);
    TEST_ASSERT_EQUAL_UINT(7, strlen(out));

    /* Verify that bytes beyond the terminator remain unchanged */
    for (size_t i = 8; i < sizeof(out); i++) {
        TEST_ASSERT_EQUAL_CHAR('X', out[i]);
    }
}

/* Test a smaller buffer that could hold the particular address */
void test_format_ip_short_address_small_buffer(void)
{
    uint32_t addr = 0x00000000;

    /* "0.0.0.0" requires only eight bytes including the terminator */
    char out[8] = {0};

    TEST_ASSERT_FALSE(
        format_ip(addr, out, sizeof(out))
    );
}

/* Test that an insufficient output buffer remains unchanged */
void test_format_ip_preserve_output_short_buffer(void)
{
    uint32_t addr = 0xc0a8010a;
    char out[IP_STR_LEN - 1] = "unchanged";

    TEST_ASSERT_FALSE(
        format_ip(addr, out, sizeof(out))
    );

    TEST_ASSERT_EQUAL_STRING("unchanged", out);
}


/* Test that a specified output length of zero preserves the buffer */
void test_format_ip_preserve_output_zero_length(void)
{
    uint32_t addr = 0xc0a8010a;
    char out[IP_STR_LEN] = "unchanged";

    TEST_ASSERT_FALSE(
        format_ip(addr, out, 0)
    );

    TEST_ASSERT_EQUAL_STRING("unchanged", out);
}

/* Test reusing the same buffer for multiple IPv4 addresses */
void test_format_ip_reuse_output(void)
{
    char out[IP_STR_LEN] = {0};

    /* Format the longest possible IPv4 address */
    TEST_ASSERT_TRUE(
        format_ip(UINT32_MAX, out, sizeof(out))
    );

    TEST_ASSERT_EQUAL_STRING("255.255.255.255", out);

    /* Replace it with a shorter IPv4 address */
    TEST_ASSERT_TRUE(
        format_ip(0x01020304, out, sizeof(out))
    );

    TEST_ASSERT_EQUAL_STRING("1.2.3.4", out);
    TEST_ASSERT_EQUAL_CHAR('\0', out[7]);
    TEST_ASSERT_EQUAL_UINT(7, strlen(out));

    /* Replace it with another longer address */
    TEST_ASSERT_TRUE(
        format_ip(0xc0a8010a, out, sizeof(out))
    );

    TEST_ASSERT_EQUAL_STRING("192.168.1.10", out);
}

/* Test a NULL output buffer pointer */
void test_format_tcp_flags_null_out(void)
{
    TEST_ASSERT_FALSE(
        format_tcp_flags(TCP_SYN, NULL, TCP_FLAGS_STR_LEN)
    );
}

/* Test an output buffer that is one byte too small */
void test_format_tcp_flags_short_output(void)
{
    char out[TCP_FLAGS_STR_LEN - 1] = {0};

    TEST_ASSERT_FALSE(
        format_tcp_flags(0xff, out, sizeof(out))
    );
}


/* Test an output buffer with a specified length of zero */
void test_format_tcp_flags_zero_output_length(void)
{
    char out[TCP_FLAGS_STR_LEN] = {0};

    TEST_ASSERT_FALSE(
        format_tcp_flags(TCP_SYN, out, 0)
    );
}


/* Test an output buffer containing only one byte */
void test_format_tcp_flags_single_byte_output(void)
{
    char out[1] = {0};

    TEST_ASSERT_FALSE(
        format_tcp_flags(TCP_SYN, out, sizeof(out))
    );
}

/* Test formatting a TCP header with no flags set */
void test_format_tcp_flags_none(void)
{
    char out[TCP_FLAGS_STR_LEN] = {0};

    TEST_ASSERT_TRUE(
        format_tcp_flags(0x00, out, sizeof(out))
    );

    TEST_ASSERT_EQUAL_STRING("none", out);
}

/* Test formatting the FIN flag */
void test_format_tcp_flags_fin(void)
{
    char out[TCP_FLAGS_STR_LEN] = {0};

    TEST_ASSERT_TRUE(
        format_tcp_flags(TCP_FIN, out, sizeof(out))
    );

    TEST_ASSERT_EQUAL_STRING("F", out);
}


/* Test formatting the SYN flag */
void test_format_tcp_flags_syn(void)
{
    char out[TCP_FLAGS_STR_LEN] = {0};

    TEST_ASSERT_TRUE(
        format_tcp_flags(TCP_SYN, out, sizeof(out))
    );

    TEST_ASSERT_EQUAL_STRING("S", out);
}


/* Test formatting the RST flag */
void test_format_tcp_flags_rst(void)
{
    char out[TCP_FLAGS_STR_LEN] = {0};

    TEST_ASSERT_TRUE(
        format_tcp_flags(TCP_RST, out, sizeof(out))
    );

    TEST_ASSERT_EQUAL_STRING("R", out);
}


/* Test formatting the PSH flag */
void test_format_tcp_flags_psh(void)
{
    char out[TCP_FLAGS_STR_LEN] = {0};

    TEST_ASSERT_TRUE(
        format_tcp_flags(TCP_PSH, out, sizeof(out))
    );

    TEST_ASSERT_EQUAL_STRING("P", out);
}


/* Test formatting the URG flag */
void test_format_tcp_flags_urg(void)
{
    char out[TCP_FLAGS_STR_LEN] = {0};

    TEST_ASSERT_TRUE(
        format_tcp_flags(TCP_URG, out, sizeof(out))
    );

    TEST_ASSERT_EQUAL_STRING("U", out);
}


/* Test formatting the ECE flag */
void test_format_tcp_flags_ece(void)
{
    char out[TCP_FLAGS_STR_LEN] = {0};

    TEST_ASSERT_TRUE(
        format_tcp_flags(TCP_ECE, out, sizeof(out))
    );

    TEST_ASSERT_EQUAL_STRING("E", out);
}


/* Test formatting the CWR flag */
void test_format_tcp_flags_cwr(void)
{
    char out[TCP_FLAGS_STR_LEN] = {0};

    TEST_ASSERT_TRUE(
        format_tcp_flags(TCP_CWR, out, sizeof(out))
    );

    TEST_ASSERT_EQUAL_STRING("W", out);
}


/* Test formatting the ACK flag */
void test_format_tcp_flags_ack(void)
{
    char out[TCP_FLAGS_STR_LEN] = {0};

    TEST_ASSERT_TRUE(
        format_tcp_flags(TCP_ACK, out, sizeof(out))
    );

    TEST_ASSERT_EQUAL_STRING(".", out);
}

/* Test formatting all eight TCP flags */
void test_format_tcp_flags_all(void)
{
    uint8_t flags = TCP_FIN | TCP_SYN | TCP_RST | TCP_PSH |
                    TCP_URG | TCP_ECE | TCP_CWR | TCP_ACK;

    char out[TCP_FLAGS_STR_LEN] = {0};

    TEST_ASSERT_TRUE(
        format_tcp_flags(flags, out, sizeof(out))
    );

    TEST_ASSERT_EQUAL_STRING("FSRPUEW.", out);

    TEST_ASSERT_EQUAL_UINT(8, strlen(out));

    TEST_ASSERT_EQUAL_CHAR('\0', out[8]);
}

/* Test the SYN-ACK combination */
void test_format_tcp_flags_syn_ack(void)
{
    uint8_t flags = TCP_SYN | TCP_ACK;
    char out[TCP_FLAGS_STR_LEN] = {0};

    TEST_ASSERT_TRUE(
        format_tcp_flags(flags, out, sizeof(out))
    );

    TEST_ASSERT_EQUAL_STRING("S.", out);
}

/* Test the FIN-ACK combination */
void test_format_tcp_flags_fin_ack(void)
{
    uint8_t flags = TCP_FIN | TCP_ACK;
    char out[TCP_FLAGS_STR_LEN] = {0};

    TEST_ASSERT_TRUE(
        format_tcp_flags(flags, out, sizeof(out))
    );

    TEST_ASSERT_EQUAL_STRING("F.", out);
}

/* Test the PSH-ACK combination */
void test_format_tcp_flags_psh_ack(void)
{
    uint8_t flags = TCP_PSH | TCP_ACK;
    char out[TCP_FLAGS_STR_LEN] = {0};

    TEST_ASSERT_TRUE(
        format_tcp_flags(flags, out, sizeof(out))
    );

    TEST_ASSERT_EQUAL_STRING("P.", out);
}

/* Test the RST-ACK combination */
void test_format_tcp_flags_rst_ack(void)
{
    uint8_t flags = TCP_RST | TCP_ACK;
    char out[TCP_FLAGS_STR_LEN] = {0};

    TEST_ASSERT_TRUE(
        format_tcp_flags(flags, out, sizeof(out))
    );

    TEST_ASSERT_EQUAL_STRING("R.", out);
}

/* Test the URG-ACK combination */
void test_format_tcp_flags_urg_ack(void)
{
    uint8_t flags = TCP_URG | TCP_ACK;
    char out[TCP_FLAGS_STR_LEN] = {0};

    TEST_ASSERT_TRUE(
        format_tcp_flags(flags, out, sizeof(out))
    );

    TEST_ASSERT_EQUAL_STRING("U.", out);
}

/* Test that ACK appears after URG, ECE, and CWR */
void test_format_tcp_flags_ack_last(void)
{
    uint8_t flags = TCP_ACK | TCP_URG | TCP_ECE | TCP_CWR;

    char out[TCP_FLAGS_STR_LEN] = {0};

    TEST_ASSERT_TRUE(
        format_tcp_flags(flags, out, sizeof(out))
    );

    TEST_ASSERT_EQUAL_STRING("UEW.", out);
}


/* Test the ordering of nonconsecutive flags */
void test_format_tcp_flags_mixed_order(void)
{
    uint8_t flags = TCP_CWR | TCP_FIN | TCP_PSH |
                    TCP_RST | TCP_ACK;

    char out[TCP_FLAGS_STR_LEN] = {0};

    TEST_ASSERT_TRUE(
        format_tcp_flags(flags, out, sizeof(out))
    );

    TEST_ASSERT_EQUAL_STRING("FRPW.", out);
}


/* Test all flags except ACK */
void test_format_tcp_flags_all_except_ack(void)
{
    uint8_t flags = TCP_FIN | TCP_SYN | TCP_RST | TCP_PSH |
                    TCP_URG | TCP_ECE | TCP_CWR;

    char out[TCP_FLAGS_STR_LEN] = {0};

    TEST_ASSERT_TRUE(
        format_tcp_flags(flags, out, sizeof(out))
    );

    TEST_ASSERT_EQUAL_STRING("FSRPUEW", out);
}

/* Test the minimum valid output buffer size */
void test_format_tcp_flags_exact_output_size(void)
{
    char out[TCP_FLAGS_STR_LEN];

    /* Initialize the buffer with nonzero characters */
    memset(out, 'X', sizeof(out));

    TEST_ASSERT_TRUE(
        format_tcp_flags(0xff, out, sizeof(out))
    );

    TEST_ASSERT_EQUAL_CHAR('\0', out[TCP_FLAGS_STR_LEN - 1]);

    TEST_ASSERT_EQUAL_STRING("FSRPUEW.", out);

    TEST_ASSERT_EQUAL_UINT(8, strlen(out));
}

/* Test an output buffer larger than the required size */
void test_format_tcp_flags_large_output(void)
{
    char out[32];

    memset(out, 'X', sizeof(out));

    TEST_ASSERT_TRUE(
        format_tcp_flags(0xff, out, sizeof(out))
    );

    TEST_ASSERT_EQUAL_CHAR('\0', out[8]);
    TEST_ASSERT_EQUAL_STRING("FSRPUEW.", out);

    /* Verify that bytes beyond the string remain unchanged */
    for (size_t i = TCP_FLAGS_STR_LEN; i < sizeof(out); i++) {
        TEST_ASSERT_EQUAL_CHAR('X', out[i]);
    }
}

/* Test null termination of a single-character flag string */
void test_format_tcp_flags_single_flag_termination(void)
{
    char out[TCP_FLAGS_STR_LEN];

    memset(out, 'X', sizeof(out));

    TEST_ASSERT_TRUE(
        format_tcp_flags(TCP_SYN, out, sizeof(out))
    );

    TEST_ASSERT_EQUAL_CHAR('S', out[0]);
    TEST_ASSERT_EQUAL_CHAR('\0', out[1]);
    TEST_ASSERT_EQUAL_STRING("S", out);

    /* Verify that remaining bytes are unchanged */
    for (size_t i = 2; i < sizeof(out); i++) {
        TEST_ASSERT_EQUAL_CHAR('X', out[i]);
    }
}

/* Test null termination of the "none" string */
void test_format_tcp_flags_none_termination(void)
{
    char out[TCP_FLAGS_STR_LEN];

    memset(out, 'X', sizeof(out));

    TEST_ASSERT_TRUE(
        format_tcp_flags(0x00, out, sizeof(out))
    );

    TEST_ASSERT_EQUAL_CHAR('\0', out[4]);
    TEST_ASSERT_EQUAL_STRING("none", out);

    /* Verify that remaining bytes are unchanged */
    for (size_t i = 5; i < sizeof(out); i++) {
        TEST_ASSERT_EQUAL_CHAR('X', out[i]);
    }
}

/* Test a small buffer that could hold a single flag */
void test_format_tcp_flags_single_flag_small_buffer(void)
{
    char out[2] = {0};

    /* "S" requires only two bytes including the terminator */
    TEST_ASSERT_FALSE(
        format_tcp_flags(TCP_SYN, out, sizeof(out))
    );
}


/* Test a small buffer that could hold "none" */
void test_format_tcp_flags_none_small_buffer(void)
{
    char out[5] = {0};

    /* "none" requires only five bytes including the terminator */
    TEST_ASSERT_FALSE(
        format_tcp_flags(0x00, out, sizeof(out))
    );
}

/* Test that an insufficient output buffer remains unchanged */
void test_format_tcp_flags_preserve_output_short_buffer(void)
{
    char out[TCP_FLAGS_STR_LEN - 1] = "initial";

    TEST_ASSERT_FALSE(
        format_tcp_flags(0xff, out, sizeof(out))
    );

    TEST_ASSERT_EQUAL_STRING("initial", out);
}


/* Test that a specified length of zero preserves the buffer */
void test_format_tcp_flags_preserve_output_zero_length(void)
{
    char out[TCP_FLAGS_STR_LEN] = "initial";

    TEST_ASSERT_FALSE(
        format_tcp_flags(TCP_SYN, out, 0)
    );

    TEST_ASSERT_EQUAL_STRING("initial", out);
}

/* Test reusing the output buffer for multiple flag combinations */
void test_format_tcp_flags_reuse_output(void)
{
    char out[TCP_FLAGS_STR_LEN] = {0};

    /* Format all eight flags */
    TEST_ASSERT_TRUE(
        format_tcp_flags(0xff, out, sizeof(out))
    );

    TEST_ASSERT_EQUAL_STRING("FSRPUEW.", out);

    /* Replace the string with SYN and ACK */
    TEST_ASSERT_TRUE(
        format_tcp_flags(TCP_SYN | TCP_ACK, out, sizeof(out))
    );

    TEST_ASSERT_EQUAL_STRING("S.", out);
    TEST_ASSERT_EQUAL_CHAR('\0', out[2]);

    /* Replace the string with no flags */
    TEST_ASSERT_TRUE(
        format_tcp_flags(0x00, out, sizeof(out))
    );

    TEST_ASSERT_EQUAL_STRING("none", out);
    TEST_ASSERT_EQUAL_CHAR('\0', out[4]);

    /* Replace the string with ACK only */
    TEST_ASSERT_TRUE(
        format_tcp_flags(TCP_ACK, out, sizeof(out))
    );

    TEST_ASSERT_EQUAL_STRING(".", out);
    TEST_ASSERT_EQUAL_CHAR('\0', out[1]);
}

static const uint8_t arp_request_frame[] = {
    /* Ethernet header: 14 bytes */
    0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
    0x00, 0x11, 0x22, 0x33, 0x44, 0x55,
    0x08, 0x06,

    /* ARP header: 28 bytes */
    0x00, 0x01,                          /* Hardware type */
    0x08, 0x00,                          /* Protocol type */
    0x06,                                /* Hardware length */
    0x04,                                /* Protocol length */
    0x00, 0x01,                          /* Request opcode */
    0x00, 0x11, 0x22, 0x33, 0x44, 0x55,  /* Sender MAC */
    0x44, 0x55, 0x02, 0x65,              /* Sender IP */
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00,  /* Target MAC */
    0x44, 0x55, 0x02, 0x01               /* Target IP */
};

static const uint8_t arp_reply_frame[] = {
    /* Ethernet header: 14 bytes */
    0x00, 0x11, 0x22, 0x33, 0x44, 0x55,
    0x00, 0x22, 0x5f, 0x4d, 0x5e, 0x6f,
    0x08, 0x06,

    /* ARP header: 28 bytes */
    0x00, 0x01,
    0x08, 0x00,
    0x06,
    0x04,
    0x00, 0x02,                          /* Reply opcode */
    0x00, 0x22, 0x5f, 0x4d, 0x5e, 0x6f,  /* Sender MAC */
    0x44, 0x55, 0x02, 0x01,              /* Sender IP */
    0x00, 0x11, 0x22, 0x33, 0x44, 0x55,  /* Target MAC */
    0x44, 0x55, 0x02, 0x65               /* Target IP */
};

static const uint8_t tcp_frame[] = {
    /* Ethernet header: 14 bytes */
    0x00, 0x22, 0x5f, 0x4d, 0x5e, 0x6f,
    0x00, 0x11, 0x22, 0x33, 0x44, 0x55,
    0x08, 0x00,

    /* IPv4 header: 20 bytes */
    0x45,
    0x00,
    0x00, 0x28,              /* Total length: 40 */
    0x12, 0x34,
    0x40, 0x00,              /* Don't Fragment */
    0x40,
    0x06,                    /* TCP */
    0xa5, 0x48,              /* Valid IPv4 checksum */
    0xc0, 0xa8, 0x01, 0x01,  /* Source IP */
    0xc0, 0xa8, 0x01, 0x02,  /* Destination IP */

    /* TCP header: 20 bytes */
    0xc0, 0x00,              /* Source port: 49152 */
    0x00, 0x50,              /* Destination port: 80 */
    0x12, 0x34, 0x56, 0x78,  /* Sequence: 305419896 */
    0x9a, 0xbc, 0xde, 0xf0,  /* ACK: 2596069104 */
    0x50,                    /* Data offset: 5 */
    0x12,                    /* SYN and ACK */
    0xfa, 0xf0,              /* Window: 64240 */
    0x8e, 0xe3,              /* Valid TCP checksum */
    0x00, 0x00
};

static const uint8_t udp_frame[] = {
    /* Ethernet header: 14 bytes */
    0x00, 0x22, 0x5f, 0x4d, 0x5e, 0x6f,
    0x00, 0x11, 0x22, 0x33, 0x44, 0x55,
    0x08, 0x00,

    /* IPv4 header: 20 bytes */
    0x45,
    0x00,
    0x00, 0x20,              /* Total length: 32 */
    0x12, 0x34,
    0x40, 0x00,
    0x40,
    0x11,                    /* UDP */
    0xa5, 0x45,              /* Valid IPv4 checksum */
    0xc0, 0xa8, 0x01, 0x01,
    0xc0, 0xa8, 0x01, 0x02,

    /* UDP header: 8 bytes */
    0xc0, 0x00,              /* Source port: 49152 */
    0x00, 0x35,              /* Destination port: 53 */
    0x00, 0x0c,              /* UDP length: 12 */
    0x77, 0xe6,              /* Valid UDP checksum */

    /* UDP payload: 4 bytes */
    0x11, 0x22, 0x33, 0x44
};

static const uint8_t tcp_payload_frame[] = {
    /* Ethernet header */
    0x00, 0x22, 0x5f, 0x4d, 0x5e, 0x6f,
    0x00, 0x11, 0x22, 0x33, 0x44, 0x55,
    0x08, 0x00,

    /* IPv4 header */
    0x45,
    0x00,
    0x00, 0x2b,              /* Total length: 43 */
    0x12, 0x34,
    0x40, 0x00,
    0x40,
    0x06,
    0xa5, 0x45,              /* Valid IPv4 checksum */
    0xc0, 0xa8, 0x01, 0x01,
    0xc0, 0xa8, 0x01, 0x02,

    /* TCP header */
    0xc0, 0x00,
    0x00, 0x50,
    0x12, 0x34, 0x56, 0x78,
    0x9a, 0xbc, 0xde, 0xf0,
    0x50,
    0x12,
    0xfa, 0xf0,
    0x4a, 0xbe,              /* Valid TCP checksum */
    0x00, 0x00,

    /* TCP payload: 3 bytes */
    0x11, 0x22, 0x33
};

/* Recalculate the IPv4 checksum after modifying a test frame */
static bool update_test_ipv4_checksum(uint8_t *frame,
                                      size_t frame_len)
{
    if (frame == NULL ||
        frame_len < ETHERNET_HEADER_LEN + IPV4_MIN_HEADER_LEN) {
        return false;
    }

    uint8_t *ip_data = frame + ETHERNET_HEADER_LEN;

    size_t header_len = (size_t)(ip_data[0] & 0x0f) * 4;

    if (header_len < IPV4_MIN_HEADER_LEN ||
        header_len > frame_len - ETHERNET_HEADER_LEN) {
        return false;
    }

    /* Clear the existing checksum */
    ip_data[10] = 0;
    ip_data[11] = 0;

    /* Calculate the replacement checksum */
    uint16_t checksum = internet_checksum(ip_data, header_len);

    /* Store the checksum in network byte order */
    ip_data[10] = (uint8_t)(checksum >> 8);
    ip_data[11] = (uint8_t)(checksum & 0xff);

    return true;
}

/* Test a NULL frame data pointer */
void test_decode_frame_null_data(void)
{
    decoded_frame_t decoded = {0};

    TEST_ASSERT_FALSE(
        decode_frame(NULL, 54, 54, &decoded)
    );
}


/* Test a NULL decoded frame pointer */
void test_decode_frame_null_decoded(void)
{
    TEST_ASSERT_FALSE(
        decode_frame(tcp_frame, sizeof(tcp_frame),
                     (uint32_t)sizeof(tcp_frame), NULL)
    );
}


/* Test captured length exceeding original length */
void test_decode_frame_invalid_lengths(void)
{
    decoded_frame_t decoded = {0};

    TEST_ASSERT_FALSE(
        decode_frame(tcp_frame, sizeof(tcp_frame),
                     (uint32_t)sizeof(tcp_frame) - 1, &decoded)
    );
}

/* Test an Ethernet header that is one byte too short */
void test_decode_frame_malformed_ethernet(void)
{
    uint8_t data[ETHERNET_HEADER_LEN - 1] = {0};

    decoded_frame_t decoded = {0};

    TEST_ASSERT_TRUE(
        decode_frame(data, sizeof(data),
                     (uint32_t)sizeof(data), &decoded)
    );

    TEST_ASSERT_EQUAL_STRING(
        "malformed Ethernet", decoded.description
    );

    TEST_ASSERT_FALSE(decoded.has_flow);
}


/* Test an Ethernet frame with zero captured bytes */
void test_decode_frame_empty_ethernet(void)
{
    uint8_t data[1] = {0};

    decoded_frame_t decoded = {0};

    TEST_ASSERT_TRUE(
        decode_frame(data, 0, 60, &decoded)
    );

    TEST_ASSERT_EQUAL_STRING(
        "malformed Ethernet", decoded.description
    );

    TEST_ASSERT_FALSE(decoded.has_flow);
}

/* Test an Ethernet frame containing an unsupported EtherType */
void test_decode_frame_other_ethertype(void)
{
    uint8_t data[] = {
        0x00, 0x22, 0x5f, 0x4d, 0x5e, 0x6f,
        0x00, 0x11, 0x22, 0x33, 0x44, 0x55,
        0x86, 0xdd              /* IPv6 */
    };

    decoded_frame_t decoded = {0};

    TEST_ASSERT_TRUE(
        decode_frame(data, sizeof(data),
                     (uint32_t)sizeof(data), &decoded)
    );

    TEST_ASSERT_EQUAL_STRING(
        "Ethernet type=0x86dd", decoded.description
    );

    TEST_ASSERT_FALSE(decoded.has_flow);
}


/* Test leading zeros in the EtherType description */
void test_decode_frame_ethertype_leading_zeros(void)
{
    uint8_t data[ETHERNET_HEADER_LEN] = {0};

    data[12] = 0x00;
    data[13] = 0x01;

    decoded_frame_t decoded = {0};

    TEST_ASSERT_TRUE(
        decode_frame(data, sizeof(data),
                     (uint32_t)sizeof(data), &decoded)
    );

    TEST_ASSERT_EQUAL_STRING(
        "Ethernet type=0x0001", decoded.description
    );

    TEST_ASSERT_FALSE(decoded.has_flow);
}

/* Test decoding a valid ARP request */
void test_decode_frame_arp_request(void)
{
    decoded_frame_t decoded = {0};

    TEST_ASSERT_TRUE(
        decode_frame(arp_request_frame,
                     sizeof(arp_request_frame),
                     (uint32_t)sizeof(arp_request_frame),
                     &decoded)
    );

    TEST_ASSERT_EQUAL_STRING(
        "ARP request who-has 68.85.2.1 tell 68.85.2.101",
        decoded.description
    );

    TEST_ASSERT_FALSE(decoded.has_flow);
}

/* Test decoding a valid ARP reply */
void test_decode_frame_arp_reply(void)
{
    decoded_frame_t decoded = {0};

    TEST_ASSERT_TRUE(
        decode_frame(arp_reply_frame,
                     sizeof(arp_reply_frame),
                     (uint32_t)sizeof(arp_reply_frame),
                     &decoded)
    );

    TEST_ASSERT_EQUAL_STRING(
        "ARP reply 68.85.2.1 is-at 00:22:5f:4d:5e:6f",
        decoded.description
    );

    TEST_ASSERT_FALSE(decoded.has_flow);
}

/* Test decoding an unsupported ARP opcode */
void test_decode_frame_arp_unknown_opcode(void)
{
    uint8_t data[sizeof(arp_request_frame)];

    memcpy(data, arp_request_frame, sizeof(data));

    /* Set the ARP opcode to 4660 */
    data[20] = 0x12;
    data[21] = 0x34;

    decoded_frame_t decoded = {0};

    TEST_ASSERT_TRUE(
        decode_frame(data, sizeof(data),
                     (uint32_t)sizeof(data), &decoded)
    );

    TEST_ASSERT_EQUAL_STRING(
        "ARP op=4660", decoded.description
    );

    TEST_ASSERT_FALSE(decoded.has_flow);
}

/* Test an incomplete ARP header */
void test_decode_frame_arp_short_header(void)
{
    decoded_frame_t decoded = {0};

    TEST_ASSERT_TRUE(
        decode_frame(arp_request_frame,
                     sizeof(arp_request_frame) - 1,
                     (uint32_t)sizeof(arp_request_frame),
                     &decoded)
    );

    TEST_ASSERT_EQUAL_STRING(
        "malformed ARP", decoded.description
    );

    TEST_ASSERT_FALSE(decoded.has_flow);
}


/* Test an invalid ARP hardware type */
void test_decode_frame_arp_invalid_hardware_type(void)
{
    uint8_t data[sizeof(arp_request_frame)];

    memcpy(data, arp_request_frame, sizeof(data));

    data[15] = 0x02;

    decoded_frame_t decoded = {0};

    TEST_ASSERT_TRUE(
        decode_frame(data, sizeof(data),
                     (uint32_t)sizeof(data), &decoded)
    );

    TEST_ASSERT_EQUAL_STRING(
        "malformed ARP", decoded.description
    );

    TEST_ASSERT_FALSE(decoded.has_flow);
}


/* Test an invalid ARP protocol type */
void test_decode_frame_arp_invalid_protocol_type(void)
{
    uint8_t data[sizeof(arp_request_frame)];

    memcpy(data, arp_request_frame, sizeof(data));

    data[16] = 0x86;
    data[17] = 0xdd;

    decoded_frame_t decoded = {0};

    TEST_ASSERT_TRUE(
        decode_frame(data, sizeof(data),
                     (uint32_t)sizeof(data), &decoded)
    );

    TEST_ASSERT_EQUAL_STRING(
        "malformed ARP", decoded.description
    );

    TEST_ASSERT_FALSE(decoded.has_flow);
}


/* Test an invalid ARP hardware address length */
void test_decode_frame_arp_invalid_hardware_len(void)
{
    uint8_t data[sizeof(arp_request_frame)];

    memcpy(data, arp_request_frame, sizeof(data));

    data[18] = 5;

    decoded_frame_t decoded = {0};

    TEST_ASSERT_TRUE(
        decode_frame(data, sizeof(data),
                     (uint32_t)sizeof(data), &decoded)
    );

    TEST_ASSERT_EQUAL_STRING(
        "malformed ARP", decoded.description
    );

    TEST_ASSERT_FALSE(decoded.has_flow);
}


/* Test an invalid ARP protocol address length */
void test_decode_frame_arp_invalid_protocol_len(void)
{
    uint8_t data[sizeof(arp_request_frame)];

    memcpy(data, arp_request_frame, sizeof(data));

    data[19] = 5;

    decoded_frame_t decoded = {0};

    TEST_ASSERT_TRUE(
        decode_frame(data, sizeof(data),
                     (uint32_t)sizeof(data), &decoded)
    );

    TEST_ASSERT_EQUAL_STRING(
        "malformed ARP", decoded.description
    );

    TEST_ASSERT_FALSE(decoded.has_flow);
}

/* Test decoding an ARP reply followed by Ethernet padding */
void test_decode_frame_arp_padding(void)
{
    uint8_t data[60];

    memset(data, 0xff, sizeof(data));
    memcpy(data, arp_reply_frame, sizeof(arp_reply_frame));

    decoded_frame_t decoded = {0};

    TEST_ASSERT_TRUE(
        decode_frame(data, sizeof(data),
                     (uint32_t)sizeof(data), &decoded)
    );

    TEST_ASSERT_EQUAL_STRING(
        "ARP reply 68.85.2.1 is-at 00:22:5f:4d:5e:6f",
        decoded.description
    );

    TEST_ASSERT_FALSE(decoded.has_flow);
}

/* Test an IPv4 header containing fewer than 20 bytes */
void test_decode_frame_ipv4_short_header(void)
{
    decoded_frame_t decoded = {0};

    TEST_ASSERT_TRUE(
        decode_frame(tcp_frame,
                     ETHERNET_HEADER_LEN + 19,
                     (uint32_t)sizeof(tcp_frame),
                     &decoded)
    );

    TEST_ASSERT_EQUAL_STRING(
        "malformed IPv4", decoded.description
    );

    TEST_ASSERT_FALSE(decoded.has_flow);
}

/* Test an invalid IPv4 version field */
void test_decode_frame_ipv4_invalid_version(void)
{
    uint8_t data[sizeof(tcp_frame)];

    memcpy(data, tcp_frame, sizeof(data));

    data[14] = 0x65;

    decoded_frame_t decoded = {0};

    TEST_ASSERT_TRUE(
        decode_frame(data, sizeof(data),
                     (uint32_t)sizeof(data), &decoded)
    );

    TEST_ASSERT_EQUAL_STRING(
        "malformed IPv4", decoded.description
    );

    TEST_ASSERT_FALSE(decoded.has_flow);
}

/* Test an IPv4 IHL smaller than five */
void test_decode_frame_ipv4_invalid_ihl(void)
{
    uint8_t data[sizeof(tcp_frame)];

    memcpy(data, tcp_frame, sizeof(data));

    data[14] = 0x44;

    decoded_frame_t decoded = {0};

    TEST_ASSERT_TRUE(
        decode_frame(data, sizeof(data),
                     (uint32_t)sizeof(data), &decoded)
    );

    TEST_ASSERT_EQUAL_STRING(
        "malformed IPv4", decoded.description
    );

    TEST_ASSERT_FALSE(decoded.has_flow);
}

/* Test an IPv4 header with incomplete option bytes */
void test_decode_frame_ipv4_incomplete_options(void)
{
    uint8_t data[sizeof(tcp_frame)];

    memcpy(data, tcp_frame, sizeof(data));

    /* Advertise a 24-byte IPv4 header */
    data[14] = 0x46;

    decoded_frame_t decoded = {0};

    /* Capture only 23 bytes of the IPv4 header */
    TEST_ASSERT_TRUE(
        decode_frame(data, ETHERNET_HEADER_LEN + 23,
                     (uint32_t)sizeof(data), &decoded)
    );

    TEST_ASSERT_EQUAL_STRING(
        "malformed IPv4", decoded.description
    );

    TEST_ASSERT_FALSE(decoded.has_flow);
}

/* Test an invalid IPv4 total length */
void test_decode_frame_ipv4_total_length_too_small(void)
{
    uint8_t data[sizeof(tcp_frame)];

    memcpy(data, tcp_frame, sizeof(data));

    /* Advertise a total length of 19 bytes */
    data[16] = 0x00;
    data[17] = 0x13;

    decoded_frame_t decoded = {0};

    TEST_ASSERT_TRUE(
        decode_frame(data, sizeof(data),
                     (uint32_t)sizeof(data), &decoded)
    );

    TEST_ASSERT_EQUAL_STRING(
        "malformed IPv4", decoded.description
    );

    TEST_ASSERT_FALSE(decoded.has_flow);
}

/* Test missing IPv4 bytes without snaplen truncation */
void test_decode_frame_ipv4_total_length_exceeds_capture(void)
{
    uint8_t data[sizeof(tcp_frame)];

    memcpy(data, tcp_frame, sizeof(data));

    /* Advertise 41 IPv4 bytes, but only 40 are available */
    data[16] = 0x00;
    data[17] = 0x29;

    decoded_frame_t decoded = {0};

    TEST_ASSERT_TRUE(
        decode_frame(data, sizeof(data),
                     (uint32_t)sizeof(data), &decoded)
    );

    TEST_ASSERT_EQUAL_STRING(
        "malformed IPv4", decoded.description
    );

    TEST_ASSERT_FALSE(decoded.has_flow);
}

/* Test an IPv4 header containing an invalid checksum */
void test_decode_frame_ipv4_bad_checksum(void)
{
    uint8_t data[sizeof(tcp_frame)];

    memcpy(data, tcp_frame, sizeof(data));

    /* Corrupt the IPv4 checksum */
    data[25] ^= 0x01;

    decoded_frame_t decoded = {0};

    TEST_ASSERT_TRUE(
        decode_frame(data, sizeof(data),
                     (uint32_t)sizeof(data), &decoded)
    );

    TEST_ASSERT_EQUAL_STRING(
        "IPv4 192.168.1.1 > 192.168.1.2 "
        "proto=6 bad-header-cksum",
        decoded.description
    );

    TEST_ASSERT_FALSE(decoded.has_flow);
}

/* Test an IPv4 datagram with the MF flag set */
void test_decode_frame_ipv4_more_fragments(void)
{
    uint8_t data[sizeof(tcp_frame)];

    memcpy(data, tcp_frame, sizeof(data));

    /* Set MF and clear DF */
    data[20] = 0x20;
    data[21] = 0x00;

    TEST_ASSERT_TRUE(
        update_test_ipv4_checksum(data, sizeof(data))
    );

    decoded_frame_t decoded = {0};

    TEST_ASSERT_TRUE(
        decode_frame(data, sizeof(data),
                     (uint32_t)sizeof(data), &decoded)
    );

    TEST_ASSERT_EQUAL_STRING(
        "IPv4 192.168.1.1 > 192.168.1.2 proto=6 fragment",
        decoded.description
    );

    TEST_ASSERT_FALSE(decoded.has_flow);
}

/* Test an IPv4 datagram with a nonzero fragment offset */
void test_decode_frame_ipv4_fragment_offset(void)
{
    uint8_t data[sizeof(udp_frame)];

    memcpy(data, udp_frame, sizeof(data));

    /* Clear MF and set a nonzero fragment offset */
    data[20] = 0x00;
    data[21] = 0x10;

    TEST_ASSERT_TRUE(
        update_test_ipv4_checksum(data, sizeof(data))
    );

    decoded_frame_t decoded = {0};

    TEST_ASSERT_TRUE(
        decode_frame(data, sizeof(data),
                     (uint32_t)sizeof(data), &decoded)
    );

    TEST_ASSERT_EQUAL_STRING(
        "IPv4 192.168.1.1 > 192.168.1.2 proto=17 fragment",
        decoded.description
    );

    TEST_ASSERT_FALSE(decoded.has_flow);
}

/* Test a fragmented IPv4 datagram with a bad header checksum */
void test_decode_frame_ipv4_bad_checksum_fragment(void)
{
    uint8_t data[sizeof(tcp_frame)];

    memcpy(data, tcp_frame, sizeof(data));

    /* Set the MF flag without updating the checksum */
    data[20] = 0x20;
    data[21] = 0x00;

    decoded_frame_t decoded = {0};

    TEST_ASSERT_TRUE(
        decode_frame(data, sizeof(data),
                     (uint32_t)sizeof(data), &decoded)
    );

    TEST_ASSERT_EQUAL_STRING(
        "IPv4 192.168.1.1 > 192.168.1.2 "
        "proto=6 bad-header-cksum",
        decoded.description
    );

    TEST_ASSERT_FALSE(decoded.has_flow);
}

/* Test a fragmented datagram with an invalid TCP header */
void test_decode_frame_fragment_before_transport(void)
{
    uint8_t data[sizeof(tcp_frame)];

    memcpy(data, tcp_frame, sizeof(data));

    /* Set MF */
    data[20] = 0x20;
    data[21] = 0x00;

    /* Set an invalid TCP data offset */
    data[46] = 0x40;

    TEST_ASSERT_TRUE(
        update_test_ipv4_checksum(data, sizeof(data))
    );

    decoded_frame_t decoded = {0};

    TEST_ASSERT_TRUE(
        decode_frame(data, sizeof(data),
                     (uint32_t)sizeof(data), &decoded)
    );

    TEST_ASSERT_EQUAL_STRING(
        "IPv4 192.168.1.1 > 192.168.1.2 proto=6 fragment",
        decoded.description
    );

    TEST_ASSERT_FALSE(decoded.has_flow);
}

/* Test a valid IPv4 datagram containing ICMP */
void test_decode_frame_ipv4_other_protocol(void)
{
    uint8_t data[sizeof(tcp_frame)];

    memcpy(data, tcp_frame, sizeof(data));

    /* Change the transport protocol to ICMP */
    data[23] = 1;

    TEST_ASSERT_TRUE(
        update_test_ipv4_checksum(data, sizeof(data))
    );

    decoded_frame_t decoded = {0};

    TEST_ASSERT_TRUE(
        decode_frame(data, sizeof(data),
                     (uint32_t)sizeof(data), &decoded)
    );

    TEST_ASSERT_EQUAL_STRING(
        "IPv4 192.168.1.1 > 192.168.1.2 proto=1",
        decoded.description
    );

    TEST_ASSERT_FALSE(decoded.has_flow);
}

/* Test decoding a TCP segment with a valid checksum */
void test_decode_frame_tcp_valid(void)
{
    decoded_frame_t decoded = {0};

    TEST_ASSERT_TRUE(
        decode_frame(tcp_frame, sizeof(tcp_frame),
                     (uint32_t)sizeof(tcp_frame), &decoded)
    );

    TEST_ASSERT_EQUAL_STRING(
        "TCP 192.168.1.1:49152 > 192.168.1.2:80 [S.] "
        "seq=305419896 ack=2596069104 "
        "win=64240 len=0 cksum=ok",
        decoded.description
    );

    /* Verify flow information */
    TEST_ASSERT_TRUE(decoded.has_flow);
    TEST_ASSERT_EQUAL_UINT8(PROTO_TCP, decoded.protocol);

    TEST_ASSERT_EQUAL_HEX32(0xc0a80101, decoded.src.ip);
    TEST_ASSERT_EQUAL_UINT16(49152, decoded.src.port);

    TEST_ASSERT_EQUAL_HEX32(0xc0a80102, decoded.dst.ip);
    TEST_ASSERT_EQUAL_UINT16(80, decoded.dst.port);
}

/* Test a TCP segment containing a bad checksum */
void test_decode_frame_tcp_bad_checksum(void)
{
    uint8_t data[sizeof(tcp_frame)];

    memcpy(data, tcp_frame, sizeof(data));

    /* Corrupt the TCP checksum */
    data[51] ^= 0x01;

    decoded_frame_t decoded = {0};

    TEST_ASSERT_TRUE(
        decode_frame(data, sizeof(data),
                     (uint32_t)sizeof(data), &decoded)
    );

    TEST_ASSERT_EQUAL_STRING(
        "TCP 192.168.1.1:49152 > 192.168.1.2:80 [S.] "
        "seq=305419896 ack=2596069104 "
        "win=64240 len=0 cksum=bad",
        decoded.description
    );

    /* Bad transport checksums still contribute to flows */
    TEST_ASSERT_TRUE(decoded.has_flow);
    TEST_ASSERT_EQUAL_UINT8(PROTO_TCP, decoded.protocol);

    TEST_ASSERT_EQUAL_HEX32(0xc0a80101, decoded.src.ip);
    TEST_ASSERT_EQUAL_UINT16(49152, decoded.src.port);

    TEST_ASSERT_EQUAL_HEX32(0xc0a80102, decoded.dst.ip);
    TEST_ASSERT_EQUAL_UINT16(80, decoded.dst.port);
}

/* Test decoding a TCP segment containing three payload bytes */
void test_decode_frame_tcp_odd_payload(void)
{
    decoded_frame_t decoded = {0};

    TEST_ASSERT_TRUE(
        decode_frame(tcp_payload_frame,
                     sizeof(tcp_payload_frame),
                     (uint32_t)sizeof(tcp_payload_frame),
                     &decoded)
    );

    TEST_ASSERT_EQUAL_STRING(
        "TCP 192.168.1.1:49152 > 192.168.1.2:80 [S.] "
        "seq=305419896 ack=2596069104 "
        "win=64240 len=3 cksum=ok",
        decoded.description
    );

    TEST_ASSERT_TRUE(decoded.has_flow);
    TEST_ASSERT_EQUAL_UINT8(PROTO_TCP, decoded.protocol);
}

/* Test a TCP segment with a partially captured payload */
void test_decode_frame_tcp_partial(void)
{
    decoded_frame_t decoded = {0};

    /* Capture the complete header and only one payload byte */
    TEST_ASSERT_TRUE( 
        decode_frame(tcp_payload_frame,
                     sizeof(tcp_payload_frame) - 2,
                     (uint32_t)sizeof(tcp_payload_frame),
                     &decoded)
    );

    TEST_ASSERT_EQUAL_STRING(
        "TCP 192.168.1.1:49152 > 192.168.1.2:80 [S.] "
        "seq=305419896 ack=2596069104 "
        "win=64240 len=3 cksum=partial",
        decoded.description
    );

    TEST_ASSERT_TRUE(decoded.has_flow);
    TEST_ASSERT_EQUAL_UINT8(PROTO_TCP, decoded.protocol);

    TEST_ASSERT_EQUAL_HEX32(0xc0a80101, decoded.src.ip);
    TEST_ASSERT_EQUAL_UINT16(49152, decoded.src.port);

    TEST_ASSERT_EQUAL_HEX32(0xc0a80102, decoded.dst.ip);
    TEST_ASSERT_EQUAL_UINT16(80, decoded.dst.port);
}

/* Test a TCP header containing fewer than 20 captured bytes */
void test_decode_frame_tcp_short_header(void)
{
    decoded_frame_t decoded = {0};

    TEST_ASSERT_TRUE(
        decode_frame(tcp_frame, sizeof(tcp_frame) - 1,
                     (uint32_t)sizeof(tcp_frame), &decoded)
    );

    TEST_ASSERT_EQUAL_STRING(
        "malformed TCP", decoded.description
    );

    TEST_ASSERT_FALSE(decoded.has_flow);
}

/* Test a TCP data offset smaller than five */
void test_decode_frame_tcp_invalid_data_offset(void)
{
    uint8_t data[sizeof(tcp_frame)];

    memcpy(data, tcp_frame, sizeof(data));

    data[46] = 0x40;

    decoded_frame_t decoded = {0};

    TEST_ASSERT_TRUE(
        decode_frame(data, sizeof(data),
                     (uint32_t)sizeof(data), &decoded)
    );

    TEST_ASSERT_EQUAL_STRING(
        "malformed TCP", decoded.description
    );

    TEST_ASSERT_FALSE(decoded.has_flow);
}

/* Test a TCP header containing incomplete options */
void test_decode_frame_tcp_incomplete_options(void)
{
    uint8_t data[sizeof(tcp_frame)];

    memcpy(data, tcp_frame, sizeof(data));

    /* Advertise a 24-byte TCP header */
    data[46] = 0x60;

    decoded_frame_t decoded = {0};

    TEST_ASSERT_TRUE(
        decode_frame(data, sizeof(data),
                     (uint32_t)sizeof(data), &decoded)
    );

    TEST_ASSERT_EQUAL_STRING(
        "malformed TCP", decoded.description
    );

    TEST_ASSERT_FALSE(decoded.has_flow);
}

/* Test a frame containing both IPv4 and TCP options */
void test_decode_frame_tcp_with_options(void)
{
    uint8_t data[] = {
        /* Ethernet header: 14 bytes */
        0x00, 0x22, 0x5f, 0x4d, 0x5e, 0x6f,
        0x00, 0x11, 0x22, 0x33, 0x44, 0x55,
        0x08, 0x00,

        /* IPv4 header: 24 bytes */
        0x46,
        0x00,
        0x00, 0x33,              /* Total length: 51 */
        0x12, 0x34,
        0x40, 0x00,
        0x40,
        0x06,
        0xa3, 0x3c,              /* Valid IPv4 checksum */
        0xc0, 0xa8, 0x01, 0x01,
        0xc0, 0xa8, 0x01, 0x02,

        /* IPv4 options: 4 bytes */
        0x01, 0x01, 0x00, 0x00,

        /* TCP header: 24 bytes */
        0xc0, 0x00,
        0x00, 0x50,
        0x12, 0x34, 0x56, 0x78,
        0x9a, 0xbc, 0xde, 0xf0,
        0x60,
        0x12,
        0xfa, 0xf0,
        0x39, 0xb9,              /* Valid TCP checksum */
        0x00, 0x00,

        /* TCP options: 4 bytes */
        0x01, 0x01, 0x00, 0x00,

        /* TCP payload: 3 bytes */
        0x11, 0x22, 0x33
    };

    decoded_frame_t decoded = {0};

    TEST_ASSERT_TRUE(
        decode_frame(data, sizeof(data),
                     (uint32_t)sizeof(data), &decoded)
    );

    TEST_ASSERT_EQUAL_STRING(
        "TCP 192.168.1.1:49152 > 192.168.1.2:80 [S.] "
        "seq=305419896 ack=2596069104 "
        "win=64240 len=3 cksum=ok",
        decoded.description
    );

    TEST_ASSERT_TRUE(decoded.has_flow);
    TEST_ASSERT_EQUAL_UINT8(PROTO_TCP, decoded.protocol);

    TEST_ASSERT_EQUAL_UINT16(49152, decoded.src.port);
    TEST_ASSERT_EQUAL_UINT16(80, decoded.dst.port);
}

/* Test that Ethernet padding is excluded from TCP decoding */
void test_decode_frame_tcp_padding(void)
{
    uint8_t data[60];

    memset(data, 0xff, sizeof(data));
    memcpy(data, tcp_frame, sizeof(tcp_frame));

    decoded_frame_t decoded = {0};

    TEST_ASSERT_TRUE(
        decode_frame(data, sizeof(data),
                     (uint32_t)sizeof(data), &decoded)
    );

    TEST_ASSERT_EQUAL_STRING(
        "TCP 192.168.1.1:49152 > 192.168.1.2:80 [S.] "
        "seq=305419896 ack=2596069104 "
        "win=64240 len=0 cksum=ok",
        decoded.description
    );

    TEST_ASSERT_TRUE(decoded.has_flow);
}

/* Test that padding cannot make a short TCP header valid */
void test_decode_frame_tcp_padding_short_header(void)
{
    uint8_t data[60];

    memset(data, 0xff, sizeof(data));
    memcpy(data, tcp_frame, sizeof(tcp_frame));

    /* IPv4 total length: 39 bytes */
    /* Only 19 bytes belong to the TCP header */
    data[16] = 0x00;
    data[17] = 0x27;

    TEST_ASSERT_TRUE(
        update_test_ipv4_checksum(data, sizeof(data))
    );

    decoded_frame_t decoded = {0};

    TEST_ASSERT_TRUE(
        decode_frame(data, sizeof(data),
                     (uint32_t)sizeof(data), &decoded)
    );

    TEST_ASSERT_EQUAL_STRING(
        "malformed TCP", decoded.description
    );

    TEST_ASSERT_FALSE(decoded.has_flow);
}

/* Test formatting a TCP segment with all flags set */
void test_decode_frame_tcp_all_flags(void)
{
    uint8_t data[sizeof(tcp_frame)];

    memcpy(data, tcp_frame, sizeof(data));

    data[47] = 0xff;

    /* TCP checksum adjusted for the modified flags */
    data[50] = 0x8d;
    data[51] = 0xf6;

    decoded_frame_t decoded = {0};

    TEST_ASSERT_TRUE(
        decode_frame(data, sizeof(data),
                     (uint32_t)sizeof(data), &decoded)
    );

    TEST_ASSERT_EQUAL_STRING(
        "TCP 192.168.1.1:49152 > 192.168.1.2:80 [FSRPUEW.] "
        "seq=305419896 ack=2596069104 "
        "win=64240 len=0 cksum=ok",
        decoded.description
    );

    TEST_ASSERT_TRUE(decoded.has_flow);
}


/* Test formatting a TCP segment with no flags set */
void test_decode_frame_tcp_no_flags(void)
{
    uint8_t data[sizeof(tcp_frame)];

    memcpy(data, tcp_frame, sizeof(data));

    data[47] = 0x00;

    /* TCP checksum adjusted for the modified flags */
    data[50] = 0x8e;
    data[51] = 0xf5;

    decoded_frame_t decoded = {0};

    TEST_ASSERT_TRUE(
        decode_frame(data, sizeof(data),
                     (uint32_t)sizeof(data), &decoded)
    );

    TEST_ASSERT_EQUAL_STRING(
        "TCP 192.168.1.1:49152 > 192.168.1.2:80 [none] "
        "seq=305419896 ack=2596069104 "
        "win=64240 len=0 cksum=ok",
        decoded.description
    );

    TEST_ASSERT_TRUE(decoded.has_flow);
}

/* Test decoding a UDP datagram containing a valid checksum */
void test_decode_frame_udp_valid(void)
{
    decoded_frame_t decoded = {0};

    TEST_ASSERT_TRUE(
        decode_frame(udp_frame, sizeof(udp_frame),
                     (uint32_t)sizeof(udp_frame), &decoded)
    );

    TEST_ASSERT_EQUAL_STRING(
        "UDP 192.168.1.1:49152 > 192.168.1.2:53 "
        "len=4 cksum=ok",
        decoded.description
    );

    /* Verify flow information */
    TEST_ASSERT_TRUE(decoded.has_flow);
    TEST_ASSERT_EQUAL_UINT8(PROTO_UDP, decoded.protocol);

    TEST_ASSERT_EQUAL_HEX32(0xc0a80101, decoded.src.ip);
    TEST_ASSERT_EQUAL_UINT16(49152, decoded.src.port);

    TEST_ASSERT_EQUAL_HEX32(0xc0a80102, decoded.dst.ip);
    TEST_ASSERT_EQUAL_UINT16(53, decoded.dst.port);
}

/* Test a UDP datagram containing an incorrect checksum */
void test_decode_frame_udp_bad_checksum(void)
{
    uint8_t data[sizeof(udp_frame)];

    memcpy(data, udp_frame, sizeof(data));

    data[41] ^= 0x01;

    decoded_frame_t decoded = {0};

    TEST_ASSERT_TRUE(
        decode_frame(data, sizeof(data),
                     (uint32_t)sizeof(data), &decoded)
    );

    TEST_ASSERT_EQUAL_STRING(
        "UDP 192.168.1.1:49152 > 192.168.1.2:53 "
        "len=4 cksum=bad",
        decoded.description
    );

    TEST_ASSERT_TRUE(decoded.has_flow);
    TEST_ASSERT_EQUAL_UINT8(PROTO_UDP, decoded.protocol);

    TEST_ASSERT_EQUAL_HEX32(0xc0a80101, decoded.src.ip);
    TEST_ASSERT_EQUAL_UINT16(49152, decoded.src.port);

    TEST_ASSERT_EQUAL_HEX32(0xc0a80102, decoded.dst.ip);
    TEST_ASSERT_EQUAL_UINT16(53, decoded.dst.port);
}

/* Test a UDP datagram with an omitted checksum */
void test_decode_frame_udp_no_checksum(void)
{
    uint8_t data[sizeof(udp_frame)];

    memcpy(data, udp_frame, sizeof(data));

    data[40] = 0x00;
    data[41] = 0x00;

    decoded_frame_t decoded = {0};

    TEST_ASSERT_TRUE(
        decode_frame(data, sizeof(data),
                     (uint32_t)sizeof(data), &decoded)
    );

    TEST_ASSERT_EQUAL_STRING(
        "UDP 192.168.1.1:49152 > 192.168.1.2:53 "
        "len=4 cksum=none",
        decoded.description
    );

    TEST_ASSERT_TRUE(decoded.has_flow);
    TEST_ASSERT_EQUAL_UINT8(PROTO_UDP, decoded.protocol);
}

/* Test a partially captured UDP datagram */
void test_decode_frame_udp_partial(void)
{
    decoded_frame_t decoded = {0};

    /* Capture the complete header and two payload bytes */
    TEST_ASSERT_TRUE(
        decode_frame(udp_frame, sizeof(udp_frame) - 2,
                     (uint32_t)sizeof(udp_frame), &decoded)
    );

    TEST_ASSERT_EQUAL_STRING(
        "UDP 192.168.1.1:49152 > 192.168.1.2:53 "
        "len=4 cksum=partial",
        decoded.description
    );

    TEST_ASSERT_TRUE(decoded.has_flow);
    TEST_ASSERT_EQUAL_UINT8(PROTO_UDP, decoded.protocol);
}

/* Test checksum omission taking precedence over truncation */
void test_decode_frame_udp_partial_none(void)
{
    uint8_t data[sizeof(udp_frame)];

    memcpy(data, udp_frame, sizeof(data));

    data[40] = 0x00;
    data[41] = 0x00;

    decoded_frame_t decoded = {0};

    TEST_ASSERT_TRUE(
        decode_frame(data, sizeof(data) - 2,
                     (uint32_t)sizeof(data), &decoded)
    );

    TEST_ASSERT_EQUAL_STRING(
        "UDP 192.168.1.1:49152 > 192.168.1.2:53 "
        "len=4 cksum=none",
        decoded.description
    );

    TEST_ASSERT_TRUE(decoded.has_flow);
}

/* Test a UDP header containing fewer than eight captured bytes */
void test_decode_frame_udp_short_header(void)
{
    decoded_frame_t decoded = {0};

    TEST_ASSERT_TRUE(
        decode_frame(udp_frame,
                     ETHERNET_HEADER_LEN + 20 + 7,
                     (uint32_t)sizeof(udp_frame),
                     &decoded)
    );

    TEST_ASSERT_EQUAL_STRING(
        "malformed UDP", decoded.description
    );

    TEST_ASSERT_FALSE(decoded.has_flow);
}

/* Test a UDP length smaller than the minimum header length */
void test_decode_frame_udp_length_too_small(void)
{
    uint8_t data[sizeof(udp_frame)];

    memcpy(data, udp_frame, sizeof(data));

    data[38] = 0x00;
    data[39] = 0x07;

    decoded_frame_t decoded = {0};

    TEST_ASSERT_TRUE(
        decode_frame(data, sizeof(data),
                     (uint32_t)sizeof(data), &decoded)
    );

    TEST_ASSERT_EQUAL_STRING(
        "malformed UDP", decoded.description
    );

    TEST_ASSERT_FALSE(decoded.has_flow);
}

/* Test a UDP length exceeding the IPv4 payload length */
void test_decode_frame_udp_length_exceeds_ip_payload(void)
{
    uint8_t data[sizeof(udp_frame)];

    memcpy(data, udp_frame, sizeof(data));

    /* Advertise UDP length 13, but IPv4 payload length is 12 */
    data[38] = 0x00;
    data[39] = 0x0d;

    decoded_frame_t decoded = {0};

    TEST_ASSERT_TRUE(
        decode_frame(data, sizeof(data),
                     (uint32_t)sizeof(data), &decoded)
    );

    TEST_ASSERT_EQUAL_STRING(
        "malformed UDP", decoded.description
    );

    TEST_ASSERT_FALSE(decoded.has_flow);
}

/* Test a UDP datagram containing an odd-length payload */
void test_decode_frame_udp_odd_payload(void)
{
    uint8_t data[sizeof(udp_frame)];

    memcpy(data, udp_frame, sizeof(data));

    /* IPv4 total length: 31 */
    data[16] = 0x00;
    data[17] = 0x1f;

    /* UDP length: 11 */
    data[38] = 0x00;
    data[39] = 0x0b;

    /* Valid checksum for payload 11 22 33 */
    data[40] = 0x78;
    data[41] = 0x2c;

    TEST_ASSERT_TRUE(
        update_test_ipv4_checksum(data, sizeof(data))
    );

    decoded_frame_t decoded = {0};

    TEST_ASSERT_TRUE(
        decode_frame(data, sizeof(data) - 1,
                     (uint32_t)sizeof(data) - 1, &decoded)
    );

    TEST_ASSERT_EQUAL_STRING(
        "UDP 192.168.1.1:49152 > 192.168.1.2:53 "
        "len=3 cksum=ok",
        decoded.description
    );

    TEST_ASSERT_TRUE(decoded.has_flow);
}

/* Test a UDP datagram containing only its eight-byte header */
void test_decode_frame_udp_empty_payload(void)
{
    uint8_t data[sizeof(udp_frame)];

    memcpy(data, udp_frame, sizeof(data));

    /* IPv4 total length: 28 */
    data[16] = 0x00;
    data[17] = 0x1c;

    /* UDP length: 8 */
    data[38] = 0x00;
    data[39] = 0x08;

    /* Valid checksum for an empty UDP payload */
    data[40] = 0xbc;
    data[41] = 0x54;

    TEST_ASSERT_TRUE(
        update_test_ipv4_checksum(data, sizeof(data))
    );

    decoded_frame_t decoded = {0};

    TEST_ASSERT_TRUE(
        decode_frame(data, sizeof(data) - 4,
                     (uint32_t)sizeof(data) - 4, &decoded)
    );

    TEST_ASSERT_EQUAL_STRING(
        "UDP 192.168.1.1:49152 > 192.168.1.2:53 "
        "len=0 cksum=ok",
        decoded.description
    );

    TEST_ASSERT_TRUE(decoded.has_flow);
}

/* Test that Ethernet padding is excluded from UDP decoding */
void test_decode_frame_udp_padding(void)
{
    uint8_t data[60];

    memset(data, 0xff, sizeof(data));
    memcpy(data, udp_frame, sizeof(udp_frame));

    decoded_frame_t decoded = {0};

    TEST_ASSERT_TRUE(
        decode_frame(data, sizeof(data),
                     (uint32_t)sizeof(data), &decoded)
    );

    TEST_ASSERT_EQUAL_STRING(
        "UDP 192.168.1.1:49152 > 192.168.1.2:53 "
        "len=4 cksum=ok",
        decoded.description
    );

    TEST_ASSERT_TRUE(decoded.has_flow);
}

/* Test a UDP datagram shorter than the IPv4 payload */
void test_decode_frame_udp_length_less_than_ip_payload(void)
{
    uint8_t data[sizeof(udp_frame) + 4];

    memset(data, 0xff, sizeof(data));
    memcpy(data, udp_frame, sizeof(udp_frame));

    /* Increase IPv4 total length from 32 to 36 */
    data[16] = 0x00;
    data[17] = 0x24;

    /* UDP length remains 12 */

    TEST_ASSERT_TRUE(
        update_test_ipv4_checksum(data, sizeof(data))
    );

    decoded_frame_t decoded = {0};

    TEST_ASSERT_TRUE(
        decode_frame(data, sizeof(data),
                     (uint32_t)sizeof(data), &decoded)
    );

    TEST_ASSERT_EQUAL_STRING(
        "UDP 192.168.1.1:49152 > 192.168.1.2:53 "
        "len=4 cksum=ok",
        decoded.description
    );

    TEST_ASSERT_TRUE(decoded.has_flow);
}

/* Test that padding cannot make a short UDP header valid */
void test_decode_frame_udp_padding_short_header(void)
{
    uint8_t data[60];

    memset(data, 0xff, sizeof(data));
    memcpy(data, udp_frame, sizeof(udp_frame));

    /* IPv4 total length: 27 */
    /* Only seven bytes belong to the UDP header */
    data[16] = 0x00;
    data[17] = 0x1b;

    TEST_ASSERT_TRUE(
        update_test_ipv4_checksum(data, sizeof(data))
    );

    decoded_frame_t decoded = {0};

    TEST_ASSERT_TRUE(
        decode_frame(data, sizeof(data),
                     (uint32_t)sizeof(data), &decoded)
    );

    TEST_ASSERT_EQUAL_STRING(
        "malformed UDP", decoded.description
    );

    TEST_ASSERT_FALSE(decoded.has_flow);
}

/* Test that invalid arguments do not modify the output structure */
void test_decode_frame_preserve_output(void)
{
    decoded_frame_t decoded = {
        .description = "unchanged",
        .has_flow = true,
        .protocol = PROTO_TCP,
        .src = {
            .ip = 0xc0a80101,
            .port = 12345
        },
        .dst = {
            .ip = 0xc0a80102,
            .port = 80
        }
    };

    decoded_frame_t previous = decoded;

    TEST_ASSERT_FALSE(
        decode_frame(NULL, 54, 54, &decoded)
    );

    TEST_ASSERT_EQUAL_STRING(
        previous.description, decoded.description
    );

    TEST_ASSERT_EQUAL_INT(
        previous.has_flow, decoded.has_flow
    );

    TEST_ASSERT_EQUAL_UINT8(
        previous.protocol, decoded.protocol
    );

    TEST_ASSERT_EQUAL_HEX32(
        previous.src.ip, decoded.src.ip
    );

    TEST_ASSERT_EQUAL_UINT16(
        previous.src.port, decoded.src.port
    );

    TEST_ASSERT_EQUAL_HEX32(
        previous.dst.ip, decoded.dst.ip
    );

    TEST_ASSERT_EQUAL_UINT16(
        previous.dst.port, decoded.dst.port
    );
}

/* Test reusing the decoded structure for different frame types */
void test_decode_frame_reset_flow(void)
{
    decoded_frame_t decoded = {0};

    /* Decode a TCP frame */
    TEST_ASSERT_TRUE(
        decode_frame(tcp_frame, sizeof(tcp_frame),
                     (uint32_t)sizeof(tcp_frame), &decoded)
    );

    TEST_ASSERT_TRUE(decoded.has_flow);
    TEST_ASSERT_EQUAL_UINT8(PROTO_TCP, decoded.protocol);

    /* Decode an ARP frame using the same output structure */
    TEST_ASSERT_TRUE(
        decode_frame(arp_request_frame,
                     sizeof(arp_request_frame),
                     (uint32_t)sizeof(arp_request_frame),
                     &decoded)
    );

    TEST_ASSERT_EQUAL_STRING(
        "ARP request who-has 68.85.2.1 tell 68.85.2.101",
        decoded.description
    );

    /* Previous flow information must be cleared */
    TEST_ASSERT_FALSE(decoded.has_flow);
    TEST_ASSERT_EQUAL_UINT8(0, decoded.protocol);

    TEST_ASSERT_EQUAL_UINT32(0, decoded.src.ip);
    TEST_ASSERT_EQUAL_UINT16(0, decoded.src.port);

    TEST_ASSERT_EQUAL_UINT32(0, decoded.dst.ip);
    TEST_ASSERT_EQUAL_UINT16(0, decoded.dst.port);

    /* Decode a UDP frame using the same output structure */
    TEST_ASSERT_TRUE(
        decode_frame(udp_frame, sizeof(udp_frame),
                     (uint32_t)sizeof(udp_frame), &decoded)
    );

    TEST_ASSERT_TRUE(decoded.has_flow);
    TEST_ASSERT_EQUAL_UINT8(PROTO_UDP, decoded.protocol);

    TEST_ASSERT_EQUAL_UINT16(49152, decoded.src.port);
    TEST_ASSERT_EQUAL_UINT16(53, decoded.dst.port);
}

/* Test that malformed frames do not retain old flow information */
void test_decode_frame_malformed_reset_flow(void)
{
    decoded_frame_t decoded = {0};

    /* First decode a valid TCP frame */
    TEST_ASSERT_TRUE(
        decode_frame(tcp_frame, sizeof(tcp_frame),
                     (uint32_t)sizeof(tcp_frame), &decoded)
    );

    TEST_ASSERT_TRUE(decoded.has_flow);

    /* Decode an incomplete TCP header */
    TEST_ASSERT_TRUE(
        decode_frame(tcp_frame, sizeof(tcp_frame) - 1,
                     (uint32_t)sizeof(tcp_frame), &decoded)
    );

    TEST_ASSERT_EQUAL_STRING(
        "malformed TCP", decoded.description
    );

    TEST_ASSERT_FALSE(decoded.has_flow);
    TEST_ASSERT_EQUAL_UINT8(0, decoded.protocol);

    TEST_ASSERT_EQUAL_UINT32(0, decoded.src.ip);
    TEST_ASSERT_EQUAL_UINT16(0, decoded.src.port);

    TEST_ASSERT_EQUAL_UINT32(0, decoded.dst.ip);
    TEST_ASSERT_EQUAL_UINT16(0, decoded.dst.port);
}

/* Test that decoding does not modify the original frame */
void test_decode_frame_preserve_input(void)
{
    uint8_t data[sizeof(tcp_payload_frame)];

    memcpy(data, tcp_payload_frame, sizeof(data));

    decoded_frame_t decoded = {0};

    TEST_ASSERT_TRUE(
        decode_frame(data, sizeof(data),
                     (uint32_t)sizeof(data), &decoded)
    );

    TEST_ASSERT_EQUAL_HEX8_ARRAY(
        tcp_payload_frame, data, sizeof(data)
    );
}

/* Test endpoints with identical IP addresses and ports */
void test_endpoint_equal_identical(void)
{
    endpoint_t a = {
        .ip = 0xc0a80101,
        .port = 49152
    };

    endpoint_t b = {
        .ip = 0xc0a80101,
        .port = 49152
    };

    TEST_ASSERT_TRUE(endpoint_equal(a, b));
}

/* Test endpoints with different IP addresses but identical ports */
void test_endpoint_equal_different_ip(void)
{
    endpoint_t a = {
        .ip = 0xc0a80101,
        .port = 49152
    };

    endpoint_t b = {
        .ip = 0xc0a80102,
        .port = 49152
    };

    TEST_ASSERT_FALSE(endpoint_equal(a, b));
}

/* Test endpoints with identical IP addresses but different ports */
void test_endpoint_equal_different_port(void)
{
    endpoint_t a = {
        .ip = 0xc0a80101,
        .port = 49152
    };

    endpoint_t b = {
        .ip = 0xc0a80101,
        .port = 80
    };

    TEST_ASSERT_FALSE(endpoint_equal(a, b));
}

/* Test endpoints with different IP addresses and ports */
void test_endpoint_equal_both_different(void)
{
    endpoint_t a = {
        .ip = 0xc0a80101,
        .port = 49152
    };

    endpoint_t b = {
        .ip = 0xc0a80102,
        .port = 80
    };

    TEST_ASSERT_FALSE(endpoint_equal(a, b));
}

/* Test identical endpoints with minimum IP and port values */
void test_endpoint_equal_min_values(void)
{
    endpoint_t a = {
        .ip = 0,
        .port = 0
    };

    endpoint_t b = {
        .ip = 0,
        .port = 0
    };

    TEST_ASSERT_TRUE(endpoint_equal(a, b));
}

/* Test identical endpoints with maximum IP and port values */
void test_endpoint_equal_max_values(void)
{
    endpoint_t a = {
        .ip = UINT32_MAX,
        .port = UINT16_MAX
    };

    endpoint_t b = {
        .ip = UINT32_MAX,
        .port = UINT16_MAX
    };

    TEST_ASSERT_TRUE(endpoint_equal(a, b));
}

/* Test minimum and maximum IP addresses with identical ports */
void test_endpoint_equal_ip_boundaries(void)
{
    endpoint_t a = {
        .ip = 0,
        .port = 80
    };

    endpoint_t b = {
        .ip = UINT32_MAX,
        .port = 80
    };

    TEST_ASSERT_FALSE(endpoint_equal(a, b));
}

/* Test minimum and maximum ports with identical IP addresses */
void test_endpoint_equal_port_boundaries(void)
{
    endpoint_t a = {
        .ip = 0xc0a80101,
        .port = 0
    };

    endpoint_t b = {
        .ip = 0xc0a80101,
        .port = UINT16_MAX
    };

    TEST_ASSERT_FALSE(endpoint_equal(a, b));
}

/* Test endpoints differing in the first IP octet */
void test_endpoint_equal_different_first_octet(void)
{
    endpoint_t a = { .ip = 0x01020304, .port = 80 };
    endpoint_t b = { .ip = 0x05020304, .port = 80 };

    TEST_ASSERT_FALSE(endpoint_equal(a, b));
}


/* Test endpoints differing in the second IP octet */
void test_endpoint_equal_different_second_octet(void)
{
    endpoint_t a = { .ip = 0x01020304, .port = 80 };
    endpoint_t b = { .ip = 0x01050304, .port = 80 };

    TEST_ASSERT_FALSE(endpoint_equal(a, b));
}


/* Test endpoints differing in the third IP octet */
void test_endpoint_equal_different_third_octet(void)
{
    endpoint_t a = { .ip = 0x01020304, .port = 80 };
    endpoint_t b = { .ip = 0x01020504, .port = 80 };

    TEST_ASSERT_FALSE(endpoint_equal(a, b));
}


/* Test endpoints differing in the fourth IP octet */
void test_endpoint_equal_different_fourth_octet(void)
{
    endpoint_t a = { .ip = 0x01020304, .port = 80 };
    endpoint_t b = { .ip = 0x01020305, .port = 80 };

    TEST_ASSERT_FALSE(endpoint_equal(a, b));
}

/* Test that both bytes of the port number are compared */
void test_endpoint_equal_port_upper_byte(void)
{
    endpoint_t a = {
        .ip = 0xc0a80101,
        .port = 0x0050
    };

    endpoint_t b = {
        .ip = 0xc0a80101,
        .port = 0x0150
    };

    TEST_ASSERT_FALSE(endpoint_equal(a, b));
}

/* Test symmetry when endpoints are equal */
void test_endpoint_equal_symmetric_true(void)
{
    endpoint_t a = { .ip = 0xc0a80101, .port = 80 };
    endpoint_t b = { .ip = 0xc0a80101, .port = 80 };

    TEST_ASSERT_TRUE(endpoint_equal(a, b));
    TEST_ASSERT_TRUE(endpoint_equal(b, a));
}


/* Test symmetry when endpoints are unequal */
void test_endpoint_equal_symmetric_false(void)
{
    endpoint_t a = { .ip = 0xc0a80101, .port = 80 };
    endpoint_t b = { .ip = 0xc0a80102, .port = 443 };

    TEST_ASSERT_FALSE(endpoint_equal(a, b));
    TEST_ASSERT_FALSE(endpoint_equal(b, a));
}

/* Test that an endpoint is equal to itself */
void test_endpoint_equal_self(void)
{
    endpoint_t a = {
        .ip = 0xc0a80101,
        .port = 49152
    };

    TEST_ASSERT_TRUE(endpoint_equal(a, a));
}

static const endpoint_t flow_endpoint_a = {
    .ip = 0xc0a80101,
    .port = 49152
};

static const endpoint_t flow_endpoint_b = {
    .ip = 0xc0a80102,
    .port = 80
};

static const endpoint_t flow_endpoint_c = {
    .ip = 0xc0a80103,
    .port = 443
};

static const flow_t test_tcp_flow = {
    .protocol = PROTO_TCP,
    .a = {
        .ip = 0xc0a80101,
        .port = 49152
    },
    .b = {
        .ip = 0xc0a80102,
        .port = 80
    },
    .packets = 5,
    .bytes = 300
};

/* Test a NULL flow pointer */
void test_flow_matches_null_flow(void)
{
    TEST_ASSERT_FALSE(
        flow_matches(NULL,
                     PROTO_TCP,
                     flow_endpoint_a,
                     flow_endpoint_b)
    );
}

/* Test matching endpoints with a different transport protocol */
void test_flow_matches_protocol_mismatch(void)
{
    TEST_ASSERT_FALSE(
        flow_matches(&test_tcp_flow,
                     PROTO_UDP,
                     flow_endpoint_a,
                     flow_endpoint_b)
    );
}


/* Test a protocol mismatch in the reverse direction */
void test_flow_matches_reverse_protocol_mismatch(void)
{
    TEST_ASSERT_FALSE(
        flow_matches(&test_tcp_flow,
                     PROTO_UDP,
                     flow_endpoint_b,
                     flow_endpoint_a)
    );
}


/* Test a protocol mismatch against an existing UDP flow */
void test_flow_matches_udp_protocol_mismatch(void)
{
    flow_t flow = test_tcp_flow;

    flow.protocol = PROTO_UDP;

    TEST_ASSERT_FALSE(
        flow_matches(&flow,
                     PROTO_TCP,
                     flow_endpoint_a,
                     flow_endpoint_b)
    );
}

/* Test a packet matching the forward direction */
void test_flow_matches_forward(void)
{
    TEST_ASSERT_TRUE(
        flow_matches(&test_tcp_flow,
                     PROTO_TCP,
                     flow_endpoint_a,
                     flow_endpoint_b)
    );
}

/* Test a packet matching the reverse direction */
void test_flow_matches_reverse(void)
{
    TEST_ASSERT_TRUE(
        flow_matches(&test_tcp_flow,
                     PROTO_TCP,
                     flow_endpoint_b,
                     flow_endpoint_a)
    );
}

/* Test a matching forward source but different destination */
void test_flow_matches_forward_partial(void)
{
    TEST_ASSERT_FALSE(
        flow_matches(&test_tcp_flow,
                     PROTO_TCP,
                     flow_endpoint_a,
                     flow_endpoint_c)
    );
}


/* Test a different forward source but matching destination */
void test_flow_matches_forward_different_source(void)
{
    TEST_ASSERT_FALSE(
        flow_matches(&test_tcp_flow,
                     PROTO_TCP,
                     flow_endpoint_c,
                     flow_endpoint_b)
    );
}

/* Test a matching reverse destination but different source */
void test_flow_matches_reverse_partial(void)
{
    TEST_ASSERT_FALSE(
        flow_matches(&test_tcp_flow,
                     PROTO_TCP,
                     flow_endpoint_c,
                     flow_endpoint_a)
    );
}


/* Test a matching reverse source but different destination */
void test_flow_matches_reverse_different_destination(void)
{
    TEST_ASSERT_FALSE(
        flow_matches(&test_tcp_flow,
                     PROTO_TCP,
                     flow_endpoint_b,
                     flow_endpoint_c)
    );
}

/* Test a packet where neither endpoint matches the flow */
void test_flow_matches_neither_endpoint(void)
{
    endpoint_t endpoint_d = {
        .ip = 0xc0a80104,
        .port = 8080
    };

    TEST_ASSERT_FALSE(
        flow_matches(&test_tcp_flow,
                     PROTO_TCP,
                     flow_endpoint_c,
                     endpoint_d)
    );
}

/* Test a different source port */
void test_flow_matches_different_source_port(void)
{
    endpoint_t src = flow_endpoint_a;

    src.port = 49153;

    TEST_ASSERT_FALSE(
        flow_matches(&test_tcp_flow,
                     PROTO_TCP,
                     src,
                     flow_endpoint_b)
    );
}


/* Test a different destination port */
void test_flow_matches_different_destination_port(void)
{
    endpoint_t dst = flow_endpoint_b;

    dst.port = 443;

    TEST_ASSERT_FALSE(
        flow_matches(&test_tcp_flow,
                     PROTO_TCP,
                     flow_endpoint_a,
                     dst)
    );
}


/* Test both ports being different */
void test_flow_matches_both_ports_different(void)
{
    endpoint_t src = flow_endpoint_a;
    endpoint_t dst = flow_endpoint_b;

    src.port = 49153;
    dst.port = 443;

    TEST_ASSERT_FALSE(
        flow_matches(&test_tcp_flow,
                     PROTO_TCP,
                     src,
                     dst)
    );
}

/* Test a different source IP address */
void test_flow_matches_different_source_ip(void)
{
    endpoint_t src = flow_endpoint_a;

    src.ip = 0xc0a80103;

    TEST_ASSERT_FALSE(
        flow_matches(&test_tcp_flow,
                     PROTO_TCP,
                     src,
                     flow_endpoint_b)
    );
}


/* Test a different destination IP address */
void test_flow_matches_different_destination_ip(void)
{
    endpoint_t dst = flow_endpoint_b;

    dst.ip = 0xc0a80103;

    TEST_ASSERT_FALSE(
        flow_matches(&test_tcp_flow,
                     PROTO_TCP,
                     flow_endpoint_a,
                     dst)
    );
}


/* Test both IP addresses being different */
void test_flow_matches_both_ips_different(void)
{
    endpoint_t src = flow_endpoint_a;
    endpoint_t dst = flow_endpoint_b;

    src.ip = 0xc0a80103;
    dst.ip = 0xc0a80104;

    TEST_ASSERT_FALSE(
        flow_matches(&test_tcp_flow,
                     PROTO_TCP,
                     src,
                     dst)
    );
}

/* Test a UDP packet matching the forward direction */
void test_flow_matches_udp_forward(void)
{
    flow_t flow = test_tcp_flow;

    flow.protocol = PROTO_UDP;

    TEST_ASSERT_TRUE(
        flow_matches(&flow,
                     PROTO_UDP,
                     flow_endpoint_a,
                     flow_endpoint_b)
    );
}


/* Test a UDP packet matching the reverse direction */
void test_flow_matches_udp_reverse(void)
{
    flow_t flow = test_tcp_flow;

    flow.protocol = PROTO_UDP;

    TEST_ASSERT_TRUE(
        flow_matches(&flow,
                     PROTO_UDP,
                     flow_endpoint_b,
                     flow_endpoint_a)
    );
}


/* Test a UDP packet with a different destination */
void test_flow_matches_udp_no_match(void)
{
    flow_t flow = test_tcp_flow;

    flow.protocol = PROTO_UDP;

    TEST_ASSERT_FALSE(
        flow_matches(&flow,
                     PROTO_UDP,
                     flow_endpoint_a,
                     flow_endpoint_c)
    );
}

/* Test both packet endpoints matching only endpoint A */
void test_flow_matches_both_endpoint_a(void)
{
    TEST_ASSERT_FALSE(
        flow_matches(&test_tcp_flow,
                     PROTO_TCP,
                     flow_endpoint_a,
                     flow_endpoint_a)
    );
}


/* Test both packet endpoints matching only endpoint B */
void test_flow_matches_both_endpoint_b(void)
{
    TEST_ASSERT_FALSE(
        flow_matches(&test_tcp_flow,
                     PROTO_TCP,
                     flow_endpoint_b,
                     flow_endpoint_b)
    );
}

/* Test a flow whose source and destination are identical */
void test_flow_matches_identical_endpoints(void)
{
    flow_t flow = test_tcp_flow;

    flow.b = flow.a;

    TEST_ASSERT_TRUE(
        flow_matches(&flow,
                     PROTO_TCP,
                     flow_endpoint_a,
                     flow_endpoint_a)
    );
}


/* Test a partial match against a flow with identical endpoints */
void test_flow_matches_identical_endpoints_partial(void)
{
    flow_t flow = test_tcp_flow;

    flow.b = flow.a;

    TEST_ASSERT_FALSE(
        flow_matches(&flow,
                     PROTO_TCP,
                     flow_endpoint_a,
                     flow_endpoint_b)
    );
}

/* Test a forward flow between ports on the same host */
void test_flow_matches_same_ip_forward(void)
{
    flow_t flow = test_tcp_flow;

    flow.b.ip = flow.a.ip;

    TEST_ASSERT_TRUE(
        flow_matches(&flow,
                     PROTO_TCP,
                     flow.a,
                     flow.b)
    );
}


/* Test a reverse flow between ports on the same host */
void test_flow_matches_same_ip_reverse(void)
{
    flow_t flow = test_tcp_flow;

    flow.b.ip = flow.a.ip;

    TEST_ASSERT_TRUE(
        flow_matches(&flow,
                     PROTO_TCP,
                     flow.b,
                     flow.a)
    );
}

/* Test a forward flow where both endpoints use the same port */
void test_flow_matches_same_port_forward(void)
{
    flow_t flow = test_tcp_flow;

    flow.b.port = flow.a.port;

    TEST_ASSERT_TRUE(
        flow_matches(&flow,
                     PROTO_TCP,
                     flow.a,
                     flow.b)
    );
}


/* Test a reverse flow where both endpoints use the same port */
void test_flow_matches_same_port_reverse(void)
{
    flow_t flow = test_tcp_flow;

    flow.b.port = flow.a.port;

    TEST_ASSERT_TRUE(
        flow_matches(&flow,
                     PROTO_TCP,
                     flow.b,
                     flow.a)
    );
}

/* Test a forward match using minimum and maximum endpoint values */
void test_flow_matches_boundary_values_forward(void)
{
    flow_t flow = {
        .protocol = PROTO_TCP,
        .a = {
            .ip = 0,
            .port = 0
        },
        .b = {
            .ip = UINT32_MAX,
            .port = UINT16_MAX
        },
        .packets = 1,
        .bytes = 60
    };

    TEST_ASSERT_TRUE(
        flow_matches(&flow,
                     PROTO_TCP,
                     flow.a,
                     flow.b)
    );
}


/* Test a reverse match using minimum and maximum endpoint values */
void test_flow_matches_boundary_values_reverse(void)
{
    flow_t flow = {
        .protocol = PROTO_TCP,
        .a = {
            .ip = 0,
            .port = 0
        },
        .b = {
            .ip = UINT32_MAX,
            .port = UINT16_MAX
        },
        .packets = 1,
        .bytes = 60
    };

    TEST_ASSERT_TRUE(
        flow_matches(&flow,
                     PROTO_TCP,
                     flow.b,
                     flow.a)
    );
}

/* Test matching a flow with zero counters */
void test_flow_matches_zero_counters(void)
{
    flow_t flow = test_tcp_flow;

    flow.packets = 0;
    flow.bytes = 0;

    TEST_ASSERT_TRUE(
        flow_matches(&flow,
                     PROTO_TCP,
                     flow_endpoint_a,
                     flow_endpoint_b)
    );
}


/* Test matching a flow with maximum counter values */
void test_flow_matches_max_counters(void)
{
    flow_t flow = test_tcp_flow;

    flow.packets = UINT64_MAX;
    flow.bytes = UINT64_MAX;

    TEST_ASSERT_TRUE(
        flow_matches(&flow,
                     PROTO_TCP,
                     flow_endpoint_b,
                     flow_endpoint_a)
    );
}

/* Test that a reverse match does not modify the existing flow */
void test_flow_matches_preserve_flow(void)
{
    flow_t flow = test_tcp_flow;

    TEST_ASSERT_TRUE(
        flow_matches(&flow,
                     PROTO_TCP,
                     flow_endpoint_b,
                     flow_endpoint_a)
    );

    /* Verify that the protocol remains unchanged */
    TEST_ASSERT_EQUAL_UINT8(
        test_tcp_flow.protocol, flow.protocol
    );

    /* Verify that endpoint A remains unchanged */
    TEST_ASSERT_EQUAL_HEX32(
        test_tcp_flow.a.ip, flow.a.ip
    );

    TEST_ASSERT_EQUAL_UINT16(
        test_tcp_flow.a.port, flow.a.port
    );

    /* Verify that endpoint B remains unchanged */
    TEST_ASSERT_EQUAL_HEX32(
        test_tcp_flow.b.ip, flow.b.ip
    );

    TEST_ASSERT_EQUAL_UINT16(
        test_tcp_flow.b.port, flow.b.port
    );

    /* Verify that packet and byte counters remain unchanged */
    TEST_ASSERT_EQUAL_UINT64(
        test_tcp_flow.packets, flow.packets
    );

    TEST_ASSERT_EQUAL_UINT64(
        test_tcp_flow.bytes, flow.bytes
    );
}

/* Test successful allocation of a flow table */
void test_flow_table_create_success(void)
{
    flow_table_t *table = flow_table_create();

    TEST_ASSERT_NOT_NULL(table);

    /* Release allocated memory */
    TEST_ASSERT_TRUE(flow_table_destroy(&table));
    TEST_ASSERT_NULL(table);
}

/* Test that a newly created flow table contains no flows */
void test_flow_table_create_empty_count(void)
{
    flow_table_t *table = flow_table_create();

    TEST_ASSERT_NOT_NULL(table);

    TEST_ASSERT_EQUAL_UINT(0, flow_table_count(table));

    TEST_ASSERT_TRUE(flow_table_destroy(&table));
}

/* Test that an empty flow table has no accessible entries */
void test_flow_table_create_empty_entries(void)
{
    flow_table_t *table = flow_table_create();

    TEST_ASSERT_NOT_NULL(table);

    TEST_ASSERT_NULL(flow_table_get(table, 0));
    TEST_ASSERT_NULL(flow_table_get(table, 1));

    TEST_ASSERT_TRUE(flow_table_destroy(&table));
}

/* Test creating multiple independent flow tables */
void test_flow_table_create_multiple(void)
{
    flow_table_t *table1 = flow_table_create();
    flow_table_t *table2 = flow_table_create();

    TEST_ASSERT_NOT_NULL(table1);
    TEST_ASSERT_NOT_NULL(table2);

    /* Verify that separate structures were allocated */
    TEST_ASSERT_NOT_EQUAL(table1, table2);

    /* Verify that both tables are initially empty */
    TEST_ASSERT_EQUAL_UINT(0, flow_table_count(table1));
    TEST_ASSERT_EQUAL_UINT(0, flow_table_count(table2));

    TEST_ASSERT_TRUE(flow_table_destroy(&table1));
    TEST_ASSERT_TRUE(flow_table_destroy(&table2));

    TEST_ASSERT_NULL(table1);
    TEST_ASSERT_NULL(table2);
}

/* Test creating a new table after destroying an existing table */
void test_flow_table_create_after_destroy(void)
{
    flow_table_t *table = flow_table_create();

    TEST_ASSERT_NOT_NULL(table);

    TEST_ASSERT_TRUE(flow_table_destroy(&table));
    TEST_ASSERT_NULL(table);

    /* Create another table */
    table = flow_table_create();

    TEST_ASSERT_NOT_NULL(table);
    TEST_ASSERT_EQUAL_UINT(0, flow_table_count(table));
    TEST_ASSERT_NULL(flow_table_get(table, 0));

    TEST_ASSERT_TRUE(flow_table_destroy(&table));
    TEST_ASSERT_NULL(table);
}

/* Test that independently allocated tables remain valid */
void test_flow_table_create_independent(void)
{
    flow_table_t *table1 = flow_table_create();
    flow_table_t *table2 = flow_table_create();

    TEST_ASSERT_NOT_NULL(table1);
    TEST_ASSERT_NOT_NULL(table2);

    /* Destroy the first table */
    TEST_ASSERT_TRUE(flow_table_destroy(&table1));
    TEST_ASSERT_NULL(table1);

    /* Verify that the second table remains usable */
    TEST_ASSERT_NOT_NULL(table2);
    TEST_ASSERT_EQUAL_UINT(0, flow_table_count(table2));
    TEST_ASSERT_NULL(flow_table_get(table2, 0));

    TEST_ASSERT_TRUE(flow_table_destroy(&table2));
    TEST_ASSERT_NULL(table2);
}

/* Test a NULL pointer to a flow table pointer */
void test_flow_table_destroy_null_pointer(void)
{
    TEST_ASSERT_FALSE(flow_table_destroy(NULL));
}

/* Test a pointer referencing a NULL flow table */
void test_flow_table_destroy_null_table(void)
{
    flow_table_t *table = NULL;

    TEST_ASSERT_FALSE(flow_table_destroy(&table));

    TEST_ASSERT_NULL(table);
}

/* Test successfully destroying an empty flow table */
void test_flow_table_destroy_empty(void)
{
    flow_table_t *table = flow_table_create();

    TEST_ASSERT_NOT_NULL(table);
    TEST_ASSERT_EQUAL_UINT(0, flow_table_count(table));

    /* Destroy the empty table */
    TEST_ASSERT_TRUE(flow_table_destroy(&table));

    /* Verify that the caller's pointer was reset */
    TEST_ASSERT_NULL(table);
}

/* Test attempting to destroy the same table twice */
void test_flow_table_destroy_twice(void)
{
    flow_table_t *table = flow_table_create();

    TEST_ASSERT_NOT_NULL(table);

    /* First destruction should succeed */
    TEST_ASSERT_TRUE(flow_table_destroy(&table));
    TEST_ASSERT_NULL(table);

    /* Second destruction should fail safely */
    TEST_ASSERT_FALSE(flow_table_destroy(&table));
    TEST_ASSERT_NULL(table);
}

/* Test destroying independently allocated flow tables */
void test_flow_table_destroy_multiple(void)
{
    flow_table_t *table1 = flow_table_create();
    flow_table_t *table2 = flow_table_create();

    TEST_ASSERT_NOT_NULL(table1);
    TEST_ASSERT_NOT_NULL(table2);

    /* Destroy the first table */
    TEST_ASSERT_TRUE(flow_table_destroy(&table1));
    TEST_ASSERT_NULL(table1);

    /* Verify that the second table remains valid */
    TEST_ASSERT_NOT_NULL(table2);
    TEST_ASSERT_EQUAL_UINT(0, flow_table_count(table2));

    /* Destroy the second table */
    TEST_ASSERT_TRUE(flow_table_destroy(&table2));
    TEST_ASSERT_NULL(table2);
}

/* Test recreating and destroying a flow table */
void test_flow_table_destroy_recreate(void)
{
    flow_table_t *table = flow_table_create();

    TEST_ASSERT_NOT_NULL(table);

    /* Destroy the original table */
    TEST_ASSERT_TRUE(flow_table_destroy(&table));
    TEST_ASSERT_NULL(table);

    /* Allocate another table using the same pointer */
    table = flow_table_create();

    TEST_ASSERT_NOT_NULL(table);
    TEST_ASSERT_EQUAL_UINT(0, flow_table_count(table));

    /* Destroy the replacement table */
    TEST_ASSERT_TRUE(flow_table_destroy(&table));
    TEST_ASSERT_NULL(table);
}

/* Test destroying a table containing one flow */
void test_flow_table_destroy_single_flow(void)
{
    flow_table_t *table = flow_table_create();

    TEST_ASSERT_NOT_NULL(table);

    endpoint_t src = {
        .ip = 0xc0a80101,
        .port = 49152
    };

    endpoint_t dst = {
        .ip = 0xc0a80102,
        .port = 80
    };

    /* Allocate the internal flow array by adding a flow */
    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_TCP, src, dst, 60)
    );

    TEST_ASSERT_EQUAL_UINT(1, flow_table_count(table));

    /* Destroy both the internal array and table structure */
    TEST_ASSERT_TRUE(flow_table_destroy(&table));

    TEST_ASSERT_NULL(table);
}

/* Test destroying a table containing multiple flows */
void test_flow_table_destroy_multiple_flows(void)
{
    flow_table_t *table = flow_table_create();

    TEST_ASSERT_NOT_NULL(table);

    endpoint_t src = {
        .ip = 0xc0a80101,
        .port = 49152
    };

    endpoint_t dst = {
        .ip = 0xc0a80102,
        .port = 80
    };

    /* Add three distinct flows */
    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_TCP, src, dst, 60)
    );

    dst.port = 443;

    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_TCP, src, dst, 100)
    );

    dst.port = 53;

    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_UDP, src, dst, 80)
    );

    TEST_ASSERT_EQUAL_UINT(3, flow_table_count(table));

    TEST_ASSERT_TRUE(flow_table_destroy(&table));

    TEST_ASSERT_NULL(table);
}

/* Test destruction after the internal flow array has grown */
void test_flow_table_destroy_expanded_table(void)
{
    flow_table_t *table = flow_table_create();

    TEST_ASSERT_NOT_NULL(table);

    endpoint_t src = {
        .ip = 0xc0a80101,
        .port = 49152
    };

    endpoint_t dst = {
        .ip = 0xc0a80102,
        .port = 80
    };

    /* Add enough distinct flows to trigger capacity growth */
    for (uint16_t i = 0; i < 32; i++) {
        dst.port = (uint16_t)(80 + i);

        TEST_ASSERT_TRUE(
            flow_table_add(table, PROTO_TCP, src, dst, 60)
        );
    }

    TEST_ASSERT_EQUAL_UINT(32, flow_table_count(table));

    /* Destroy the expanded table */
    TEST_ASSERT_TRUE(flow_table_destroy(&table));

    TEST_ASSERT_NULL(table);
}

/* Test counting flows in a NULL table */
void test_flow_table_count_null(void)
{
    TEST_ASSERT_EQUAL_UINT(0, flow_table_count(NULL));
}

/* Test counting flows in a newly created table */
void test_flow_table_count_empty(void)
{
    flow_table_t *table = flow_table_create();

    TEST_ASSERT_NOT_NULL(table);

    TEST_ASSERT_EQUAL_UINT(0, flow_table_count(table));

    TEST_ASSERT_TRUE(flow_table_destroy(&table));
}

/* Test counting flows after destroying the table */
void test_flow_table_count_destroyed(void)
{
    flow_table_t *table = flow_table_create();

    TEST_ASSERT_NOT_NULL(table);

    TEST_ASSERT_TRUE(flow_table_destroy(&table));
    TEST_ASSERT_NULL(table);

    TEST_ASSERT_EQUAL_UINT(0, flow_table_count(table));
}

/* Test counting a single flow */
void test_flow_table_count_single_flow(void)
{
    flow_table_t *table = flow_table_create();

    TEST_ASSERT_NOT_NULL(table);

    endpoint_t src = { .ip = 0xc0a80101, .port = 49152 };
    endpoint_t dst = { .ip = 0xc0a80102, .port = 80 };

    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_TCP, src, dst, 60)
    );

    TEST_ASSERT_EQUAL_UINT(1, flow_table_count(table));

    TEST_ASSERT_TRUE(flow_table_destroy(&table));
}

/* Test counting multiple distinct flows */
void test_flow_table_count_multiple_flows(void)
{
    flow_table_t *table = flow_table_create();

    TEST_ASSERT_NOT_NULL(table);

    endpoint_t src = { .ip = 0xc0a80101, .port = 49152 };
    endpoint_t dst = { .ip = 0xc0a80102, .port = 80 };

    TEST_ASSERT_EQUAL_UINT(0, flow_table_count(table));

    /* Add the first flow */
    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_TCP, src, dst, 60)
    );

    TEST_ASSERT_EQUAL_UINT(1, flow_table_count(table));

    /* Add a second distinct flow */
    dst.port = 443;

    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_TCP, src, dst, 100)
    );

    TEST_ASSERT_EQUAL_UINT(2, flow_table_count(table));

    /* Add a third distinct flow */
    dst.port = 53;

    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_UDP, src, dst, 80)
    );

    TEST_ASSERT_EQUAL_UINT(3, flow_table_count(table));

    TEST_ASSERT_TRUE(flow_table_destroy(&table));
}

/* Test that repeated packets do not increase the flow count */
void test_flow_table_count_existing_flow(void)
{
    flow_table_t *table = flow_table_create();

    TEST_ASSERT_NOT_NULL(table);

    endpoint_t src = { .ip = 0xc0a80101, .port = 49152 };
    endpoint_t dst = { .ip = 0xc0a80102, .port = 80 };

    /* Add the first packet */
    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_TCP, src, dst, 60)
    );

    TEST_ASSERT_EQUAL_UINT(1, flow_table_count(table));

    /* Add another packet belonging to the same flow */
    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_TCP, src, dst, 100)
    );

    TEST_ASSERT_EQUAL_UINT(1, flow_table_count(table));

    /* Add a third packet belonging to the same flow */
    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_TCP, src, dst, 120)
    );

    TEST_ASSERT_EQUAL_UINT(1, flow_table_count(table));

    TEST_ASSERT_TRUE(flow_table_destroy(&table));
}

/* Test that reverse-direction packets do not increase the count */
void test_flow_table_count_reverse_flow(void)
{
    flow_table_t *table = flow_table_create();

    TEST_ASSERT_NOT_NULL(table);

    endpoint_t src = { .ip = 0xc0a80101, .port = 49152 };
    endpoint_t dst = { .ip = 0xc0a80102, .port = 80 };

    /* Add a forward-direction packet */
    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_TCP, src, dst, 60)
    );

    TEST_ASSERT_EQUAL_UINT(1, flow_table_count(table));

    /* Add a reverse-direction packet */
    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_TCP, dst, src, 80)
    );

    TEST_ASSERT_EQUAL_UINT(1, flow_table_count(table));

    TEST_ASSERT_TRUE(flow_table_destroy(&table));
}

/* Test that TCP and UDP flows are counted separately */
void test_flow_table_count_different_protocols(void)
{
    flow_table_t *table = flow_table_create();

    TEST_ASSERT_NOT_NULL(table);

    endpoint_t src = { .ip = 0xc0a80101, .port = 49152 };
    endpoint_t dst = { .ip = 0xc0a80102, .port = 53 };

    /* Add a TCP flow */
    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_TCP, src, dst, 60)
    );

    TEST_ASSERT_EQUAL_UINT(1, flow_table_count(table));

    /* Add a UDP flow with identical endpoints */
    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_UDP, src, dst, 80)
    );

    TEST_ASSERT_EQUAL_UINT(2, flow_table_count(table));

    TEST_ASSERT_TRUE(flow_table_destroy(&table));
}

/* Test that the flow count remains correct after reallocations */
void test_flow_table_count_capacity_growth(void)
{
    flow_table_t *table = flow_table_create();

    TEST_ASSERT_NOT_NULL(table);

    endpoint_t src = { .ip = 0xc0a80101, .port = 49152 };
    endpoint_t dst = { .ip = 0xc0a80102, .port = 80 };

    /* Add 33 distinct flows to trigger several capacity increases */
    for (uint16_t i = 0; i < 33; i++) {
        dst.port = (uint16_t)(80 + i);

        TEST_ASSERT_TRUE(
            flow_table_add(table, PROTO_TCP, src, dst, 60)
        );

        TEST_ASSERT_EQUAL_UINT(
            (unsigned int)i + 1,
            flow_table_count(table)
        );
    }

    TEST_ASSERT_EQUAL_UINT(33, flow_table_count(table));

    TEST_ASSERT_TRUE(flow_table_destroy(&table));
}

/* Test that separate tables maintain independent counts */
void test_flow_table_count_independent_tables(void)
{
    flow_table_t *table1 = flow_table_create();
    flow_table_t *table2 = flow_table_create();

    TEST_ASSERT_NOT_NULL(table1);
    TEST_ASSERT_NOT_NULL(table2);

    endpoint_t src = { .ip = 0xc0a80101, .port = 49152 };
    endpoint_t dst = { .ip = 0xc0a80102, .port = 80 };

    /* Add a flow to the first table */
    TEST_ASSERT_TRUE(
        flow_table_add(table1, PROTO_TCP, src, dst, 60)
    );

    TEST_ASSERT_EQUAL_UINT(1, flow_table_count(table1));
    TEST_ASSERT_EQUAL_UINT(0, flow_table_count(table2));

    /* Add two flows to the second table */
    TEST_ASSERT_TRUE(
        flow_table_add(table2, PROTO_TCP, src, dst, 60)
    );

    dst.port = 443;

    TEST_ASSERT_TRUE(
        flow_table_add(table2, PROTO_TCP, src, dst, 80)
    );

    TEST_ASSERT_EQUAL_UINT(1, flow_table_count(table1));
    TEST_ASSERT_EQUAL_UINT(2, flow_table_count(table2));

    TEST_ASSERT_TRUE(flow_table_destroy(&table1));

    /* Destroying the first table must not affect the second */
    TEST_ASSERT_EQUAL_UINT(2, flow_table_count(table2));

    TEST_ASSERT_TRUE(flow_table_destroy(&table2));
}

/* Test that rejecting an unsupported protocol preserves the count */
void test_flow_table_count_failed_add(void)
{
    flow_table_t *table = flow_table_create();

    TEST_ASSERT_NOT_NULL(table);

    endpoint_t src = { .ip = 0xc0a80101, .port = 49152 };
    endpoint_t dst = { .ip = 0xc0a80102, .port = 80 };

    /* Add a valid TCP flow */
    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_TCP, src, dst, 60)
    );

    TEST_ASSERT_EQUAL_UINT(1, flow_table_count(table));

    /* Attempt to add an unsupported protocol (ICMP) */
    TEST_ASSERT_FALSE(
        flow_table_add(table, 1, src, dst, 60)
    );

    /* The existing count must remain unchanged */
    TEST_ASSERT_EQUAL_UINT(1, flow_table_count(table));

    TEST_ASSERT_TRUE(flow_table_destroy(&table));
}

/* Test that counting flows does not modify the table */
void test_flow_table_count_repeated_calls(void)
{
    flow_table_t *table = flow_table_create();

    TEST_ASSERT_NOT_NULL(table);

    endpoint_t src = { .ip = 0xc0a80101, .port = 49152 };
    endpoint_t dst = { .ip = 0xc0a80102, .port = 80 };

    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_TCP, src, dst, 60)
    );

    /* Repeated calls should return the same value */
    for (size_t i = 0; i < 10; i++) {
        TEST_ASSERT_EQUAL_UINT(1, flow_table_count(table));
    }

    TEST_ASSERT_TRUE(flow_table_destroy(&table));
}


/* Test retrieving a flow from a NULL table */
void test_flow_table_get_null_table(void)
{
    TEST_ASSERT_NULL(flow_table_get(NULL, 0));
}

/* Test retrieving a flow from an empty table */
void test_flow_table_get_empty_table(void)
{
    flow_table_t *table = flow_table_create();

    TEST_ASSERT_NOT_NULL(table);

    TEST_ASSERT_NULL(flow_table_get(table, 0));

    TEST_ASSERT_TRUE(flow_table_destroy(&table));
}

/* Test retrieving a nonzero index from an empty table */
void test_flow_table_get_empty_nonzero_index(void)
{
    flow_table_t *table = flow_table_create();

    TEST_ASSERT_NOT_NULL(table);

    TEST_ASSERT_NULL(flow_table_get(table, 5));

    TEST_ASSERT_TRUE(flow_table_destroy(&table));
}

/* Test retrieving a flow using the maximum size_t value */
void test_flow_table_get_max_index(void)
{
    flow_table_t *table = flow_table_create();

    TEST_ASSERT_NOT_NULL(table);

    TEST_ASSERT_NULL(flow_table_get(table, SIZE_MAX));

    TEST_ASSERT_TRUE(flow_table_destroy(&table));
}

/* Test retrieving a flow after destroying the table */
void test_flow_table_get_destroyed(void)
{
    flow_table_t *table = flow_table_create();

    TEST_ASSERT_NOT_NULL(table);

    TEST_ASSERT_TRUE(flow_table_destroy(&table));
    TEST_ASSERT_NULL(table);

    TEST_ASSERT_NULL(flow_table_get(table, 0));
}

/* Test retrieving the only flow in a table */
void test_flow_table_get_single_flow(void)
{
    flow_table_t *table = flow_table_create();

    TEST_ASSERT_NOT_NULL(table);

    endpoint_t src = { .ip = 0xc0a80101, .port = 49152 };
    endpoint_t dst = { .ip = 0xc0a80102, .port = 80 };

    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_TCP, src, dst, 60)
    );

    const flow_t *flow = flow_table_get(table, 0);

    TEST_ASSERT_NOT_NULL(flow);

    /* Verify the protocol */
    TEST_ASSERT_EQUAL_UINT8(PROTO_TCP, flow->protocol);

    /* Verify endpoint A */
    TEST_ASSERT_EQUAL_HEX32(src.ip, flow->a.ip);
    TEST_ASSERT_EQUAL_UINT16(src.port, flow->a.port);

    /* Verify endpoint B */
    TEST_ASSERT_EQUAL_HEX32(dst.ip, flow->b.ip);
    TEST_ASSERT_EQUAL_UINT16(dst.port, flow->b.port);

    /* Verify packet and byte counters */
    TEST_ASSERT_EQUAL_UINT64(1, flow->packets);
    TEST_ASSERT_EQUAL_UINT64(60, flow->bytes);

    TEST_ASSERT_TRUE(flow_table_destroy(&table));
}

/* Test retrieving a UDP flow */
void test_flow_table_get_udp_flow(void)
{
    flow_table_t *table = flow_table_create();

    TEST_ASSERT_NOT_NULL(table);

    endpoint_t src = { .ip = 0xc0a80101, .port = 49152 };
    endpoint_t dst = { .ip = 0xc0a80102, .port = 53 };

    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_UDP, src, dst, 80)
    );

    const flow_t *flow = flow_table_get(table, 0);

    TEST_ASSERT_NOT_NULL(flow);

    TEST_ASSERT_EQUAL_UINT8(PROTO_UDP, flow->protocol);

    TEST_ASSERT_EQUAL_HEX32(src.ip, flow->a.ip);
    TEST_ASSERT_EQUAL_UINT16(src.port, flow->a.port);

    TEST_ASSERT_EQUAL_HEX32(dst.ip, flow->b.ip);
    TEST_ASSERT_EQUAL_UINT16(dst.port, flow->b.port);

    TEST_ASSERT_EQUAL_UINT64(1, flow->packets);
    TEST_ASSERT_EQUAL_UINT64(80, flow->bytes);

    TEST_ASSERT_TRUE(flow_table_destroy(&table));
}

/* Test retrieving flows in their original insertion order */
void test_flow_table_get_multiple_flows(void)
{
    flow_table_t *table = flow_table_create();

    TEST_ASSERT_NOT_NULL(table);

    endpoint_t src = { .ip = 0xc0a80101, .port = 49152 };
    endpoint_t dst1 = { .ip = 0xc0a80102, .port = 443 };
    endpoint_t dst2 = { .ip = 0xc0a80102, .port = 80 };
    endpoint_t dst3 = { .ip = 0xc0a80102, .port = 53 };

    /* Add three distinct flows */
    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_TCP, src, dst1, 60)
    );

    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_TCP, src, dst2, 100)
    );

    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_UDP, src, dst3, 80)
    );

    TEST_ASSERT_EQUAL_UINT(3, flow_table_count(table));

    /* Retrieve each flow */
    const flow_t *flow1 = flow_table_get(table, 0);
    const flow_t *flow2 = flow_table_get(table, 1);
    const flow_t *flow3 = flow_table_get(table, 2);

    TEST_ASSERT_NOT_NULL(flow1);
    TEST_ASSERT_NOT_NULL(flow2);
    TEST_ASSERT_NOT_NULL(flow3);

    /* Verify the first flow */
    TEST_ASSERT_EQUAL_UINT8(PROTO_TCP, flow1->protocol);
    TEST_ASSERT_EQUAL_UINT16(443, flow1->b.port);
    TEST_ASSERT_EQUAL_UINT64(60, flow1->bytes);

    /* Verify the second flow */
    TEST_ASSERT_EQUAL_UINT8(PROTO_TCP, flow2->protocol);
    TEST_ASSERT_EQUAL_UINT16(80, flow2->b.port);
    TEST_ASSERT_EQUAL_UINT64(100, flow2->bytes);

    /* Verify the third flow */
    TEST_ASSERT_EQUAL_UINT8(PROTO_UDP, flow3->protocol);
    TEST_ASSERT_EQUAL_UINT16(53, flow3->b.port);
    TEST_ASSERT_EQUAL_UINT64(80, flow3->bytes);

    TEST_ASSERT_TRUE(flow_table_destroy(&table));
}

/* Test retrieving an index equal to the flow count */
void test_flow_table_get_index_equal_count(void)
{
    flow_table_t *table = flow_table_create();

    TEST_ASSERT_NOT_NULL(table);

    endpoint_t src = { .ip = 0xc0a80101, .port = 49152 };
    endpoint_t dst = { .ip = 0xc0a80102, .port = 80 };

    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_TCP, src, dst, 60)
    );

    TEST_ASSERT_EQUAL_UINT(1, flow_table_count(table));

    /* Index zero is valid */
    TEST_ASSERT_NOT_NULL(flow_table_get(table, 0));

    /* Index one is out of bounds */
    TEST_ASSERT_NULL(flow_table_get(table, 1));

    TEST_ASSERT_TRUE(flow_table_destroy(&table));
}

/* Test retrieving an index greater than the flow count */
void test_flow_table_get_index_greater_count(void)
{
    flow_table_t *table = flow_table_create();

    TEST_ASSERT_NOT_NULL(table);

    endpoint_t src = { .ip = 0xc0a80101, .port = 49152 };
    endpoint_t dst = { .ip = 0xc0a80102, .port = 80 };

    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_TCP, src, dst, 60)
    );

    TEST_ASSERT_NULL(flow_table_get(table, 5));
    TEST_ASSERT_NULL(flow_table_get(table, 100));
    TEST_ASSERT_NULL(flow_table_get(table, SIZE_MAX));

    TEST_ASSERT_TRUE(flow_table_destroy(&table));
}

/* Test that uninitialized array entries cannot be retrieved */
void test_flow_table_get_unused_capacity(void)
{
    flow_table_t *table = flow_table_create();

    TEST_ASSERT_NOT_NULL(table);

    endpoint_t src = { .ip = 0xc0a80101, .port = 49152 };
    endpoint_t dst = { .ip = 0xc0a80102, .port = 80 };

    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_TCP, src, dst, 60)
    );

    TEST_ASSERT_EQUAL_UINT(1, flow_table_count(table));

    /* Only the first entry is initialized */
    TEST_ASSERT_NOT_NULL(flow_table_get(table, 0));

    /* Remaining capacity must not be accessible */
    TEST_ASSERT_NULL(flow_table_get(table, 1));
    TEST_ASSERT_NULL(flow_table_get(table, 2));
    TEST_ASSERT_NULL(flow_table_get(table, 3));

    TEST_ASSERT_TRUE(flow_table_destroy(&table));
}

/* Test retrieving the last valid index in a populated table */
void test_flow_table_get_last_valid_index(void)
{
    flow_table_t *table = flow_table_create();

    TEST_ASSERT_NOT_NULL(table);

    endpoint_t src = { .ip = 0xc0a80101, .port = 49152 };
    endpoint_t dst = { .ip = 0xc0a80102, .port = 80 };

    /* Add four distinct flows */
    for (uint16_t i = 0; i < 4; i++) {
        dst.port = (uint16_t)(80 + i);

        TEST_ASSERT_TRUE(
            flow_table_add(table, PROTO_TCP, src, dst, 60)
        );
    }

    size_t count = flow_table_count(table);

    TEST_ASSERT_EQUAL_UINT(4, count);

    /* Retrieve the last valid entry */
    const flow_t *flow = flow_table_get(table, count - 1);

    TEST_ASSERT_NOT_NULL(flow);
    TEST_ASSERT_EQUAL_UINT16(83, flow->b.port);

    /* The next index must be invalid */
    TEST_ASSERT_NULL(flow_table_get(table, count));

    TEST_ASSERT_TRUE(flow_table_destroy(&table));
}

/* Test retrieving updated packet and byte counters */
void test_flow_table_get_updated_counters(void)
{
    flow_table_t *table = flow_table_create();

    TEST_ASSERT_NOT_NULL(table);

    endpoint_t src = { .ip = 0xc0a80101, .port = 49152 };
    endpoint_t dst = { .ip = 0xc0a80102, .port = 80 };

    /* Add three packets belonging to the same flow */
    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_TCP, src, dst, 60)
    );

    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_TCP, src, dst, 100)
    );

    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_TCP, src, dst, 120)
    );

    TEST_ASSERT_EQUAL_UINT(1, flow_table_count(table));

    const flow_t *flow = flow_table_get(table, 0);

    TEST_ASSERT_NOT_NULL(flow);

    TEST_ASSERT_EQUAL_UINT64(3, flow->packets);
    TEST_ASSERT_EQUAL_UINT64(280, flow->bytes);

    TEST_ASSERT_TRUE(flow_table_destroy(&table));
}

/* Test retrieving a flow containing forward and reverse packets */
void test_flow_table_get_bidirectional(void)
{
    flow_table_t *table = flow_table_create();

    TEST_ASSERT_NOT_NULL(table);

    endpoint_t src = { .ip = 0xc0a80101, .port = 49152 };
    endpoint_t dst = { .ip = 0xc0a80102, .port = 80 };

    /* Add a forward-direction packet */
    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_TCP, src, dst, 60)
    );

    /* Add a reverse-direction packet */
    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_TCP, dst, src, 100)
    );

    TEST_ASSERT_EQUAL_UINT(1, flow_table_count(table));

    const flow_t *flow = flow_table_get(table, 0);

    TEST_ASSERT_NOT_NULL(flow);

    /* Verify that the original direction is preserved */
    TEST_ASSERT_EQUAL_HEX32(src.ip, flow->a.ip);
    TEST_ASSERT_EQUAL_UINT16(src.port, flow->a.port);

    TEST_ASSERT_EQUAL_HEX32(dst.ip, flow->b.ip);
    TEST_ASSERT_EQUAL_UINT16(dst.port, flow->b.port);

    /* Verify aggregation across both directions */
    TEST_ASSERT_EQUAL_UINT64(2, flow->packets);
    TEST_ASSERT_EQUAL_UINT64(160, flow->bytes);

    TEST_ASSERT_NULL(flow_table_get(table, 1));

    TEST_ASSERT_TRUE(flow_table_destroy(&table));
}

/* Test retrieving different protocols with identical endpoints */
void test_flow_table_get_different_protocols(void)
{
    flow_table_t *table = flow_table_create();

    TEST_ASSERT_NOT_NULL(table);

    endpoint_t src = { .ip = 0xc0a80101, .port = 49152 };
    endpoint_t dst = { .ip = 0xc0a80102, .port = 53 };

    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_TCP, src, dst, 60)
    );

    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_UDP, src, dst, 80)
    );

    TEST_ASSERT_EQUAL_UINT(2, flow_table_count(table));

    const flow_t *tcp = flow_table_get(table, 0);
    const flow_t *udp = flow_table_get(table, 1);

    TEST_ASSERT_NOT_NULL(tcp);
    TEST_ASSERT_NOT_NULL(udp);

    TEST_ASSERT_EQUAL_UINT8(PROTO_TCP, tcp->protocol);
    TEST_ASSERT_EQUAL_UINT8(PROTO_UDP, udp->protocol);

    TEST_ASSERT_EQUAL_UINT64(1, tcp->packets);
    TEST_ASSERT_EQUAL_UINT64(1, udp->packets);

    TEST_ASSERT_EQUAL_UINT64(60, tcp->bytes);
    TEST_ASSERT_EQUAL_UINT64(80, udp->bytes);

    TEST_ASSERT_TRUE(flow_table_destroy(&table));
}

/* Test retrieving all flows after multiple reallocations */
void test_flow_table_get_capacity_growth(void)
{
    flow_table_t *table = flow_table_create();

    TEST_ASSERT_NOT_NULL(table);

    endpoint_t src = { .ip = 0xc0a80101, .port = 49152 };
    endpoint_t dst = { .ip = 0xc0a80102, .port = 80 };

    /* Add 33 distinct flows to trigger capacity growth */
    for (uint16_t i = 0; i < 33; i++) {
        dst.port = (uint16_t)(80 + i);

        TEST_ASSERT_TRUE(
            flow_table_add(table,
                           PROTO_TCP,
                           src,
                           dst,
                           (uint32_t)(60 + i))
        );
    }

    TEST_ASSERT_EQUAL_UINT(33, flow_table_count(table));

    /* Verify that every entry survived the reallocations */
    for (size_t i = 0; i < 33; i++) {
        const flow_t *flow = flow_table_get(table, i);

        TEST_ASSERT_NOT_NULL(flow);

        TEST_ASSERT_EQUAL_UINT8(PROTO_TCP, flow->protocol);

        TEST_ASSERT_EQUAL_HEX32(src.ip, flow->a.ip);
        TEST_ASSERT_EQUAL_UINT16(src.port, flow->a.port);

        TEST_ASSERT_EQUAL_HEX32(dst.ip, flow->b.ip);
        TEST_ASSERT_EQUAL_UINT16(
            (uint16_t)(80 + i), flow->b.port
        );

        TEST_ASSERT_EQUAL_UINT64(1, flow->packets);
        TEST_ASSERT_EQUAL_UINT64(
            (uint64_t)(60 + i), flow->bytes
        );
    }

    /* Index 33 is outside the initialized entries */
    TEST_ASSERT_NULL(flow_table_get(table, 33));

    TEST_ASSERT_TRUE(flow_table_destroy(&table));
}

/* Test retrieving a flow with boundary endpoint values */
void test_flow_table_get_endpoint_boundaries(void)
{
    flow_table_t *table = flow_table_create();

    TEST_ASSERT_NOT_NULL(table);

    endpoint_t src = {
        .ip = 0,
        .port = 0
    };

    endpoint_t dst = {
        .ip = UINT32_MAX,
        .port = UINT16_MAX
    };

    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_UDP, src, dst, 60)
    );

    const flow_t *flow = flow_table_get(table, 0);

    TEST_ASSERT_NOT_NULL(flow);

    TEST_ASSERT_EQUAL_HEX32(0, flow->a.ip);
    TEST_ASSERT_EQUAL_UINT16(0, flow->a.port);

    TEST_ASSERT_EQUAL_HEX32(UINT32_MAX, flow->b.ip);
    TEST_ASSERT_EQUAL_UINT16(UINT16_MAX, flow->b.port);

    TEST_ASSERT_TRUE(flow_table_destroy(&table));
}

/* Test retrieving flows from independently allocated tables */
void test_flow_table_get_independent_tables(void)
{
    flow_table_t *table1 = flow_table_create();
    flow_table_t *table2 = flow_table_create();

    TEST_ASSERT_NOT_NULL(table1);
    TEST_ASSERT_NOT_NULL(table2);

    endpoint_t src = { .ip = 0xc0a80101, .port = 49152 };
    endpoint_t dst = { .ip = 0xc0a80102, .port = 80 };

    TEST_ASSERT_TRUE(
        flow_table_add(table1, PROTO_TCP, src, dst, 60)
    );

    dst.port = 53;

    TEST_ASSERT_TRUE(
        flow_table_add(table2, PROTO_UDP, src, dst, 100)
    );

    const flow_t *flow1 = flow_table_get(table1, 0);
    const flow_t *flow2 = flow_table_get(table2, 0);

    TEST_ASSERT_NOT_NULL(flow1);
    TEST_ASSERT_NOT_NULL(flow2);

    TEST_ASSERT_EQUAL_UINT8(PROTO_TCP, flow1->protocol);
    TEST_ASSERT_EQUAL_UINT16(80, flow1->b.port);
    TEST_ASSERT_EQUAL_UINT64(60, flow1->bytes);

    TEST_ASSERT_EQUAL_UINT8(PROTO_UDP, flow2->protocol);
    TEST_ASSERT_EQUAL_UINT16(53, flow2->b.port);
    TEST_ASSERT_EQUAL_UINT64(100, flow2->bytes);

    /* Destroying the first table must not affect the second */
    TEST_ASSERT_TRUE(flow_table_destroy(&table1));

    flow2 = flow_table_get(table2, 0);

    TEST_ASSERT_NOT_NULL(flow2);
    TEST_ASSERT_EQUAL_UINT8(PROTO_UDP, flow2->protocol);

    TEST_ASSERT_TRUE(flow_table_destroy(&table2));
}

/* Test that repeated retrieval returns the same stored entry */
void test_flow_table_get_repeated(void)
{
    flow_table_t *table = flow_table_create();

    TEST_ASSERT_NOT_NULL(table);

    endpoint_t src = { .ip = 0xc0a80101, .port = 49152 };
    endpoint_t dst = { .ip = 0xc0a80102, .port = 80 };

    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_TCP, src, dst, 60)
    );

    const flow_t *first = flow_table_get(table, 0);

    TEST_ASSERT_NOT_NULL(first);

    /* Repeated retrieval should return the same address */
    for (size_t i = 0; i < 10; i++) {
        const flow_t *current = flow_table_get(table, 0);

        TEST_ASSERT_EQUAL_PTR(first, current);
    }

    /* Retrieval must not modify the table */
    TEST_ASSERT_EQUAL_UINT(1, flow_table_count(table));
    TEST_ASSERT_EQUAL_UINT64(1, first->packets);
    TEST_ASSERT_EQUAL_UINT64(60, first->bytes);

    TEST_ASSERT_TRUE(flow_table_destroy(&table));
}

static const endpoint_t add_endpoint_a = {
    .ip = 0xc0a80101,
    .port = 49152
};

static const endpoint_t add_endpoint_b = {
    .ip = 0xc0a80102,
    .port = 80
};

static const endpoint_t add_endpoint_c = {
    .ip = 0xc0a80103,
    .port = 443
};

/* Test adding a packet to a NULL table */
void test_flow_table_add_null_table(void)
{
    TEST_ASSERT_FALSE(
        flow_table_add(NULL, PROTO_TCP,
                       add_endpoint_a, add_endpoint_b, 60)
    );
}


/* Test adding a packet with an unsupported protocol */
void test_flow_table_add_invalid_protocol(void)
{
    flow_table_t *table = flow_table_create();

    TEST_ASSERT_NOT_NULL(table);

    /* Protocol 1 represents ICMP */
    TEST_ASSERT_FALSE(
        flow_table_add(table, 1,
                       add_endpoint_a, add_endpoint_b, 60)
    );

    TEST_ASSERT_EQUAL_UINT(0, flow_table_count(table));

    TEST_ASSERT_TRUE(flow_table_destroy(&table));
}


/* Test an unsupported protocol against a populated table */
void test_flow_table_add_invalid_protocol_populated(void)
{
    flow_table_t *table = flow_table_create();

    TEST_ASSERT_NOT_NULL(table);

    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_TCP,
                       add_endpoint_a, add_endpoint_b, 60)
    );

    TEST_ASSERT_FALSE(
        flow_table_add(table, 1,
                       add_endpoint_a, add_endpoint_b, 100)
    );

    TEST_ASSERT_EQUAL_UINT(1, flow_table_count(table));

    const flow_t *flow = flow_table_get(table, 0);

    TEST_ASSERT_NOT_NULL(flow);
    TEST_ASSERT_EQUAL_UINT64(1, flow->packets);
    TEST_ASSERT_EQUAL_UINT64(60, flow->bytes);

    TEST_ASSERT_TRUE(flow_table_destroy(&table));
}

/* Test inserting the first TCP flow into an empty table */
void test_flow_table_add_first_tcp(void)
{
    flow_table_t *table = flow_table_create();

    TEST_ASSERT_NOT_NULL(table);
    TEST_ASSERT_EQUAL_UINT(0, flow_table_count(table));

    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_TCP,
                       add_endpoint_a, add_endpoint_b, 60)
    );

    TEST_ASSERT_EQUAL_UINT(1, flow_table_count(table));

    const flow_t *flow = flow_table_get(table, 0);

    TEST_ASSERT_NOT_NULL(flow);

    TEST_ASSERT_EQUAL_UINT8(PROTO_TCP, flow->protocol);

    TEST_ASSERT_EQUAL_HEX32(add_endpoint_a.ip, flow->a.ip);
    TEST_ASSERT_EQUAL_UINT16(add_endpoint_a.port, flow->a.port);

    TEST_ASSERT_EQUAL_HEX32(add_endpoint_b.ip, flow->b.ip);
    TEST_ASSERT_EQUAL_UINT16(add_endpoint_b.port, flow->b.port);

    TEST_ASSERT_EQUAL_UINT64(1, flow->packets);
    TEST_ASSERT_EQUAL_UINT64(60, flow->bytes);

    TEST_ASSERT_TRUE(flow_table_destroy(&table));
}

/* Test inserting the first UDP flow into an empty table */
void test_flow_table_add_first_udp(void)
{
    flow_table_t *table = flow_table_create();

    TEST_ASSERT_NOT_NULL(table);

    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_UDP,
                       add_endpoint_a, add_endpoint_b, 80)
    );

    TEST_ASSERT_EQUAL_UINT(1, flow_table_count(table));

    const flow_t *flow = flow_table_get(table, 0);

    TEST_ASSERT_NOT_NULL(flow);

    TEST_ASSERT_EQUAL_UINT8(PROTO_UDP, flow->protocol);

    TEST_ASSERT_EQUAL_HEX32(add_endpoint_a.ip, flow->a.ip);
    TEST_ASSERT_EQUAL_UINT16(add_endpoint_a.port, flow->a.port);

    TEST_ASSERT_EQUAL_HEX32(add_endpoint_b.ip, flow->b.ip);
    TEST_ASSERT_EQUAL_UINT16(add_endpoint_b.port, flow->b.port);

    TEST_ASSERT_EQUAL_UINT64(1, flow->packets);
    TEST_ASSERT_EQUAL_UINT64(80, flow->bytes);

    TEST_ASSERT_TRUE(flow_table_destroy(&table));
}

/* Test adding multiple packets to the same forward flow */
void test_flow_table_add_existing_forward(void)
{
    flow_table_t *table = flow_table_create();

    TEST_ASSERT_NOT_NULL(table);

    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_TCP,
                       add_endpoint_a, add_endpoint_b, 60)
    );

    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_TCP,
                       add_endpoint_a, add_endpoint_b, 100)
    );

    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_TCP,
                       add_endpoint_a, add_endpoint_b, 120)
    );

    /* Three packets should produce only one flow */
    TEST_ASSERT_EQUAL_UINT(1, flow_table_count(table));

    const flow_t *flow = flow_table_get(table, 0);

    TEST_ASSERT_NOT_NULL(flow);

    TEST_ASSERT_EQUAL_UINT64(3, flow->packets);
    TEST_ASSERT_EQUAL_UINT64(280, flow->bytes);

    TEST_ASSERT_TRUE(flow_table_destroy(&table));
}

/* Test aggregating packets traveling in opposite directions */
void test_flow_table_add_existing_reverse(void)
{
    flow_table_t *table = flow_table_create();

    TEST_ASSERT_NOT_NULL(table);

    /* First observed direction */
    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_TCP,
                       add_endpoint_a, add_endpoint_b, 60)
    );

    /* Reverse direction */
    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_TCP,
                       add_endpoint_b, add_endpoint_a, 100)
    );

    TEST_ASSERT_EQUAL_UINT(1, flow_table_count(table));

    const flow_t *flow = flow_table_get(table, 0);

    TEST_ASSERT_NOT_NULL(flow);

    TEST_ASSERT_EQUAL_UINT64(2, flow->packets);
    TEST_ASSERT_EQUAL_UINT64(160, flow->bytes);

    /* The original endpoint direction must be preserved */
    TEST_ASSERT_EQUAL_HEX32(add_endpoint_a.ip, flow->a.ip);
    TEST_ASSERT_EQUAL_UINT16(add_endpoint_a.port, flow->a.port);

    TEST_ASSERT_EQUAL_HEX32(add_endpoint_b.ip, flow->b.ip);
    TEST_ASSERT_EQUAL_UINT16(add_endpoint_b.port, flow->b.port);

    TEST_ASSERT_TRUE(flow_table_destroy(&table));
}

/* Test aggregating UDP packets in both directions */
void test_flow_table_add_udp_bidirectional(void)
{
    flow_table_t *table = flow_table_create();

    TEST_ASSERT_NOT_NULL(table);

    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_UDP,
                       add_endpoint_a, add_endpoint_b, 80)
    );

    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_UDP,
                       add_endpoint_b, add_endpoint_a, 100)
    );

    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_UDP,
                       add_endpoint_a, add_endpoint_b, 120)
    );

    TEST_ASSERT_EQUAL_UINT(1, flow_table_count(table));

    const flow_t *flow = flow_table_get(table, 0);

    TEST_ASSERT_NOT_NULL(flow);

    TEST_ASSERT_EQUAL_UINT8(PROTO_UDP, flow->protocol);
    TEST_ASSERT_EQUAL_UINT64(3, flow->packets);
    TEST_ASSERT_EQUAL_UINT64(300, flow->bytes);

    TEST_ASSERT_TRUE(flow_table_destroy(&table));
}

/* Test inserting another flow when unused capacity exists */
void test_flow_table_add_available_capacity(void)
{
    flow_table_t *table = flow_table_create();

    TEST_ASSERT_NOT_NULL(table);

    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_TCP,
                       add_endpoint_a, add_endpoint_b, 60)
    );

    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_TCP,
                       add_endpoint_a, add_endpoint_c, 100)
    );

    TEST_ASSERT_EQUAL_UINT(2, flow_table_count(table));

    const flow_t *first = flow_table_get(table, 0);
    const flow_t *second = flow_table_get(table, 1);

    TEST_ASSERT_NOT_NULL(first);
    TEST_ASSERT_NOT_NULL(second);

    TEST_ASSERT_EQUAL_UINT16(add_endpoint_b.port, first->b.port);
    TEST_ASSERT_EQUAL_UINT16(add_endpoint_c.port, second->b.port);

    TEST_ASSERT_EQUAL_UINT64(1, first->packets);
    TEST_ASSERT_EQUAL_UINT64(1, second->packets);

    TEST_ASSERT_EQUAL_UINT64(60, first->bytes);
    TEST_ASSERT_EQUAL_UINT64(100, second->bytes);

    TEST_ASSERT_TRUE(flow_table_destroy(&table));
}

/* Test that TCP and UDP flows remain separate */
void test_flow_table_add_different_protocols(void)
{
    flow_table_t *table = flow_table_create();

    TEST_ASSERT_NOT_NULL(table);

    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_TCP,
                       add_endpoint_a, add_endpoint_b, 60)
    );

    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_UDP,
                       add_endpoint_a, add_endpoint_b, 80)
    );

    TEST_ASSERT_EQUAL_UINT(2, flow_table_count(table));

    const flow_t *tcp = flow_table_get(table, 0);
    const flow_t *udp = flow_table_get(table, 1);

    TEST_ASSERT_NOT_NULL(tcp);
    TEST_ASSERT_NOT_NULL(udp);

    TEST_ASSERT_EQUAL_UINT8(PROTO_TCP, tcp->protocol);
    TEST_ASSERT_EQUAL_UINT8(PROTO_UDP, udp->protocol);

    TEST_ASSERT_EQUAL_UINT64(1, tcp->packets);
    TEST_ASSERT_EQUAL_UINT64(1, udp->packets);

    TEST_ASSERT_EQUAL_UINT64(60, tcp->bytes);
    TEST_ASSERT_EQUAL_UINT64(80, udp->bytes);

    TEST_ASSERT_TRUE(flow_table_destroy(&table));
}

/* Test that a different source IP creates a new flow */
void test_flow_table_add_different_source_ip(void)
{
    flow_table_t *table = flow_table_create();

    TEST_ASSERT_NOT_NULL(table);

    endpoint_t src = add_endpoint_a;

    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_TCP,
                       src, add_endpoint_b, 60)
    );

    src.ip = 0xc0a80104;

    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_TCP,
                       src, add_endpoint_b, 80)
    );

    TEST_ASSERT_EQUAL_UINT(2, flow_table_count(table));

    TEST_ASSERT_TRUE(flow_table_destroy(&table));
}


/* Test that a different destination IP creates a new flow */
void test_flow_table_add_different_destination_ip(void)
{
    flow_table_t *table = flow_table_create();

    TEST_ASSERT_NOT_NULL(table);

    endpoint_t dst = add_endpoint_b;

    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_TCP,
                       add_endpoint_a, dst, 60)
    );

    dst.ip = 0xc0a80104;

    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_TCP,
                       add_endpoint_a, dst, 80)
    );

    TEST_ASSERT_EQUAL_UINT(2, flow_table_count(table));

    TEST_ASSERT_TRUE(flow_table_destroy(&table));
}


/* Test that a different source port creates a new flow */
void test_flow_table_add_different_source_port(void)
{
    flow_table_t *table = flow_table_create();

    TEST_ASSERT_NOT_NULL(table);

    endpoint_t src = add_endpoint_a;

    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_TCP,
                       src, add_endpoint_b, 60)
    );

    src.port = 49153;

    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_TCP,
                       src, add_endpoint_b, 80)
    );

    TEST_ASSERT_EQUAL_UINT(2, flow_table_count(table));

    TEST_ASSERT_TRUE(flow_table_destroy(&table));
}


/* Test that a different destination port creates a new flow */
void test_flow_table_add_different_destination_port(void)
{
    flow_table_t *table = flow_table_create();

    TEST_ASSERT_NOT_NULL(table);

    endpoint_t dst = add_endpoint_b;

    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_TCP,
                       add_endpoint_a, dst, 60)
    );

    dst.port = 443;

    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_TCP,
                       add_endpoint_a, dst, 80)
    );

    TEST_ASSERT_EQUAL_UINT(2, flow_table_count(table));

    TEST_ASSERT_TRUE(flow_table_destroy(&table));
}

/* Test finding a matching flow after skipping earlier entries */
void test_flow_table_add_match_later_entry(void)
{
    flow_table_t *table = flow_table_create();

    TEST_ASSERT_NOT_NULL(table);

    /* Insert the first flow */
    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_TCP,
                       add_endpoint_a, add_endpoint_b, 60)
    );

    /* Insert the second flow */
    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_TCP,
                       add_endpoint_a, add_endpoint_c, 80)
    );

    /* Update the second flow using a reverse-direction packet */
    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_TCP,
                       add_endpoint_c, add_endpoint_a, 100)
    );

    TEST_ASSERT_EQUAL_UINT(2, flow_table_count(table));

    const flow_t *first = flow_table_get(table, 0);
    const flow_t *second = flow_table_get(table, 1);

    TEST_ASSERT_NOT_NULL(first);
    TEST_ASSERT_NOT_NULL(second);

    /* The first flow must remain unchanged */
    TEST_ASSERT_EQUAL_UINT64(1, first->packets);
    TEST_ASSERT_EQUAL_UINT64(60, first->bytes);

    /* Only the second flow should be updated */
    TEST_ASSERT_EQUAL_UINT64(2, second->packets);
    TEST_ASSERT_EQUAL_UINT64(180, second->bytes);

    TEST_ASSERT_TRUE(flow_table_destroy(&table));
}

/* Test filling the initially allocated four entries */
void test_flow_table_add_fill_initial_capacity(void)
{
    flow_table_t *table = flow_table_create();

    TEST_ASSERT_NOT_NULL(table);

    endpoint_t dst = add_endpoint_b;

    for (uint16_t i = 0; i < 4; i++) {
        dst.port = (uint16_t)(80 + i);

        TEST_ASSERT_TRUE(
            flow_table_add(table, PROTO_TCP,
                           add_endpoint_a, dst, 60)
        );

        TEST_ASSERT_EQUAL_UINT(
            (unsigned int)i + 1,
            flow_table_count(table)
        );
    }

    TEST_ASSERT_EQUAL_UINT(4, flow_table_count(table));

    TEST_ASSERT_TRUE(flow_table_destroy(&table));
}

/* Test expanding the internal array from four to eight entries */
void test_flow_table_add_capacity_growth(void)
{
    flow_table_t *table = flow_table_create();

    TEST_ASSERT_NOT_NULL(table);

    endpoint_t dst = add_endpoint_b;

    /* Insert five distinct flows */
    for (uint16_t i = 0; i < 5; i++) {
        dst.port = (uint16_t)(80 + i);

        TEST_ASSERT_TRUE(
            flow_table_add(table, PROTO_TCP,
                           add_endpoint_a, dst,
                           (uint32_t)(60 + i))
        );
    }

    TEST_ASSERT_EQUAL_UINT(5, flow_table_count(table));

    /* Verify that all entries survived reallocation */
    for (size_t i = 0; i < 5; i++) {
        const flow_t *flow = flow_table_get(table, i);

        TEST_ASSERT_NOT_NULL(flow);

        TEST_ASSERT_EQUAL_UINT8(PROTO_TCP, flow->protocol);

        TEST_ASSERT_EQUAL_HEX32(add_endpoint_a.ip, flow->a.ip);
        TEST_ASSERT_EQUAL_UINT16(add_endpoint_a.port, flow->a.port);

        TEST_ASSERT_EQUAL_HEX32(add_endpoint_b.ip, flow->b.ip);
        TEST_ASSERT_EQUAL_UINT16(
            (uint16_t)(80 + i), flow->b.port
        );

        TEST_ASSERT_EQUAL_UINT64(1, flow->packets);
        TEST_ASSERT_EQUAL_UINT64(
            (uint64_t)(60 + i), flow->bytes
        );
    }

    TEST_ASSERT_TRUE(flow_table_destroy(&table));
}

/* Test multiple expansions of the internal flow array */
void test_flow_table_add_multiple_expansions(void)
{
    flow_table_t *table = flow_table_create();

    TEST_ASSERT_NOT_NULL(table);

    endpoint_t dst = add_endpoint_b;

    /* Insert enough flows to trigger several reallocations */
    for (uint16_t i = 0; i < 65; i++) {
        dst.port = (uint16_t)(80 + i);

        TEST_ASSERT_TRUE(
            flow_table_add(table, PROTO_TCP,
                           add_endpoint_a, dst,
                           (uint32_t)(100 + i))
        );

        TEST_ASSERT_EQUAL_UINT(
            (unsigned int)i + 1,
            flow_table_count(table)
        );
    }

    TEST_ASSERT_EQUAL_UINT(65, flow_table_count(table));

    /* Verify that every previously inserted entry was preserved */
    for (size_t i = 0; i < 65; i++) {
        const flow_t *flow = flow_table_get(table, i);

        TEST_ASSERT_NOT_NULL(flow);

        TEST_ASSERT_EQUAL_UINT16(
            (uint16_t)(80 + i), flow->b.port
        );

        TEST_ASSERT_EQUAL_UINT64(1, flow->packets);

        TEST_ASSERT_EQUAL_UINT64(
            (uint64_t)(100 + i), flow->bytes
        );
    }

    TEST_ASSERT_NULL(flow_table_get(table, 65));

    TEST_ASSERT_TRUE(flow_table_destroy(&table));
}

/* Test updating an existing flow when all entries are occupied */
void test_flow_table_add_update_full_table(void)
{
    flow_table_t *table = flow_table_create();

    TEST_ASSERT_NOT_NULL(table);

    endpoint_t dst = add_endpoint_b;

    /* Fill the initial capacity */
    for (uint16_t i = 0; i < 4; i++) {
        dst.port = (uint16_t)(80 + i);

        TEST_ASSERT_TRUE(
            flow_table_add(table, PROTO_TCP,
                           add_endpoint_a, dst, 60)
        );
    }

    TEST_ASSERT_EQUAL_UINT(4, flow_table_count(table));

    /* Update the first existing flow */
    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_TCP,
                       add_endpoint_b, add_endpoint_a, 100)
    );

    /* No additional flow should be created */
    TEST_ASSERT_EQUAL_UINT(4, flow_table_count(table));

    const flow_t *flow = flow_table_get(table, 0);

    TEST_ASSERT_NOT_NULL(flow);

    TEST_ASSERT_EQUAL_UINT64(2, flow->packets);
    TEST_ASSERT_EQUAL_UINT64(160, flow->bytes);

    TEST_ASSERT_TRUE(flow_table_destroy(&table));
}

/* Test that updating a flow does not change its position */
void test_flow_table_add_preserve_order(void)
{
    flow_table_t *table = flow_table_create();

    TEST_ASSERT_NOT_NULL(table);

    endpoint_t dst1 = { .ip = 0xc0a80102, .port = 443 };
    endpoint_t dst2 = { .ip = 0xc0a80102, .port = 80 };
    endpoint_t dst3 = { .ip = 0xc0a80102, .port = 53 };

    /* Insert flows in deliberately unsorted order */
    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_TCP,
                       add_endpoint_a, dst1, 60)
    );

    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_TCP,
                       add_endpoint_a, dst2, 80)
    );

    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_UDP,
                       add_endpoint_a, dst3, 100)
    );

    /* Update the second flow */
    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_TCP,
                       dst2, add_endpoint_a, 120)
    );

    TEST_ASSERT_EQUAL_UINT(3, flow_table_count(table));

    const flow_t *first = flow_table_get(table, 0);
    const flow_t *second = flow_table_get(table, 1);
    const flow_t *third = flow_table_get(table, 2);

    TEST_ASSERT_NOT_NULL(first);
    TEST_ASSERT_NOT_NULL(second);
    TEST_ASSERT_NOT_NULL(third);

    TEST_ASSERT_EQUAL_UINT16(443, first->b.port);
    TEST_ASSERT_EQUAL_UINT16(80, second->b.port);
    TEST_ASSERT_EQUAL_UINT16(53, third->b.port);

    TEST_ASSERT_EQUAL_UINT64(1, first->packets);
    TEST_ASSERT_EQUAL_UINT64(2, second->packets);
    TEST_ASSERT_EQUAL_UINT64(1, third->packets);

    TEST_ASSERT_EQUAL_UINT64(60, first->bytes);
    TEST_ASSERT_EQUAL_UINT64(200, second->bytes);
    TEST_ASSERT_EQUAL_UINT64(100, third->bytes);

    TEST_ASSERT_TRUE(flow_table_destroy(&table));
}

/* Test inserting a flow with an original frame length of zero */
void test_flow_table_add_zero_length(void)
{
    flow_table_t *table = flow_table_create();

    TEST_ASSERT_NOT_NULL(table);

    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_TCP,
                       add_endpoint_a, add_endpoint_b, 0)
    );

    const flow_t *flow = flow_table_get(table, 0);

    TEST_ASSERT_NOT_NULL(flow);

    TEST_ASSERT_EQUAL_UINT64(1, flow->packets);
    TEST_ASSERT_EQUAL_UINT64(0, flow->bytes);

    TEST_ASSERT_TRUE(flow_table_destroy(&table));
}


/* Test updating an existing flow with a zero-length packet */
void test_flow_table_add_zero_length_update(void)
{
    flow_table_t *table = flow_table_create();

    TEST_ASSERT_NOT_NULL(table);

    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_TCP,
                       add_endpoint_a, add_endpoint_b, 60)
    );

    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_TCP,
                       add_endpoint_a, add_endpoint_b, 0)
    );

    const flow_t *flow = flow_table_get(table, 0);

    TEST_ASSERT_NOT_NULL(flow);

    TEST_ASSERT_EQUAL_UINT64(2, flow->packets);
    TEST_ASSERT_EQUAL_UINT64(60, flow->bytes);

    TEST_ASSERT_TRUE(flow_table_destroy(&table));
}

/* Test inserting a packet with the maximum uint32_t length */
void test_flow_table_add_max_length(void)
{
    flow_table_t *table = flow_table_create();

    TEST_ASSERT_NOT_NULL(table);

    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_TCP,
                       add_endpoint_a, add_endpoint_b,
                       UINT32_MAX)
    );

    const flow_t *flow = flow_table_get(table, 0);

    TEST_ASSERT_NOT_NULL(flow);

    TEST_ASSERT_EQUAL_UINT64(1, flow->packets);
    TEST_ASSERT_EQUAL_UINT64(
        (uint64_t)UINT32_MAX, flow->bytes
    );

    TEST_ASSERT_TRUE(flow_table_destroy(&table));
}

/* Test that byte counters support values exceeding UINT32_MAX */
void test_flow_table_add_bytes_exceed_uint32(void)
{
    flow_table_t *table = flow_table_create();

    TEST_ASSERT_NOT_NULL(table);

    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_TCP,
                       add_endpoint_a, add_endpoint_b,
                       UINT32_MAX)
    );

    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_TCP,
                       add_endpoint_b, add_endpoint_a, 1)
    );

    const flow_t *flow = flow_table_get(table, 0);

    TEST_ASSERT_NOT_NULL(flow);

    TEST_ASSERT_EQUAL_UINT64(2, flow->packets);

    TEST_ASSERT_EQUAL_UINT64(
        (uint64_t)UINT32_MAX + 1, flow->bytes
    );

    TEST_ASSERT_TRUE(flow_table_destroy(&table));
}

/* Test minimum and maximum IPv4 address and port values */
void test_flow_table_add_endpoint_boundaries(void)
{
    flow_table_t *table = flow_table_create();

    TEST_ASSERT_NOT_NULL(table);

    endpoint_t src = {
        .ip = 0,
        .port = 0
    };

    endpoint_t dst = {
        .ip = UINT32_MAX,
        .port = UINT16_MAX
    };

    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_UDP, src, dst, 60)
    );

    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_UDP, dst, src, 80)
    );

    TEST_ASSERT_EQUAL_UINT(1, flow_table_count(table));

    const flow_t *flow = flow_table_get(table, 0);

    TEST_ASSERT_NOT_NULL(flow);

    TEST_ASSERT_EQUAL_HEX32(0, flow->a.ip);
    TEST_ASSERT_EQUAL_UINT16(0, flow->a.port);

    TEST_ASSERT_EQUAL_HEX32(UINT32_MAX, flow->b.ip);
    TEST_ASSERT_EQUAL_UINT16(UINT16_MAX, flow->b.port);

    TEST_ASSERT_EQUAL_UINT64(2, flow->packets);
    TEST_ASSERT_EQUAL_UINT64(140, flow->bytes);

    TEST_ASSERT_TRUE(flow_table_destroy(&table));
}

/* Test a flow containing identical source and destination endpoints */
void test_flow_table_add_identical_endpoints(void)
{
    flow_table_t *table = flow_table_create();

    TEST_ASSERT_NOT_NULL(table);

    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_TCP,
                       add_endpoint_a, add_endpoint_a, 60)
    );

    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_TCP,
                       add_endpoint_a, add_endpoint_a, 80)
    );

    TEST_ASSERT_EQUAL_UINT(1, flow_table_count(table));

    const flow_t *flow = flow_table_get(table, 0);

    TEST_ASSERT_NOT_NULL(flow);

    TEST_ASSERT_TRUE(endpoint_equal(flow->a, flow->b));

    TEST_ASSERT_EQUAL_UINT64(2, flow->packets);
    TEST_ASSERT_EQUAL_UINT64(140, flow->bytes);

    TEST_ASSERT_TRUE(flow_table_destroy(&table));
}

/* Test rejection when the packet counter would overflow */
void test_flow_table_add_packet_overflow(void)
{
    flow_table_t *table = flow_table_create();

    TEST_ASSERT_NOT_NULL(table);

    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_TCP,
                       add_endpoint_a, add_endpoint_b, 60)
    );

    const flow_t *stored = flow_table_get(table, 0);

    TEST_ASSERT_NOT_NULL(stored);

    /* Controlled modification for overflow testing only */
    flow_t *flow = (flow_t *)stored;

    flow->packets = UINT64_MAX;

    /* Incrementing the packet counter must fail */
    TEST_ASSERT_FALSE(
        flow_table_add(table, PROTO_TCP,
                       add_endpoint_a, add_endpoint_b, 100)
    );

    TEST_ASSERT_EQUAL_UINT(1, flow_table_count(table));

    TEST_ASSERT_EQUAL_UINT64(UINT64_MAX, flow->packets);

    /* Neither counter should change on failure */
    TEST_ASSERT_EQUAL_UINT64(60, flow->bytes);

    TEST_ASSERT_TRUE(flow_table_destroy(&table));
}

/* Test successfully incrementing the packet counter to UINT64_MAX */
void test_flow_table_add_packet_counter_boundary(void)
{
    flow_table_t *table = flow_table_create();

    TEST_ASSERT_NOT_NULL(table);

    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_TCP,
                       add_endpoint_a, add_endpoint_b, 60)
    );

    const flow_t *stored = flow_table_get(table, 0);

    TEST_ASSERT_NOT_NULL(stored);

    flow_t *flow = (flow_t *)stored;

    flow->packets = UINT64_MAX - 1;

    /* Incrementing to UINT64_MAX is valid */
    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_TCP,
                       add_endpoint_a, add_endpoint_b, 100)
    );

    TEST_ASSERT_EQUAL_UINT64(UINT64_MAX, flow->packets);
    TEST_ASSERT_EQUAL_UINT64(160, flow->bytes);

    /* Another increment must fail */
    TEST_ASSERT_FALSE(
        flow_table_add(table, PROTO_TCP,
                       add_endpoint_a, add_endpoint_b, 100)
    );

    TEST_ASSERT_EQUAL_UINT64(UINT64_MAX, flow->packets);
    TEST_ASSERT_EQUAL_UINT64(160, flow->bytes);

    TEST_ASSERT_EQUAL_UINT(1, flow_table_count(table));

    TEST_ASSERT_TRUE(flow_table_destroy(&table));
}

/* Test rejection when adding the frame length would overflow */
void test_flow_table_add_byte_overflow(void)
{
    flow_table_t *table = flow_table_create();

    TEST_ASSERT_NOT_NULL(table);

    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_TCP,
                       add_endpoint_a, add_endpoint_b, 60)
    );

    const flow_t *stored = flow_table_get(table, 0);

    TEST_ASSERT_NOT_NULL(stored);

    flow_t *flow = (flow_t *)stored;

    flow->bytes = UINT64_MAX - 10;

    /* Adding eleven bytes would exceed UINT64_MAX */
    TEST_ASSERT_FALSE(
        flow_table_add(table, PROTO_TCP,
                       add_endpoint_a, add_endpoint_b, 11)
    );

    TEST_ASSERT_EQUAL_UINT(1, flow_table_count(table));

    /* Both counters must remain unchanged */
    TEST_ASSERT_EQUAL_UINT64(1, flow->packets);
    TEST_ASSERT_EQUAL_UINT64(UINT64_MAX - 10, flow->bytes);

    TEST_ASSERT_TRUE(flow_table_destroy(&table));
}

/* Test successfully increasing the byte counter to UINT64_MAX */
void test_flow_table_add_byte_counter_boundary(void)
{
    flow_table_t *table = flow_table_create();

    TEST_ASSERT_NOT_NULL(table);

    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_TCP,
                       add_endpoint_a, add_endpoint_b, 60)
    );

    const flow_t *stored = flow_table_get(table, 0);

    TEST_ASSERT_NOT_NULL(stored);

    flow_t *flow = (flow_t *)stored;

    flow->bytes = UINT64_MAX - 10;

    /* Adding exactly ten bytes must succeed */
    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_TCP,
                       add_endpoint_a, add_endpoint_b, 10)
    );

    TEST_ASSERT_EQUAL_UINT64(2, flow->packets);
    TEST_ASSERT_EQUAL_UINT64(UINT64_MAX, flow->bytes);

    /* Adding another byte must fail */
    TEST_ASSERT_FALSE(
        flow_table_add(table, PROTO_TCP,
                       add_endpoint_a, add_endpoint_b, 1)
    );

    TEST_ASSERT_EQUAL_UINT64(2, flow->packets);
    TEST_ASSERT_EQUAL_UINT64(UINT64_MAX, flow->bytes);

    TEST_ASSERT_TRUE(flow_table_destroy(&table));
}

/* Test updating a flow at maximum bytes with a zero-length packet */
void test_flow_table_add_max_bytes_zero_length(void)
{
    flow_table_t *table = flow_table_create();

    TEST_ASSERT_NOT_NULL(table);

    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_TCP,
                       add_endpoint_a, add_endpoint_b, 60)
    );

    const flow_t *stored = flow_table_get(table, 0);

    TEST_ASSERT_NOT_NULL(stored);

    flow_t *flow = (flow_t *)stored;

    flow->bytes = UINT64_MAX;

    /* Adding zero bytes cannot cause byte counter overflow */
    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_TCP,
                       add_endpoint_a, add_endpoint_b, 0)
    );

    TEST_ASSERT_EQUAL_UINT64(2, flow->packets);
    TEST_ASSERT_EQUAL_UINT64(UINT64_MAX, flow->bytes);

    TEST_ASSERT_TRUE(flow_table_destroy(&table));
}

/* Test that inserting into one table does not modify another */
void test_flow_table_add_independent_tables(void)
{
    flow_table_t *table1 = flow_table_create();
    flow_table_t *table2 = flow_table_create();

    TEST_ASSERT_NOT_NULL(table1);
    TEST_ASSERT_NOT_NULL(table2);

    TEST_ASSERT_TRUE(
        flow_table_add(table1, PROTO_TCP,
                       add_endpoint_a, add_endpoint_b, 60)
    );

    TEST_ASSERT_EQUAL_UINT(1, flow_table_count(table1));
    TEST_ASSERT_EQUAL_UINT(0, flow_table_count(table2));

    TEST_ASSERT_TRUE(
        flow_table_add(table2, PROTO_TCP,
                       add_endpoint_a, add_endpoint_b, 100)
    );

    const flow_t *first = flow_table_get(table1, 0);
    const flow_t *second = flow_table_get(table2, 0);

    TEST_ASSERT_NOT_NULL(first);
    TEST_ASSERT_NOT_NULL(second);

    TEST_ASSERT_EQUAL_UINT64(60, first->bytes);
    TEST_ASSERT_EQUAL_UINT64(100, second->bytes);

    TEST_ASSERT_TRUE(flow_table_destroy(&table1));

    TEST_ASSERT_EQUAL_UINT(1, flow_table_count(table2));

    TEST_ASSERT_TRUE(flow_table_destroy(&table2));
}

void test_flow_table_next_capacity_null_output(void)
{
    TEST_ASSERT_FALSE(
        flow_table_next_capacity(4, NULL)
    );
}

void test_flow_table_next_capacity_initial(void)
{
    size_t new_capacity = 0;

    TEST_ASSERT_TRUE(
        flow_table_next_capacity(0, &new_capacity)
    );

    TEST_ASSERT_EQUAL_UINT(4, new_capacity);
}

void test_flow_table_next_capacity_double(void)
{
    size_t new_capacity = 0;

    TEST_ASSERT_TRUE(
        flow_table_next_capacity(4, &new_capacity)
    );

    TEST_ASSERT_EQUAL_UINT(8, new_capacity);
}

void test_flow_table_next_capacity_doubling_overflow(void)
{
    size_t capacity = SIZE_MAX / 2 + 1;
    size_t new_capacity = 0;

    TEST_ASSERT_FALSE(
        flow_table_next_capacity(capacity, &new_capacity)
    );

    TEST_ASSERT_EQUAL_UINT(0, new_capacity);
}

void test_flow_table_next_capacity_allocation_overflow(void)
{
    size_t capacity = SIZE_MAX / sizeof(flow_t);
    size_t new_capacity = 0;

    TEST_ASSERT_FALSE(
        flow_table_next_capacity(capacity, &new_capacity)
    );

    TEST_ASSERT_EQUAL_UINT(0, new_capacity);
}

void test_flow_table_next_capacity_max_safe(void)
{
    size_t capacity = (SIZE_MAX / sizeof(flow_t)) / 2;
    size_t new_capacity = 0;

    TEST_ASSERT_TRUE(
        flow_table_next_capacity(capacity, &new_capacity)
    );

    TEST_ASSERT_TRUE(new_capacity == capacity * 2);
}

void test_flow_table_next_capacity_above_safe_limit(void)
{
    size_t capacity =
        (SIZE_MAX / sizeof(flow_t)) / 2 + 1;

    size_t new_capacity = 0;

    TEST_ASSERT_FALSE(
        flow_table_next_capacity(capacity, &new_capacity)
    );
}

void test_flow_table_next_capacity_preserve_output(void)
{
    size_t new_capacity = 123;

    /* Capacity doubling overflow */
    TEST_ASSERT_FALSE(
        flow_table_next_capacity(SIZE_MAX, &new_capacity)
    );

    TEST_ASSERT_EQUAL_UINT(123, new_capacity);

    /* Allocation size overflow */
    TEST_ASSERT_FALSE(
        flow_table_next_capacity(
            SIZE_MAX / sizeof(flow_t),
            &new_capacity)
    );

    TEST_ASSERT_EQUAL_UINT(123, new_capacity);
}


static const endpoint_t print_endpoint_a = {
    .ip = 0xc0a80101,
    .port = 49152
};

static const endpoint_t print_endpoint_b = {
    .ip = 0xc0a80102,
    .port = 80
};

static const endpoint_t print_endpoint_c = {
    .ip = 0xc0a80103,
    .port = 53
};

static void assert_flow_print_output(FILE *out,
                                     const char *expected)
{
    char buffer[1024];

    /* Flush buffered output */
    TEST_ASSERT_EQUAL_INT(0, fflush(out));

    /* Return to the beginning of the file */
    rewind(out);

    /* Read the printed output */
    size_t bytes_read = fread(buffer, 1,
                              sizeof(buffer) - 1, out);

    /* Check for read errors */
    TEST_ASSERT_EQUAL_INT(0, ferror(out));

    /* Null-terminate the captured output */
    buffer[bytes_read] = '\0';

    /* Verify the exact output length and contents */
    TEST_ASSERT_TRUE(strlen(expected) == bytes_read);
    TEST_ASSERT_EQUAL_STRING(expected, buffer);

    /* Ensure there is no additional output */
    TEST_ASSERT_EQUAL_INT(EOF, fgetc(out));
}

/* Test printing a NULL flow table */
void test_flow_table_print_null_table(void)
{
    FILE *out = tmpfile();

    TEST_ASSERT_NOT_NULL(out);

    TEST_ASSERT_FALSE(flow_table_print(NULL, out));

    assert_flow_print_output(out, "");

    TEST_ASSERT_EQUAL_INT(0, fclose(out));
}


/* Test printing to a NULL output stream */
void test_flow_table_print_null_output(void)
{
    flow_table_t *table = flow_table_create();

    TEST_ASSERT_NOT_NULL(table);

    TEST_ASSERT_FALSE(flow_table_print(table, NULL));

    TEST_ASSERT_TRUE(flow_table_destroy(&table));
}


/* Test both arguments being NULL */
void test_flow_table_print_both_null(void)
{
    TEST_ASSERT_FALSE(flow_table_print(NULL, NULL));
}

/* Test printing an empty flow table */
void test_flow_table_print_empty(void)
{
    flow_table_t *table = flow_table_create();
    FILE *out = tmpfile();

    TEST_ASSERT_NOT_NULL(table);
    TEST_ASSERT_NOT_NULL(out);

    TEST_ASSERT_TRUE(flow_table_print(table, out));

    /* An empty table should produce no output */
    assert_flow_print_output(out, "");

    TEST_ASSERT_EQUAL_INT(0, fclose(out));
    TEST_ASSERT_TRUE(flow_table_destroy(&table));
}

/* Test printing a single TCP flow */
void test_flow_table_print_single_tcp(void)
{
    flow_table_t *table = flow_table_create();
    FILE *out = tmpfile();

    TEST_ASSERT_NOT_NULL(table);
    TEST_ASSERT_NOT_NULL(out);

    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_TCP,
                       print_endpoint_a,
                       print_endpoint_b, 60)
    );

    TEST_ASSERT_TRUE(flow_table_print(table, out));

    assert_flow_print_output(
        out,
        "TCP 192.168.1.1:49152 <> 192.168.1.2:80 "
        "packets=1 bytes=60\n"
    );

    TEST_ASSERT_EQUAL_INT(0, fclose(out));
    TEST_ASSERT_TRUE(flow_table_destroy(&table));
}

/* Test printing a single UDP flow */
void test_flow_table_print_single_udp(void)
{
    flow_table_t *table = flow_table_create();
    FILE *out = tmpfile();

    TEST_ASSERT_NOT_NULL(table);
    TEST_ASSERT_NOT_NULL(out);

    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_UDP,
                       print_endpoint_a,
                       print_endpoint_c, 80)
    );

    TEST_ASSERT_TRUE(flow_table_print(table, out));

    assert_flow_print_output(
        out,
        "UDP 192.168.1.1:49152 <> 192.168.1.3:53 "
        "packets=1 bytes=80\n"
    );

    TEST_ASSERT_EQUAL_INT(0, fclose(out));
    TEST_ASSERT_TRUE(flow_table_destroy(&table));
}

/* Test printing multiple distinct TCP flows */
void test_flow_table_print_multiple_tcp(void)
{
    flow_table_t *table = flow_table_create();
    FILE *out = tmpfile();

    TEST_ASSERT_NOT_NULL(table);
    TEST_ASSERT_NOT_NULL(out);

    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_TCP,
                       print_endpoint_a,
                       print_endpoint_b, 60)
    );

    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_TCP,
                       print_endpoint_a,
                       print_endpoint_c, 100)
    );

    TEST_ASSERT_TRUE(flow_table_print(table, out));

    assert_flow_print_output(
        out,
        "TCP 192.168.1.1:49152 <> 192.168.1.2:80 "
        "packets=1 bytes=60\n"
        "TCP 192.168.1.1:49152 <> 192.168.1.3:53 "
        "packets=1 bytes=100\n"
    );

    TEST_ASSERT_EQUAL_INT(0, fclose(out));
    TEST_ASSERT_TRUE(flow_table_destroy(&table));
}

/* Test printing multiple distinct UDP flows */
void test_flow_table_print_multiple_udp(void)
{
    flow_table_t *table = flow_table_create();
    FILE *out = tmpfile();

    TEST_ASSERT_NOT_NULL(table);
    TEST_ASSERT_NOT_NULL(out);

    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_UDP,
                       print_endpoint_a,
                       print_endpoint_b, 80)
    );

    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_UDP,
                       print_endpoint_a,
                       print_endpoint_c, 120)
    );

    TEST_ASSERT_TRUE(flow_table_print(table, out));

    assert_flow_print_output(
        out,
        "UDP 192.168.1.1:49152 <> 192.168.1.2:80 "
        "packets=1 bytes=80\n"
        "UDP 192.168.1.1:49152 <> 192.168.1.3:53 "
        "packets=1 bytes=120\n"
    );

    TEST_ASSERT_EQUAL_INT(0, fclose(out));
    TEST_ASSERT_TRUE(flow_table_destroy(&table));
}

/* Test printing a table containing TCP and UDP flows */
void test_flow_table_print_mixed_protocols(void)
{
    flow_table_t *table = flow_table_create();
    FILE *out = tmpfile();

    TEST_ASSERT_NOT_NULL(table);
    TEST_ASSERT_NOT_NULL(out);

    /* Identical endpoints but different protocols */
    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_TCP,
                       print_endpoint_a,
                       print_endpoint_b, 60)
    );

    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_UDP,
                       print_endpoint_a,
                       print_endpoint_b, 80)
    );

    TEST_ASSERT_TRUE(flow_table_print(table, out));

    assert_flow_print_output(
        out,
        "TCP 192.168.1.1:49152 <> 192.168.1.2:80 "
        "packets=1 bytes=60\n"
        "UDP 192.168.1.1:49152 <> 192.168.1.2:80 "
        "packets=1 bytes=80\n"
    );

    TEST_ASSERT_EQUAL_INT(0, fclose(out));
    TEST_ASSERT_TRUE(flow_table_destroy(&table));
}

/* Test printing aggregated packet and byte counts */
void test_flow_table_print_aggregated_counters(void)
{
    flow_table_t *table = flow_table_create();
    FILE *out = tmpfile();

    TEST_ASSERT_NOT_NULL(table);
    TEST_ASSERT_NOT_NULL(out);

    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_TCP,
                       print_endpoint_a,
                       print_endpoint_b, 60)
    );

    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_TCP,
                       print_endpoint_a,
                       print_endpoint_b, 100)
    );

    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_TCP,
                       print_endpoint_a,
                       print_endpoint_b, 120)
    );

    TEST_ASSERT_TRUE(flow_table_print(table, out));

    assert_flow_print_output(
        out,
        "TCP 192.168.1.1:49152 <> 192.168.1.2:80 "
        "packets=3 bytes=280\n"
    );

    TEST_ASSERT_EQUAL_INT(0, fclose(out));
    TEST_ASSERT_TRUE(flow_table_destroy(&table));
}

/* Test printing an aggregated bidirectional TCP flow */
void test_flow_table_print_bidirectional_tcp(void)
{
    flow_table_t *table = flow_table_create();
    FILE *out = tmpfile();

    TEST_ASSERT_NOT_NULL(table);
    TEST_ASSERT_NOT_NULL(out);

    /* Forward-direction packet */
    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_TCP,
                       print_endpoint_a,
                       print_endpoint_b, 60)
    );

    /* Reverse-direction packet */
    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_TCP,
                       print_endpoint_b,
                       print_endpoint_a, 100)
    );

    TEST_ASSERT_TRUE(flow_table_print(table, out));

    assert_flow_print_output(
        out,
        "TCP 192.168.1.1:49152 <> 192.168.1.2:80 "
        "packets=2 bytes=160\n"
    );

    TEST_ASSERT_EQUAL_INT(0, fclose(out));
    TEST_ASSERT_TRUE(flow_table_destroy(&table));
}

/* Test printing an aggregated bidirectional UDP flow */
void test_flow_table_print_bidirectional_udp(void)
{
    flow_table_t *table = flow_table_create();
    FILE *out = tmpfile();

    TEST_ASSERT_NOT_NULL(table);
    TEST_ASSERT_NOT_NULL(out);

    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_UDP,
                       print_endpoint_a,
                       print_endpoint_c, 80)
    );

    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_UDP,
                       print_endpoint_c,
                       print_endpoint_a, 100)
    );

    TEST_ASSERT_TRUE(flow_table_print(table, out));

    assert_flow_print_output(
        out,
        "UDP 192.168.1.1:49152 <> 192.168.1.3:53 "
        "packets=2 bytes=180\n"
    );

    TEST_ASSERT_EQUAL_INT(0, fclose(out));
    TEST_ASSERT_TRUE(flow_table_destroy(&table));
}

/* Test that endpoints are printed in first-observed direction */
void test_flow_table_print_original_direction(void)
{
    flow_table_t *table = flow_table_create();
    FILE *out = tmpfile();

    TEST_ASSERT_NOT_NULL(table);
    TEST_ASSERT_NOT_NULL(out);

    /* Observe the server-to-client direction first */
    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_TCP,
                       print_endpoint_b,
                       print_endpoint_a, 60)
    );

    /* Observe the client-to-server direction second */
    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_TCP,
                       print_endpoint_a,
                       print_endpoint_b, 100)
    );

    TEST_ASSERT_TRUE(flow_table_print(table, out));

    assert_flow_print_output(
        out,
        "TCP 192.168.1.2:80 <> 192.168.1.1:49152 "
        "packets=2 bytes=160\n"
    );

    TEST_ASSERT_EQUAL_INT(0, fclose(out));
    TEST_ASSERT_TRUE(flow_table_destroy(&table));
}

/* Test printing flows in first-observed order */
void test_flow_table_print_preserve_order(void)
{
    flow_table_t *table = flow_table_create();
    FILE *out = tmpfile();

    TEST_ASSERT_NOT_NULL(table);
    TEST_ASSERT_NOT_NULL(out);

    endpoint_t dst1 = { .ip = 0xc0a80102, .port = 443 };
    endpoint_t dst2 = { .ip = 0xc0a80102, .port = 80 };
    endpoint_t dst3 = { .ip = 0xc0a80102, .port = 53 };

    /* Insert flows in deliberately unsorted order */
    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_UDP,
                       print_endpoint_a, dst1, 60)
    );

    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_TCP,
                       print_endpoint_a, dst2, 80)
    );

    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_UDP,
                       print_endpoint_a, dst3, 100)
    );

    /* Update the second flow */
    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_TCP,
                       dst2, print_endpoint_a, 120)
    );

    TEST_ASSERT_TRUE(flow_table_print(table, out));

    assert_flow_print_output(
        out,
        "UDP 192.168.1.1:49152 <> 192.168.1.2:443 "
        "packets=1 bytes=60\n"
        "TCP 192.168.1.1:49152 <> 192.168.1.2:80 "
        "packets=2 bytes=200\n"
        "UDP 192.168.1.1:49152 <> 192.168.1.2:53 "
        "packets=1 bytes=100\n"
    );

    TEST_ASSERT_EQUAL_INT(0, fclose(out));
    TEST_ASSERT_TRUE(flow_table_destroy(&table));
}

/* Test printing minimum IPv4 address and port values */
void test_flow_table_print_min_endpoint(void)
{
    flow_table_t *table = flow_table_create();
    FILE *out = tmpfile();

    TEST_ASSERT_NOT_NULL(table);
    TEST_ASSERT_NOT_NULL(out);

    endpoint_t endpoint = {
        .ip = 0,
        .port = 0
    };

    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_TCP,
                       endpoint, endpoint, 60)
    );

    TEST_ASSERT_TRUE(flow_table_print(table, out));

    assert_flow_print_output(
        out,
        "TCP 0.0.0.0:0 <> 0.0.0.0:0 "
        "packets=1 bytes=60\n"
    );

    TEST_ASSERT_EQUAL_INT(0, fclose(out));
    TEST_ASSERT_TRUE(flow_table_destroy(&table));
}

/* Test printing maximum IPv4 address and port values */
void test_flow_table_print_max_endpoint(void)
{
    flow_table_t *table = flow_table_create();
    FILE *out = tmpfile();

    TEST_ASSERT_NOT_NULL(table);
    TEST_ASSERT_NOT_NULL(out);

    endpoint_t endpoint = {
        .ip = UINT32_MAX,
        .port = UINT16_MAX
    };

    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_UDP,
                       endpoint, endpoint, 80)
    );

    TEST_ASSERT_TRUE(flow_table_print(table, out));

    assert_flow_print_output(
        out,
        "UDP 255.255.255.255:65535 <> 255.255.255.255:65535 "
        "packets=1 bytes=80\n"
    );

    TEST_ASSERT_EQUAL_INT(0, fclose(out));
    TEST_ASSERT_TRUE(flow_table_destroy(&table));
}

/* Test printing a flow with a byte count of zero */
void test_flow_table_print_zero_bytes(void)
{
    flow_table_t *table = flow_table_create();
    FILE *out = tmpfile();

    TEST_ASSERT_NOT_NULL(table);
    TEST_ASSERT_NOT_NULL(out);

    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_TCP,
                       print_endpoint_a,
                       print_endpoint_b, 0)
    );

    TEST_ASSERT_TRUE(flow_table_print(table, out));

    assert_flow_print_output(
        out,
        "TCP 192.168.1.1:49152 <> 192.168.1.2:80 "
        "packets=1 bytes=0\n"
    );

    TEST_ASSERT_EQUAL_INT(0, fclose(out));
    TEST_ASSERT_TRUE(flow_table_destroy(&table));
}

/* Test printing byte counts larger than UINT32_MAX */
void test_flow_table_print_large_byte_count(void)
{
    flow_table_t *table = flow_table_create();
    FILE *out = tmpfile();

    TEST_ASSERT_NOT_NULL(table);
    TEST_ASSERT_NOT_NULL(out);

    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_TCP,
                       print_endpoint_a,
                       print_endpoint_b, UINT32_MAX)
    );

    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_TCP,
                       print_endpoint_b,
                       print_endpoint_a, 1)
    );

    TEST_ASSERT_TRUE(flow_table_print(table, out));

    assert_flow_print_output(
        out,
        "TCP 192.168.1.1:49152 <> 192.168.1.2:80 "
        "packets=2 bytes=4294967296\n"
    );

    TEST_ASSERT_EQUAL_INT(0, fclose(out));
    TEST_ASSERT_TRUE(flow_table_destroy(&table));
}

/* Test printing maximum uint64_t packet and byte counters */
void test_flow_table_print_max_counters(void)
{
    flow_table_t *table = flow_table_create();
    FILE *out = tmpfile();

    TEST_ASSERT_NOT_NULL(table);
    TEST_ASSERT_NOT_NULL(out);

    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_TCP,
                       print_endpoint_a,
                       print_endpoint_b, 60)
    );

    const flow_t *stored = flow_table_get(table, 0);

    TEST_ASSERT_NOT_NULL(stored);

    /* Controlled modification for boundary testing only */
    flow_t *flow = (flow_t *)stored;

    flow->packets = UINT64_MAX;
    flow->bytes = UINT64_MAX;

    TEST_ASSERT_TRUE(flow_table_print(table, out));

    assert_flow_print_output(
        out,
        "TCP 192.168.1.1:49152 <> 192.168.1.2:80 "
        "packets=18446744073709551615 "
        "bytes=18446744073709551615\n"
    );

    TEST_ASSERT_EQUAL_INT(0, fclose(out));
    TEST_ASSERT_TRUE(flow_table_destroy(&table));
}

/* Test printing flows after the internal array has expanded */
void test_flow_table_print_capacity_growth(void)
{
    flow_table_t *table = flow_table_create();
    FILE *out = tmpfile();

    TEST_ASSERT_NOT_NULL(table);
    TEST_ASSERT_NOT_NULL(out);

    endpoint_t dst = print_endpoint_b;

    /* Insert five flows to trigger capacity doubling */
    for (uint16_t i = 0; i < 5; i++) {
        dst.port = (uint16_t)(80 + i);

        TEST_ASSERT_TRUE(
            flow_table_add(table, PROTO_TCP,
                           print_endpoint_a, dst,
                           (uint32_t)(60 + i))
        );
    }

    TEST_ASSERT_EQUAL_UINT(5, flow_table_count(table));

    TEST_ASSERT_TRUE(flow_table_print(table, out));

    assert_flow_print_output(
        out,
        "TCP 192.168.1.1:49152 <> 192.168.1.2:80 "
        "packets=1 bytes=60\n"
        "TCP 192.168.1.1:49152 <> 192.168.1.2:81 "
        "packets=1 bytes=61\n"
        "TCP 192.168.1.1:49152 <> 192.168.1.2:82 "
        "packets=1 bytes=62\n"
        "TCP 192.168.1.1:49152 <> 192.168.1.2:83 "
        "packets=1 bytes=63\n"
        "TCP 192.168.1.1:49152 <> 192.168.1.2:84 "
        "packets=1 bytes=64\n"
    );

    TEST_ASSERT_EQUAL_INT(0, fclose(out));
    TEST_ASSERT_TRUE(flow_table_destroy(&table));
}

/* Test that printing does not modify the flow table */
void test_flow_table_print_preserve_table(void)
{
    flow_table_t *table = flow_table_create();
    FILE *out = tmpfile();

    TEST_ASSERT_NOT_NULL(table);
    TEST_ASSERT_NOT_NULL(out);

    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_TCP,
                       print_endpoint_a,
                       print_endpoint_b, 60)
    );

    const flow_t *flow = flow_table_get(table, 0);

    TEST_ASSERT_NOT_NULL(flow);

    /* Save the original flow information */
    flow_t previous = *flow;

    TEST_ASSERT_TRUE(flow_table_print(table, out));

    TEST_ASSERT_EQUAL_UINT(1, flow_table_count(table));

    flow = flow_table_get(table, 0);

    TEST_ASSERT_NOT_NULL(flow);

    TEST_ASSERT_EQUAL_UINT8(previous.protocol, flow->protocol);

    TEST_ASSERT_EQUAL_HEX32(previous.a.ip, flow->a.ip);
    TEST_ASSERT_EQUAL_UINT16(previous.a.port, flow->a.port);

    TEST_ASSERT_EQUAL_HEX32(previous.b.ip, flow->b.ip);
    TEST_ASSERT_EQUAL_UINT16(previous.b.port, flow->b.port);

    TEST_ASSERT_EQUAL_UINT64(previous.packets, flow->packets);
    TEST_ASSERT_EQUAL_UINT64(previous.bytes, flow->bytes);

    TEST_ASSERT_EQUAL_INT(0, fclose(out));
    TEST_ASSERT_TRUE(flow_table_destroy(&table));
}

/* Test printing the same table multiple times */
void test_flow_table_print_repeated(void)
{
    flow_table_t *table = flow_table_create();
    FILE *out = tmpfile();

    TEST_ASSERT_NOT_NULL(table);
    TEST_ASSERT_NOT_NULL(out);

    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_TCP,
                       print_endpoint_a,
                       print_endpoint_b, 60)
    );

    TEST_ASSERT_TRUE(flow_table_print(table, out));
    TEST_ASSERT_TRUE(flow_table_print(table, out));

    assert_flow_print_output(
        out,
        "TCP 192.168.1.1:49152 <> 192.168.1.2:80 "
        "packets=1 bytes=60\n"
        "TCP 192.168.1.1:49152 <> 192.168.1.2:80 "
        "packets=1 bytes=60\n"
    );

    TEST_ASSERT_EQUAL_INT(0, fclose(out));
    TEST_ASSERT_TRUE(flow_table_destroy(&table));
}

/* Test handling an output stream write failure */
void test_flow_table_print_output_failure(void)
{
    flow_table_t *table = flow_table_create();

    TEST_ASSERT_NOT_NULL(table);

    TEST_ASSERT_TRUE(
        flow_table_add(table, PROTO_TCP,
                       print_endpoint_a,
                       print_endpoint_b, 60)
    );

    /* Open a device that rejects all writes */
    FILE *out = fopen("/dev/full", "w");

    TEST_ASSERT_NOT_NULL(out);

    /* Disable buffering so fprintf detects the error immediately */
    TEST_ASSERT_EQUAL_INT(
        0, setvbuf(out, NULL, _IONBF, 0)
    );

    /* Printing should fail */
    TEST_ASSERT_FALSE(flow_table_print(table, out));

    /* Verify that the stream recorded an error */
    TEST_ASSERT_TRUE(ferror(out) != 0);

    /* Verify that the flow table remains unchanged */
    TEST_ASSERT_EQUAL_UINT(1, flow_table_count(table));

    const flow_t *flow = flow_table_get(table, 0);

    TEST_ASSERT_NOT_NULL(flow);
    TEST_ASSERT_EQUAL_UINT64(1, flow->packets);
    TEST_ASSERT_EQUAL_UINT64(60, flow->bytes);

    /* Close the failed output stream */
    fclose(out);

    TEST_ASSERT_TRUE(flow_table_destroy(&table));
}

/* Test identical timestamps */
void test_frame_elapsed_us_identical(void)
{
    TEST_ASSERT_EQUAL_INT64(
        0,
        frame_elapsed_us(100, 500000, 100, 500000)
    );
}

/* Test timestamps with all fields set to zero */
void test_frame_elapsed_us_zero(void)
{
    TEST_ASSERT_EQUAL_INT64(
        0,
        frame_elapsed_us(0, 0, 0, 0)
    );
}

/* Test a positive elapsed time within the same second */
void test_frame_elapsed_us_positive_microseconds(void)
{
    TEST_ASSERT_EQUAL_INT64(
        21101,
        frame_elapsed_us(100, 0, 100, 21101)
    );
}

/* Test a negative elapsed time within the same second */
void test_frame_elapsed_us_negative_microseconds(void)
{
    TEST_ASSERT_EQUAL_INT64(
        -250000,
        frame_elapsed_us(100, 500000, 100, 250000)
    );
}

/* Test an elapsed time of exactly one second */
void test_frame_elapsed_us_one_second(void)
{
    TEST_ASSERT_EQUAL_INT64(
        1000000,
        frame_elapsed_us(100, 0, 101, 0)
    );
}

/* Test an elapsed time spanning multiple seconds */
void test_frame_elapsed_us_multiple_seconds(void)
{
    TEST_ASSERT_EQUAL_INT64(
        5000000,
        frame_elapsed_us(100, 250000, 105, 250000)
    );
}

/* Test an increase in both timestamp fields */
void test_frame_elapsed_us_both_increase(void)
{
    TEST_ASSERT_EQUAL_INT64(
        3250000,
        frame_elapsed_us(100, 500000, 103, 750000)
    );
}

/* Test crossing a second boundary when microseconds decrease */
void test_frame_elapsed_us_rollover(void)
{
    TEST_ASSERT_EQUAL_INT64(
        200000,
        frame_elapsed_us(100, 900000, 101, 100000)
    );
}

/* Test the smallest positive elapsed time */
void test_frame_elapsed_us_one_microsecond(void)
{
    TEST_ASSERT_EQUAL_INT64(
        1,
        frame_elapsed_us(100, 500000, 100, 500001)
    );
}

/* Test a one-microsecond difference across a second boundary */
void test_frame_elapsed_us_one_microsecond_rollover(void)
{
    TEST_ASSERT_EQUAL_INT64(
        1,
        frame_elapsed_us(100, 999999, 101, 0)
    );
}

/* Test the smallest nonzero negative elapsed time */
void test_frame_elapsed_us_negative_one_microsecond(void)
{
    TEST_ASSERT_EQUAL_INT64(
        -1,
        frame_elapsed_us(100, 500001, 100, 500000)
    );
}

/* Test a negative elapsed time across a second boundary */
void test_frame_elapsed_us_negative_rollover_one(void)
{
    TEST_ASSERT_EQUAL_INT64(
        -1,
        frame_elapsed_us(101, 0, 100, 999999)
    );
}

/* Test when the current timestamp is exactly one second earlier */
void test_frame_elapsed_us_negative_second(void)
{
    TEST_ASSERT_EQUAL_INT64(
        -1000000,
        frame_elapsed_us(101, 500000, 100, 500000)
    );
}

/* Test a negative elapsed time spanning multiple seconds */
void test_frame_elapsed_us_negative_multiple_seconds(void)
{
    TEST_ASSERT_EQUAL_INT64(
        -5000000,
        frame_elapsed_us(105, 250000, 100, 250000)
    );
}

/* Test a decrease in both timestamp fields */
void test_frame_elapsed_us_both_decrease(void)
{
    TEST_ASSERT_EQUAL_INT64(
        -3250000,
        frame_elapsed_us(103, 750000, 100, 500000)
    );
}

/* Test a negative seconds difference with increasing microseconds */
void test_frame_elapsed_us_negative_seconds_positive_usec(void)
{
    TEST_ASSERT_EQUAL_INT64(
        -200000,
        frame_elapsed_us(100, 100000, 99, 900000)
    );
}

/* Test an elapsed time exceeding the signed 32-bit range */
void test_frame_elapsed_us_exceeds_int32(void)
{
    TEST_ASSERT_EQUAL_INT64(
        INT64_C(3000000000),
        frame_elapsed_us(0, 0, 3000, 0)
    );
}

/* Test an elapsed time exceeding the unsigned 32-bit range */
void test_frame_elapsed_us_exceeds_uint32(void)
{
    TEST_ASSERT_EQUAL_INT64(
        INT64_C(5000000000),
        frame_elapsed_us(0, 0, 5000, 0)
    );
}

/* Test a negative elapsed time below the signed 32-bit range */
void test_frame_elapsed_us_below_int32_min(void)
{
    TEST_ASSERT_EQUAL_INT64(
        -INT64_C(3000000000),
        frame_elapsed_us(3000, 0, 0, 0)
    );
}

/* Test the largest possible positive seconds difference */
void test_frame_elapsed_us_max_seconds(void)
{
    TEST_ASSERT_EQUAL_INT64(
        INT64_C(4294967295000000),
        frame_elapsed_us(0, 0, UINT32_MAX, 0)
    );
}

/* Test the largest possible negative seconds difference */
void test_frame_elapsed_us_min_seconds(void)
{
    TEST_ASSERT_EQUAL_INT64(
        -INT64_C(4294967295000000),
        frame_elapsed_us(UINT32_MAX, 0, 0, 0)
    );
}

/* Test the maximum valid microsecond-resolution pcap timestamp */
void test_frame_elapsed_us_max_timestamp(void)
{
    TEST_ASSERT_EQUAL_INT64(
        INT64_C(4294967295999999),
        frame_elapsed_us(0, 0, UINT32_MAX, 999999)
    );
}

/* Test the largest negative valid pcap timestamp difference */
void test_frame_elapsed_us_min_timestamp(void)
{
    TEST_ASSERT_EQUAL_INT64(
        -INT64_C(4294967295999999),
        frame_elapsed_us(UINT32_MAX, 999999, 0, 0)
    );
}

/* Test identical timestamps at the maximum valid values */
void test_frame_elapsed_us_identical_max(void)
{
    TEST_ASSERT_EQUAL_INT64(
        0,
        frame_elapsed_us(UINT32_MAX, 999999,
                         UINT32_MAX, 999999)
    );
}

/* Test a second boundary near the maximum seconds value */
void test_frame_elapsed_us_max_seconds_rollover(void)
{
    TEST_ASSERT_EQUAL_INT64(
        1,
        frame_elapsed_us(UINT32_MAX - 1, 999999,
                         UINT32_MAX, 0)
    );
}

/* Test the maximum representable values of both input fields */
void test_frame_elapsed_us_max_input(void)
{
    TEST_ASSERT_EQUAL_INT64(
        INT64_C(4294971589967295),
        frame_elapsed_us(0, 0, UINT32_MAX, UINT32_MAX)
    );
}

/* Test the largest negative difference between input fields */
void test_frame_elapsed_us_min_input(void)
{
    TEST_ASSERT_EQUAL_INT64(
        -INT64_C(4294971589967295),
        frame_elapsed_us(UINT32_MAX, UINT32_MAX, 0, 0)
    );
}

static const uint8_t capture_global_header[] = {
    0xd4, 0xc3, 0xb2, 0xa1, /* Magic number */
    0x02, 0x00,             /* Major version */
    0x04, 0x00,             /* Minor version */
    0x00, 0x00, 0x00, 0x00, /* Reserved */
    0x00, 0x00, 0x00, 0x00, /* Reserved */
    0xff, 0xff, 0x00, 0x00, /* Snaplen */
    0x01, 0x00, 0x00, 0x00  /* Ethernet link type */
};

static void capture_write_u32(uint8_t *data, uint32_t value)
{
    data[0] = (uint8_t)value;
    data[1] = (uint8_t)(value >> 8);
    data[2] = (uint8_t)(value >> 16);
    data[3] = (uint8_t)(value >> 24);
}

static size_t capture_initialize(uint8_t *buffer)
{
    memcpy(buffer,
           capture_global_header,
           sizeof(capture_global_header));

    return sizeof(capture_global_header);
}

static size_t capture_append_record(uint8_t *buffer,
                                    size_t offset,
                                    uint32_t ts_sec,
                                    uint32_t ts_usec,
                                    const uint8_t *frame,
                                    uint32_t captured_len,
                                    uint32_t original_len)
{
    /* Write the record header */
    capture_write_u32(buffer + offset, ts_sec);
    capture_write_u32(buffer + offset + 4, ts_usec);
    capture_write_u32(buffer + offset + 8, captured_len);
    capture_write_u32(buffer + offset + 12, original_len);

    offset += PCAP_RECORD_LEN;

    /* Copy the captured frame bytes */
    if (captured_len != 0) {
        memcpy(buffer + offset, frame, captured_len);
    }

    return offset + captured_len;
}

static void assert_capture_output(FILE *stream,
                                  const char *expected)
{
    char buffer[4096];

    TEST_ASSERT_EQUAL_INT(0, fflush(stream));

    rewind(stream);

    size_t bytes_read = fread(
        buffer, 1, sizeof(buffer) - 1, stream
    );

    TEST_ASSERT_EQUAL_INT(0, ferror(stream));

    buffer[bytes_read] = '\0';

    TEST_ASSERT_TRUE(bytes_read == strlen(expected));
    TEST_ASSERT_EQUAL_STRING(expected, buffer);

    /* Verify that no additional output exists */
    TEST_ASSERT_EQUAL_INT(EOF, fgetc(stream));
}

static void assert_process_capture(const uint8_t *data,
                                   size_t len,
                                   bool summary_only,
                                   int expected_status,
                                   const char *expected_out,
                                   const char *expected_err)
{
    FILE *out = tmpfile();
    FILE *err = tmpfile();

    TEST_ASSERT_NOT_NULL(out);
    TEST_ASSERT_NOT_NULL(err);

    TEST_ASSERT_EQUAL_INT(
        expected_status,
        process_capture(data, len, summary_only, out, err)
    );

    assert_capture_output(out, expected_out);
    assert_capture_output(err, expected_err);

    TEST_ASSERT_EQUAL_INT(0, fclose(out));
    TEST_ASSERT_EQUAL_INT(0, fclose(err));
}

static const uint8_t capture_unknown_frame[] = {
    /* Destination MAC */
    0x00, 0x11, 0x22, 0x33, 0x44, 0x55,

    /* Source MAC */
    0x66, 0x77, 0x88, 0x99, 0xaa, 0xbb,

    /* Unknown Ethernet type */
    0x88, 0xb5
};

static const uint8_t capture_arp_frame[] = {
    /* Ethernet header */
    0xff, 0xff, 0xff, 0xff, 0xff, 0xff,
    0x00, 0x11, 0x22, 0x33, 0x44, 0x55,
    0x08, 0x06,

    /* ARP header */
    0x00, 0x01, /* Ethernet hardware type */
    0x08, 0x00, /* IPv4 protocol type */
    0x06, 0x04, /* Hardware and protocol lengths */
    0x00, 0x01, /* Request opcode */

    /* Sender MAC */
    0x00, 0x11, 0x22, 0x33, 0x44, 0x55,

    /* Sender IP: 192.168.1.1 */
    0xc0, 0xa8, 0x01, 0x01,

    /* Target MAC */
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00,

    /* Target IP: 192.168.1.2 */
    0xc0, 0xa8, 0x01, 0x02
};

static const uint8_t capture_tcp_frame[] = {
    /* Ethernet header */
    0x00, 0x11, 0x22, 0x33, 0x44, 0x55,
    0x66, 0x77, 0x88, 0x99, 0xaa, 0xbb,
    0x08, 0x00,

    /* IPv4 header */
    0x45, 0x00, 0x00, 0x28,
    0x12, 0x34, 0x40, 0x00,
    0x40, 0x06, 0xa5, 0x48,
    0xc0, 0xa8, 0x01, 0x01,
    0xc0, 0xa8, 0x01, 0x02,

    /* TCP header */
    0xc0, 0x00, 0x00, 0x50,
    0x12, 0x34, 0x56, 0x78,
    0x9a, 0xbc, 0xde, 0xf0,
    0x50, 0x12, 0xfa, 0xf0,
    0x8e, 0xe3, 0x00, 0x00
};

static const uint8_t capture_udp_frame[] = {
    /* Ethernet header */
    0x00, 0x11, 0x22, 0x33, 0x44, 0x55,
    0x66, 0x77, 0x88, 0x99, 0xaa, 0xbb,
    0x08, 0x00,

    /* IPv4 header */
    0x45, 0x00, 0x00, 0x1c,
    0x12, 0x34, 0x40, 0x00,
    0x40, 0x11, 0xa5, 0x49,
    0xc0, 0xa8, 0x01, 0x01,
    0xc0, 0xa8, 0x01, 0x02,

    /* UDP header */
    0xc0, 0x00, 0x00, 0x35,
    0x00, 0x08, 0xbc, 0x54
};

void test_process_capture_null_data(void)
{
    assert_process_capture(
        NULL, 0, false, 2, "", ""
    );
}

void test_process_capture_null_output(void)
{
    FILE *err = tmpfile();

    TEST_ASSERT_NOT_NULL(err);

    TEST_ASSERT_EQUAL_INT(
        2,
        process_capture(
            capture_global_header,
            sizeof(capture_global_header),
            false, NULL, err
        )
    );

    assert_capture_output(err, "");

    TEST_ASSERT_EQUAL_INT(0, fclose(err));
}

void test_process_capture_null_error(void)
{
    FILE *out = tmpfile();

    TEST_ASSERT_NOT_NULL(out);

    TEST_ASSERT_EQUAL_INT(
        2,
        process_capture(
            capture_global_header,
            sizeof(capture_global_header),
            false, out, NULL
        )
    );

    assert_capture_output(out, "");

    TEST_ASSERT_EQUAL_INT(0, fclose(out));
}

void test_process_capture_all_null(void)
{
    TEST_ASSERT_EQUAL_INT(
        2,
        process_capture(NULL, 0, false, NULL, NULL)
    );
}

void test_process_capture_zero_length(void)
{
    assert_process_capture(
        capture_global_header,
        0,
        false,
        2,
        "",
        "incomplete pcap file header\n"
    );
}

void test_process_capture_short_header(void)
{
    assert_process_capture(
        capture_global_header,
        sizeof(capture_global_header) - 1,
        false,
        2,
        "",
        "incomplete pcap file header\n"
    );
}

void test_process_capture_invalid_magic(void)
{
    uint8_t capture[PCAP_HEADER_LEN];

    capture_initialize(capture);

    /* Replace the magic number with an invalid value */
    capture[0] = 0xff;
    capture[1] = 0xff;
    capture[2] = 0xff;
    capture[3] = 0xff;

    assert_process_capture(
        capture, sizeof(capture), false, 2,
        "",
        "invalid pcap magic number\n"
    );
}

void test_process_capture_pcapng(void)
{
    uint8_t capture[PCAP_HEADER_LEN];

    capture_initialize(capture);

    capture[0] = 0x0a;
    capture[1] = 0x0d;
    capture[2] = 0x0d;
    capture[3] = 0x0a;

    assert_process_capture(
        capture, sizeof(capture), false, 2,
        "",
        "pcapng format is not supported\n"
    );
}

void test_process_capture_invalid_version(void)
{
    uint8_t capture[PCAP_HEADER_LEN];

    capture_initialize(capture);

    /* Change the major version from 2 to 3 */
    capture[4] = 0x03;

    assert_process_capture(
        capture, sizeof(capture), false, 2,
        "",
        "unsupported pcap major version\n"
    );
}

void test_process_capture_invalid_link_type(void)
{
    uint8_t capture[PCAP_HEADER_LEN];

    capture_initialize(capture);

    /* Change the link type from Ethernet */
    capture[20] = 0x02;

    assert_process_capture(
        capture, sizeof(capture), false, 2,
        "",
        "unsupported pcap link type\n"
    );
}

void test_process_capture_empty_normal(void)
{
    assert_process_capture(
        capture_global_header,
        sizeof(capture_global_header),
        false,
        0,
        "\n",
        ""
    );
}

void test_process_capture_empty_summary(void)
{
    assert_process_capture(
        capture_global_header,
        sizeof(capture_global_header),
        true,
        0,
        "",
        ""
    );
}

void test_process_capture_single_ethernet(void)
{
    uint8_t capture[256];

    size_t len = capture_initialize(capture);

    len = capture_append_record(
        capture, len,
        100, 500000,
        capture_unknown_frame,
        sizeof(capture_unknown_frame),
        sizeof(capture_unknown_frame)
    );

    assert_process_capture(
        capture, len, false, 0,
        "1 0.000000 Ethernet type=0x88b5\n"
        "\n",
        ""
    );
}

void test_process_capture_single_arp(void)
{
    uint8_t capture[256];

    size_t len = capture_initialize(capture);

    len = capture_append_record(
        capture, len,
        100, 500000,
        capture_arp_frame,
        sizeof(capture_arp_frame),
        sizeof(capture_arp_frame)
    );

    assert_process_capture(
        capture, len, false, 0,
        "1 0.000000 ARP request who-has "
        "192.168.1.2 tell 192.168.1.1\n"
        "\n",
        ""
    );
}

void test_process_capture_single_tcp(void)
{
    uint8_t capture[256];

    size_t len = capture_initialize(capture);

    len = capture_append_record(
        capture, len,
        100, 500000,
        capture_tcp_frame,
        sizeof(capture_tcp_frame),
        sizeof(capture_tcp_frame)
    );

    assert_process_capture(
        capture, len, false, 0,
        "1 0.000000 TCP 192.168.1.1:49152 > "
        "192.168.1.2:80 [S.] seq=305419896 "
        "ack=2596069104 win=64240 len=0 cksum=ok\n"
        "\n"
        "TCP 192.168.1.1:49152 <> "
        "192.168.1.2:80 packets=1 bytes=54\n",
        ""
    );
}


void test_process_capture_single_udp(void)
{
    uint8_t capture[256];

    size_t len = capture_initialize(capture);

    len = capture_append_record(
        capture, len,
        100, 500000,
        capture_udp_frame,
        sizeof(capture_udp_frame),
        sizeof(capture_udp_frame)
    );

    assert_process_capture(
        capture, len, false, 0,
        "1 0.000000 UDP 192.168.1.1:49152 > "
        "192.168.1.2:53 len=0 cksum=ok\n"
        "\n"
        "UDP 192.168.1.1:49152 <> "
        "192.168.1.2:53 packets=1 bytes=42\n",
        ""
    );
}

void test_process_capture_summary_tcp(void)
{
    uint8_t capture[256];

    size_t len = capture_initialize(capture);

    len = capture_append_record(
        capture, len,
        100, 500000,
        capture_tcp_frame,
        sizeof(capture_tcp_frame),
        sizeof(capture_tcp_frame)
    );

    assert_process_capture(
        capture, len, true, 0,
        "TCP 192.168.1.1:49152 <> "
        "192.168.1.2:80 packets=1 bytes=54\n",
        ""
    );
}

void test_process_capture_summary_udp(void)
{
    uint8_t capture[256];

    size_t len = capture_initialize(capture);

    len = capture_append_record(
        capture, len,
        100, 500000,
        capture_udp_frame,
        sizeof(capture_udp_frame),
        sizeof(capture_udp_frame)
    );

    assert_process_capture(
        capture, len, true, 0,
        "UDP 192.168.1.1:49152 <> "
        "192.168.1.2:53 packets=1 bytes=42\n",
        ""
    );
}

void test_process_capture_summary_no_flows(void)
{
    uint8_t capture[256];

    size_t len = capture_initialize(capture);

    len = capture_append_record(
        capture, len,
        100, 0,
        capture_arp_frame,
        sizeof(capture_arp_frame),
        sizeof(capture_arp_frame)
    );

    len = capture_append_record(
        capture, len,
        100, 10000,
        capture_unknown_frame,
        sizeof(capture_unknown_frame),
        sizeof(capture_unknown_frame)
    );

    assert_process_capture(
        capture, len, true, 0, "", ""
    );
}

void test_process_capture_aggregate_tcp(void)
{
    uint8_t capture[512];

    size_t len = capture_initialize(capture);

    len = capture_append_record(
        capture, len,
        100, 0,
        capture_tcp_frame,
        sizeof(capture_tcp_frame), 60
    );

    len = capture_append_record(
        capture, len,
        100, 10000,
        capture_tcp_frame,
        sizeof(capture_tcp_frame), 100
    );

    len = capture_append_record(
        capture, len,
        100, 20000,
        capture_tcp_frame,
        sizeof(capture_tcp_frame), 120
    );

    assert_process_capture(
        capture, len, true, 0,
        "TCP 192.168.1.1:49152 <> "
        "192.168.1.2:80 packets=3 bytes=280\n",
        ""
    );
}

void test_process_capture_bidirectional_tcp(void)
{
    uint8_t capture[512];
    uint8_t reverse[sizeof(capture_tcp_frame)];

    memcpy(reverse,
           capture_tcp_frame,
           sizeof(reverse));

    /* Swap IPv4 source and destination addresses */
    memcpy(reverse + 26, capture_tcp_frame + 30, 4);
    memcpy(reverse + 30, capture_tcp_frame + 26, 4);

    /* Swap TCP source and destination ports */
    memcpy(reverse + 34, capture_tcp_frame + 36, 2);
    memcpy(reverse + 36, capture_tcp_frame + 34, 2);

    size_t len = capture_initialize(capture);

    len = capture_append_record(
        capture, len,
        100, 0,
        capture_tcp_frame,
        sizeof(capture_tcp_frame), 60
    );

    len = capture_append_record(
        capture, len,
        100, 10000,
        reverse,
        sizeof(reverse), 100
    );

    assert_process_capture(
        capture, len, false, 0,
        "1 0.000000 TCP 192.168.1.1:49152 > "
        "192.168.1.2:80 [S.] seq=305419896 "
        "ack=2596069104 win=64240 len=0 cksum=ok\n"
        "2 0.010000 TCP 192.168.1.2:80 > "
        "192.168.1.1:49152 [S.] seq=305419896 "
        "ack=2596069104 win=64240 len=0 cksum=ok\n"
        "\n"
        "TCP 192.168.1.1:49152 <> "
        "192.168.1.2:80 packets=2 bytes=160\n",
        ""
    );
}

void test_process_capture_mixed_frames(void)
{
    uint8_t capture[512];

    size_t len = capture_initialize(capture);

    /* ARP should not create a flow */
    len = capture_append_record(
        capture, len,
        100, 500000,
        capture_arp_frame,
        sizeof(capture_arp_frame),
        sizeof(capture_arp_frame)
    );

    /* Observe the UDP flow first */
    len = capture_append_record(
        capture, len,
        100, 510000,
        capture_udp_frame,
        sizeof(capture_udp_frame), 60
    );

    /* Observe the TCP flow second */
    len = capture_append_record(
        capture, len,
        100, 521101,
        capture_tcp_frame,
        sizeof(capture_tcp_frame), 100
    );

    /* Update the existing UDP flow */
    len = capture_append_record(
        capture, len,
        100, 535000,
        capture_udp_frame,
        sizeof(capture_udp_frame), 80
    );

    assert_process_capture(
        capture, len, false, 0,
        "1 0.000000 ARP request who-has "
        "192.168.1.2 tell 192.168.1.1\n"
        "2 0.010000 UDP 192.168.1.1:49152 > "
        "192.168.1.2:53 len=0 cksum=ok\n"
        "3 0.021101 TCP 192.168.1.1:49152 > "
        "192.168.1.2:80 [S.] seq=305419896 "
        "ack=2596069104 win=64240 len=0 cksum=ok\n"
        "4 0.035000 UDP 192.168.1.1:49152 > "
        "192.168.1.2:53 len=0 cksum=ok\n"
        "\n"
        "UDP 192.168.1.1:49152 <> "
        "192.168.1.2:53 packets=2 bytes=140\n"
        "TCP 192.168.1.1:49152 <> "
        "192.168.1.2:80 packets=1 bytes=100\n",
        ""
    );

    /* Verify summary-only mode using the same capture */
    assert_process_capture(
        capture, len, true, 0,
        "UDP 192.168.1.1:49152 <> "
        "192.168.1.2:53 packets=2 bytes=140\n"
        "TCP 192.168.1.1:49152 <> "
        "192.168.1.2:80 packets=1 bytes=100\n",
        ""
    );
}

void test_process_capture_zero_first_timestamp(void)
{
    uint8_t capture[256];

    size_t len = capture_initialize(capture);

    len = capture_append_record(
        capture, len,
        0, 0,
        capture_unknown_frame,
        sizeof(capture_unknown_frame),
        sizeof(capture_unknown_frame)
    );

    len = capture_append_record(
        capture, len,
        0, 21101,
        capture_unknown_frame,
        sizeof(capture_unknown_frame),
        sizeof(capture_unknown_frame)
    );

    len = capture_append_record(
        capture, len,
        1, 500000,
        capture_unknown_frame,
        sizeof(capture_unknown_frame),
        sizeof(capture_unknown_frame)
    );

    assert_process_capture(
        capture, len, false, 0,
        "1 0.000000 Ethernet type=0x88b5\n"
        "2 0.021101 Ethernet type=0x88b5\n"
        "3 1.500000 Ethernet type=0x88b5\n"
        "\n",
        ""
    );
}

void test_process_capture_timestamp_rollover(void)
{
    uint8_t capture[256];

    size_t len = capture_initialize(capture);

    len = capture_append_record(
        capture, len,
        100, 999999,
        capture_unknown_frame,
        sizeof(capture_unknown_frame),
        sizeof(capture_unknown_frame)
    );

    len = capture_append_record(
        capture, len,
        101, 0,
        capture_unknown_frame,
        sizeof(capture_unknown_frame),
        sizeof(capture_unknown_frame)
    );

    assert_process_capture(
        capture, len, false, 0,
        "1 0.000000 Ethernet type=0x88b5\n"
        "2 0.000001 Ethernet type=0x88b5\n"
        "\n",
        ""
    );
}

void test_process_capture_negative_timestamp(void)
{
    uint8_t capture[256];

    size_t len = capture_initialize(capture);

    len = capture_append_record(
        capture, len,
        100, 500000,
        capture_unknown_frame,
        sizeof(capture_unknown_frame),
        sizeof(capture_unknown_frame)
    );

    len = capture_append_record(
        capture, len,
        100, 499999,
        capture_unknown_frame,
        sizeof(capture_unknown_frame),
        sizeof(capture_unknown_frame)
    );

    len = capture_append_record(
        capture, len,
        99, 250000,
        capture_unknown_frame,
        sizeof(capture_unknown_frame),
        sizeof(capture_unknown_frame)
    );

    assert_process_capture(
        capture, len, false, 0,
        "1 0.000000 Ethernet type=0x88b5\n"
        "2 -0.000001 Ethernet type=0x88b5\n"
        "3 -1.250000 Ethernet type=0x88b5\n"
        "\n",
        ""
    );
}

void test_process_capture_identical_timestamps(void)
{
    uint8_t capture[256];

    size_t len = capture_initialize(capture);

    for (size_t i = 0; i < 2; i++) {
        len = capture_append_record(
            capture, len,
            100, 500000,
            capture_unknown_frame,
            sizeof(capture_unknown_frame),
            sizeof(capture_unknown_frame)
        );
    }

    assert_process_capture(
        capture, len, false, 0,
        "1 0.000000 Ethernet type=0x88b5\n"
        "2 0.000000 Ethernet type=0x88b5\n"
        "\n",
        ""
    );
}

void test_process_capture_malformed_ethernet(void)
{
    uint8_t capture[256];

    size_t len = capture_initialize(capture);

    /* Ethernet headers require at least 14 bytes */
    len = capture_append_record(
        capture, len,
        100, 0,
        capture_unknown_frame,
        13, 13
    );

    assert_process_capture(
        capture, len, false, 0,
        "1 0.000000 malformed Ethernet\n"
        "\n",
        ""
    );
}

void test_process_capture_zero_length_frame(void)
{
    uint8_t capture[256];

    size_t len = capture_initialize(capture);

    len = capture_append_record(
        capture, len,
        100, 0,
        NULL, 0, 0
    );

    assert_process_capture(
        capture, len, false, 0,
        "1 0.000000 malformed Ethernet\n"
        "\n",
        ""
    );
}

void test_process_capture_malformed_arp(void)
{
    uint8_t capture[256];

    size_t len = capture_initialize(capture);

    len = capture_append_record(
        capture, len,
        100, 0,
        capture_arp_frame,
        sizeof(capture_arp_frame) - 1,
        sizeof(capture_arp_frame) - 1
    );

    assert_process_capture(
        capture, len, false, 0,
        "1 0.000000 malformed ARP\n"
        "\n",
        ""
    );
}

void test_process_capture_malformed_ipv4(void)
{
    uint8_t capture[256];

    size_t len = capture_initialize(capture);

    /* Ethernet header plus an incomplete IPv4 header */
    len = capture_append_record(
        capture, len,
        100, 0,
        capture_tcp_frame,
        ETHERNET_HEADER_LEN + IPV4_MIN_HEADER_LEN - 1,
        ETHERNET_HEADER_LEN + IPV4_MIN_HEADER_LEN - 1
    );

    assert_process_capture(
        capture, len, false, 0,
        "1 0.000000 malformed IPv4\n"
        "\n",
        ""
    );
}

void test_process_capture_continue_after_malformed(void)
{
    uint8_t capture[256];

    size_t len = capture_initialize(capture);

    /* First record contains a malformed Ethernet frame */
    len = capture_append_record(
        capture, len,
        100, 0,
        capture_unknown_frame,
        10, 10
    );

    /* Second record contains a valid TCP frame */
    len = capture_append_record(
        capture, len,
        100, 10000,
        capture_tcp_frame,
        sizeof(capture_tcp_frame),
        sizeof(capture_tcp_frame)
    );

    assert_process_capture(
        capture, len, false, 0,
        "1 0.000000 malformed Ethernet\n"
        "2 0.010000 TCP 192.168.1.1:49152 > "
        "192.168.1.2:80 [S.] seq=305419896 "
        "ack=2596069104 win=64240 len=0 cksum=ok\n"
        "\n"
        "TCP 192.168.1.1:49152 <> "
        "192.168.1.2:80 packets=1 bytes=54\n",
        ""
    );
}

void test_process_capture_bad_tcp_checksum(void)
{
    uint8_t capture[256];
    uint8_t frame[sizeof(capture_tcp_frame)];

    memcpy(frame, capture_tcp_frame, sizeof(frame));

    /* Corrupt the TCP checksum */
    frame[50] ^= 0x01;

    size_t len = capture_initialize(capture);

    len = capture_append_record(
        capture, len,
        100, 0,
        frame, sizeof(frame), sizeof(frame)
    );

    assert_process_capture(
        capture, len, false, 0,
        "1 0.000000 TCP 192.168.1.1:49152 > "
        "192.168.1.2:80 [S.] seq=305419896 "
        "ack=2596069104 win=64240 len=0 cksum=bad\n"
        "\n"
        "TCP 192.168.1.1:49152 <> "
        "192.168.1.2:80 packets=1 bytes=54\n",
        ""
    );
}

void test_process_capture_bad_ipv4_checksum(void)
{
    uint8_t capture[256];
    uint8_t frame[sizeof(capture_tcp_frame)];

    memcpy(frame, capture_tcp_frame, sizeof(frame));

    /* Corrupt the IPv4 header checksum */
    frame[24] ^= 0x01;

    size_t len = capture_initialize(capture);

    len = capture_append_record(
        capture, len,
        100, 0,
        frame, sizeof(frame), sizeof(frame)
    );

    assert_process_capture(
        capture, len, false, 0,
        "1 0.000000 IPv4 192.168.1.1 > "
        "192.168.1.2 proto=6 bad-header-cksum\n"
        "\n",
        ""
    );
}

void test_process_capture_udp_no_checksum(void)
{
    uint8_t capture[256];
    uint8_t frame[sizeof(capture_udp_frame)];

    memcpy(frame, capture_udp_frame, sizeof(frame));

    /* A zero UDP checksum indicates no checksum */
    frame[40] = 0;
    frame[41] = 0;

    size_t len = capture_initialize(capture);

    len = capture_append_record(
        capture, len,
        100, 0,
        frame, sizeof(frame), sizeof(frame)
    );

    assert_process_capture(
        capture, len, false, 0,
        "1 0.000000 UDP 192.168.1.1:49152 > "
        "192.168.1.2:53 len=0 cksum=none\n"
        "\n"
        "UDP 192.168.1.1:49152 <> "
        "192.168.1.2:53 packets=1 bytes=42\n",
        ""
    );
}

void test_process_capture_snaplen_truncated(void)
{
    uint8_t capture[256];
    uint8_t frame[sizeof(capture_tcp_frame)];

    memcpy(frame, capture_tcp_frame, sizeof(frame));

    /*
     * Change the IPv4 total length from 40 to 43 bytes.
     * This indicates a TCP payload containing three bytes,
     * although none of those payload bytes were captured.
     */
    frame[16] = 0x00;
    frame[17] = 0x2b;

    /* Update the IPv4 checksum for the new total length */
    frame[24] = 0xa5;
    frame[25] = 0x45;

    size_t len = capture_initialize(capture);

    /*
     * Captured length: 54 bytes
     * Original length: 57 bytes
     */
    len = capture_append_record(
        capture, len,
        100, 0,
        frame, sizeof(frame), 57
    );

    assert_process_capture(
        capture, len, false, 0,
        "1 0.000000 TCP 192.168.1.1:49152 > "
        "192.168.1.2:80 [S.] seq=305419896 "
        "ack=2596069104 win=64240 len=3 cksum=partial\n"
        "\n"
        "TCP 192.168.1.1:49152 <> "
        "192.168.1.2:80 packets=1 bytes=57\n",
        ""
    );
}

void test_process_capture_original_length(void)
{
    uint8_t capture[256];

    size_t len = capture_initialize(capture);

    len = capture_append_record(
        capture, len,
        100, 0,
        capture_tcp_frame,
        sizeof(capture_tcp_frame), 1500
    );

    assert_process_capture(
        capture, len, true, 0,
        "TCP 192.168.1.1:49152 <> "
        "192.168.1.2:80 packets=1 bytes=1500\n",
        ""
    );
}

void test_process_capture_short_record_header(void)
{
    uint8_t capture[256];

    size_t len = capture_initialize(capture);

    /* Append only 15 bytes of a 16-byte record header */
    memset(capture + len, 0, PCAP_RECORD_LEN - 1);

    len += PCAP_RECORD_LEN - 1;

    assert_process_capture(
        capture, len, false, 2,
        "",
        "Frame 1: incomplete record header\n"
    );
}

void test_process_capture_short_record_data(void)
{
    uint8_t capture[256];

    size_t len = capture_initialize(capture);

    len = capture_append_record(
        capture, len,
        100, 0,
        capture_tcp_frame,
        sizeof(capture_tcp_frame),
        sizeof(capture_tcp_frame)
    );

    /* Remove the last byte from the capture */
    len--;

    assert_process_capture(
        capture, len, false, 2,
        "",
        "Frame 1: incomplete record data\n"
    );
}

void test_process_capture_invalid_record_length(void)
{
    uint8_t capture[256];

    size_t len = capture_initialize(capture);

    len = capture_append_record(
        capture, len,
        100, 0,
        capture_tcp_frame,
        sizeof(capture_tcp_frame),
        sizeof(capture_tcp_frame) - 1
    );

    assert_process_capture(
        capture, len, false, 2,
        "",
        "Frame 1: captured length exceeds original length\n"
    );
}

void test_process_capture_error_after_valid_frame(void)
{
    uint8_t capture[512];

    size_t len = capture_initialize(capture);

    /* First record is valid */
    len = capture_append_record(
        capture, len,
        100, 0,
        capture_tcp_frame,
        sizeof(capture_tcp_frame),
        sizeof(capture_tcp_frame)
    );

    /* Second record is incomplete */
    len = capture_append_record(
        capture, len,
        100, 10000,
        capture_udp_frame,
        sizeof(capture_udp_frame),
        sizeof(capture_udp_frame)
    );

    len--;

    assert_process_capture(
        capture, len, false, 2,
        "1 0.000000 TCP 192.168.1.1:49152 > "
        "192.168.1.2:80 [S.] seq=305419896 "
        "ack=2596069104 win=64240 len=0 cksum=ok\n",
        "Frame 2: incomplete record data\n"
    );
}

void test_process_capture_error_summary_only(void)
{
    uint8_t capture[512];

    size_t len = capture_initialize(capture);

    /* Successfully decoded flow */
    len = capture_append_record(
        capture, len,
        100, 0,
        capture_tcp_frame,
        sizeof(capture_tcp_frame),
        sizeof(capture_tcp_frame)
    );

    /* Append an incomplete record header */
    memset(capture + len, 0, 5);

    len += 5;

    assert_process_capture(
        capture, len, true, 2,
        "",
        "Frame 2: incomplete record header\n"
    );
}

void test_process_capture_error_frame_number(void)
{
    uint8_t capture[512];

    size_t len = capture_initialize(capture);

    for (size_t i = 0; i < 2; i++) {
        len = capture_append_record(
            capture, len,
            100, (uint32_t)i,
            capture_unknown_frame,
            sizeof(capture_unknown_frame),
            sizeof(capture_unknown_frame)
        );
    }

    /* Add an incomplete third record header */
    capture[len++] = 0x00;

    assert_process_capture(
        capture, len, false, 2,
        "1 0.000000 Ethernet type=0x88b5\n"
        "2 0.000001 Ethernet type=0x88b5\n",
        "Frame 3: incomplete record header\n"
    );
}

void test_process_capture_big_endian(void)
{
    uint8_t capture[256] = {
        /* Big-endian global header */
        0xa1, 0xb2, 0xc3, 0xd4,
        0x00, 0x02,
        0x00, 0x04,
        0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0x00, 0x00,
        0x00, 0x00, 0xff, 0xff,
        0x00, 0x00, 0x00, 0x01,

        /* Record header */
        0x00, 0x00, 0x00, 0x64, /* Seconds: 100 */
        0x00, 0x00, 0x00, 0x00, /* Microseconds: 0 */
        0x00, 0x00, 0x00, 0x36, /* Captured length: 54 */
        0x00, 0x00, 0x00, 0x36  /* Original length: 54 */
    };

    size_t len = PCAP_HEADER_LEN + PCAP_RECORD_LEN;

    memcpy(capture + len,
           capture_tcp_frame,
           sizeof(capture_tcp_frame));

    len += sizeof(capture_tcp_frame);

    assert_process_capture(
        capture, len, false, 0,
        "1 0.000000 TCP 192.168.1.1:49152 > "
        "192.168.1.2:80 [S.] seq=305419896 "
        "ack=2596069104 win=64240 len=0 cksum=ok\n"
        "\n"
        "TCP 192.168.1.1:49152 <> "
        "192.168.1.2:80 packets=1 bytes=54\n",
        ""
    );
}

void test_process_capture_frame_output_failure(void)
{
    uint8_t capture[256];

    size_t len = capture_initialize(capture);

    len = capture_append_record(
        capture, len,
        100, 0,
        capture_tcp_frame,
        sizeof(capture_tcp_frame),
        sizeof(capture_tcp_frame)
    );

    FILE *out = fopen("/dev/full", "w");
    FILE *err = tmpfile();

    TEST_ASSERT_NOT_NULL(out);
    TEST_ASSERT_NOT_NULL(err);

    TEST_ASSERT_EQUAL_INT(
        0, setvbuf(out, NULL, _IONBF, 0)
    );

    TEST_ASSERT_EQUAL_INT(
        2,
        process_capture(capture, len, false, out, err)
    );

    TEST_ASSERT_TRUE(ferror(out) != 0);

    assert_capture_output(
        err,
        "Failed to print frame\n"
    );

    fclose(out);

    TEST_ASSERT_EQUAL_INT(0, fclose(err));
}

void test_process_capture_separator_output_failure(void)
{
    FILE *out = fopen("/dev/full", "w");
    FILE *err = tmpfile();

    TEST_ASSERT_NOT_NULL(out);
    TEST_ASSERT_NOT_NULL(err);

    TEST_ASSERT_EQUAL_INT(
        0, setvbuf(out, NULL, _IONBF, 0)
    );

    /*
     * An empty capture skips individual frame output.
     * Therefore, the first write is the summary separator.
     */
    TEST_ASSERT_EQUAL_INT(
        2,
        process_capture(
            capture_global_header,
            sizeof(capture_global_header),
            false, out, err
        )
    );

    TEST_ASSERT_TRUE(ferror(out) != 0);

    assert_capture_output(
        err,
        "Failed to print summary separator\n"
    );

    fclose(out);

    TEST_ASSERT_EQUAL_INT(0, fclose(err));
}

void test_process_capture_summary_output_failure(void)
{
    uint8_t capture[256];

    size_t len = capture_initialize(capture);

    len = capture_append_record(
        capture, len,
        100, 0,
        capture_tcp_frame,
        sizeof(capture_tcp_frame),
        sizeof(capture_tcp_frame)
    );

    FILE *out = fopen("/dev/full", "w");
    FILE *err = tmpfile();

    TEST_ASSERT_NOT_NULL(out);
    TEST_ASSERT_NOT_NULL(err);

    TEST_ASSERT_EQUAL_INT(
        0, setvbuf(out, NULL, _IONBF, 0)
    );

    /*
     * Summary-only mode skips individual frame output
     * and the summary separator.
     */
    TEST_ASSERT_EQUAL_INT(
        2,
        process_capture(capture, len, true, out, err)
    );

    TEST_ASSERT_TRUE(ferror(out) != 0);

    assert_capture_output(
        err,
        "Failed to print flow summary\n"
    );

    fclose(out);

    TEST_ASSERT_EQUAL_INT(0, fclose(err));
}









int main(void) {
  UNITY_BEGIN();
  RUN_TEST(test_read_u16_little_endian);
  RUN_TEST(test_read_u16_big_endian);
  RUN_TEST(test_read_u16_null_data);
  RUN_TEST(test_read_u16_null_value);
  RUN_TEST(test_read_u16_short_buffer);
  RUN_TEST(test_read_u16_zero_length);
  RUN_TEST(test_read_u16_invalid_byte_order);
  RUN_TEST(test_read_u16_min_value);
  RUN_TEST(test_read_u16_max_value);
  RUN_TEST(test_read_u16_long_buffer);
  RUN_TEST(test_read_u16_buffer_offset);
  RUN_TEST(test_read_u32_little_endian);
  RUN_TEST(test_read_u32_big_endian);
  RUN_TEST(test_read_u32_null_data);
  RUN_TEST(test_read_u32_null_value);
  RUN_TEST(test_read_u32_short_buffer);
  RUN_TEST(test_read_u32_zero_length);
  RUN_TEST(test_read_u32_invalid_byte_order);
  RUN_TEST(test_read_u32_min_value);
  RUN_TEST(test_read_u32_max_value);
  RUN_TEST(test_read_u32_long_buffer);
  RUN_TEST(test_read_u32_buffer_offset);
  RUN_TEST(test_read_u32_big_endian_high_bit);
  RUN_TEST(test_read_u32_little_endian_high_bit);
  RUN_TEST(test_read_u32_little_endian_pcap_magic);
  RUN_TEST(test_read_u32_big_endian_pcap_magic);
  RUN_TEST(test_pcap_open_little_endian);
  RUN_TEST(test_pcap_open_big_endian);
  RUN_TEST(test_pcap_open_null_reader);
  RUN_TEST(test_pcap_open_null_data);
  RUN_TEST(test_pcap_open_short_magic);
  RUN_TEST(test_pcap_open_empty_capture);
  RUN_TEST(test_pcap_open_short_header);
  RUN_TEST(test_pcap_open_header_23_bytes);
  RUN_TEST(test_pcap_open_invalid_magic);
  RUN_TEST(test_pcap_open_pcapng);
  RUN_TEST(test_pcap_open_short_pcapng);
  RUN_TEST(test_pcap_open_invalid_version_le);
  RUN_TEST(test_pcap_open_invalid_version_be);
  RUN_TEST(test_pcap_open_invalid_link_type_le);
  RUN_TEST(test_pcap_open_invalid_link_type_be);
  RUN_TEST(test_pcap_open_small_snaplen);
  RUN_TEST(test_pcap_open_different_minor_version);
  RUN_TEST(test_pcap_open_with_record);
  RUN_TEST(test_pcap_open_reset_reader);
  RUN_TEST(test_pcap_open_preserve_reader_on_failure);
  RUN_TEST(test_pcap_open_incomplete_record);
  RUN_TEST(test_pcap_next_little_endian);
  RUN_TEST(test_pcap_next_big_endian);
  RUN_TEST(test_pcap_next_null_reader);
  RUN_TEST(test_pcap_next_null_record);
  RUN_TEST(test_pcap_next_null_data);
  RUN_TEST(test_pcap_next_offset_before_header);
  RUN_TEST(test_pcap_next_offset_beyond_length);
  RUN_TEST(test_pcap_next_invalid_byte_order);
  RUN_TEST(test_pcap_next_empty_capture);
  RUN_TEST(test_pcap_next_short_record_header);
  RUN_TEST(test_pcap_next_record_header_15_bytes);
  RUN_TEST(test_pcap_next_invalid_record_length);
  RUN_TEST(test_pcap_next_short_data);
  RUN_TEST(test_pcap_next_missing_data);
  RUN_TEST(test_pcap_next_maximum_record_length);
  RUN_TEST(test_pcap_next_snaplen);
  RUN_TEST(test_pcap_next_zero_length_frame);
  RUN_TEST(test_pcap_next_multiple_records);
  RUN_TEST(test_pcap_next_preserve_state_on_failure);
  RUN_TEST(test_pcap_next_error_precedence);
  RUN_TEST(test_pcap_error_ok);
  RUN_TEST(test_pcap_error_eof);
  RUN_TEST(test_pcap_error_invalid_argument);
  RUN_TEST(test_pcap_error_short_header);
  RUN_TEST(test_pcap_error_magic);
  RUN_TEST(test_pcap_error_pcapng);
  RUN_TEST(test_pcap_error_version);
  RUN_TEST(test_pcap_error_link_type);
  RUN_TEST(test_pcap_error_short_record);
  RUN_TEST(test_pcap_error_short_data);
  RUN_TEST(test_pcap_error_record_length);
  RUN_TEST(test_pcap_error_unknown_status);
  RUN_TEST(test_parse_ethernet_ipv4);
  RUN_TEST(test_parse_ethernet_arp);
  RUN_TEST(test_parse_ethernet_ipv6);
  RUN_TEST(test_parse_ethernet_unknown_type);
  RUN_TEST(test_parse_ethernet_null_data);
  RUN_TEST(test_parse_ethernet_null_header);
  RUN_TEST(test_parse_ethernet_short_header);
  RUN_TEST(test_parse_ethernet_zero_length);
  RUN_TEST(test_parse_ethernet_incomplete_mac);
  RUN_TEST(test_parse_ethernet_with_payload);
  RUN_TEST(test_parse_ethernet_padding);
  RUN_TEST(test_parse_ethernet_preserve_header_on_failure);
  RUN_TEST(test_parse_arp_request);
  RUN_TEST(test_parse_arp_reply);
  RUN_TEST(test_parse_arp_unknown_opcode);
  RUN_TEST(test_parse_arp_null_data);
  RUN_TEST(test_parse_arp_null_header);
  RUN_TEST(test_parse_arp_short_header);
  RUN_TEST(test_parse_arp_zero_length);
  RUN_TEST(test_parse_arp_incomplete_fixed_header);
  RUN_TEST(test_parse_arp_invalid_hardware_type);
  RUN_TEST(test_parse_arp_invalid_protocol_type);
  RUN_TEST(test_parse_arp_invalid_hardware_len);
  RUN_TEST(test_parse_arp_invalid_protocol_len);
  RUN_TEST(test_parse_arp_padding);
  RUN_TEST(test_parse_arp_ip_boundaries);
  RUN_TEST(test_parse_arp_preserve_header_on_failure);
  RUN_TEST(test_parse_ipv4_valid_header);
  RUN_TEST(test_parse_ipv4_null_data);
  RUN_TEST(test_parse_ipv4_null_header);
  RUN_TEST(test_parse_ipv4_short_header);
  RUN_TEST(test_parse_ipv4_zero_length);
  RUN_TEST(test_parse_ipv4_truncated_minimum_header);
  RUN_TEST(test_parse_ipv4_invalid_version);
  RUN_TEST(test_parse_ipv4_invalid_ihl);
  RUN_TEST(test_parse_ipv4_zero_ihl);
  RUN_TEST(test_parse_ipv4_incomplete_options);
  RUN_TEST(test_parse_ipv4_truncated_options);
  RUN_TEST(test_parse_ipv4_total_length_too_small);
  RUN_TEST(test_parse_ipv4_zero_total_length);
  RUN_TEST(test_parse_ipv4_total_length_smaller_than_options_header);
  RUN_TEST(test_parse_ipv4_total_length_exceeds_capture);
  RUN_TEST(test_parse_ipv4_snaplen);
  RUN_TEST(test_parse_ipv4_with_options);
  RUN_TEST(test_parse_ipv4_minimum_header);
  RUN_TEST(test_parse_ipv4_maximum_header);
  RUN_TEST(test_parse_ipv4_ethernet_padding);
  RUN_TEST(test_parse_ipv4_more_fragments);
  RUN_TEST(test_parse_ipv4_fragment_offset);
  RUN_TEST(test_parse_ipv4_unknown_protocol);
  RUN_TEST(test_parse_ipv4_invalid_checksum);
  RUN_TEST(test_parse_ipv4_ip_boundaries);
  RUN_TEST(test_parse_ipv4_maximum_total_length);
  RUN_TEST(test_parse_ipv4_preserve_header_on_failure);
  RUN_TEST(test_parse_tcp_valid_header);
  RUN_TEST(test_parse_tcp_null_data);
  RUN_TEST(test_parse_tcp_null_header);
  RUN_TEST(test_parse_tcp_short_header);
  RUN_TEST(test_parse_tcp_zero_length);
  RUN_TEST(test_parse_tcp_incomplete_fixed_header);
  RUN_TEST(test_parse_tcp_invalid_data_offset);
  RUN_TEST(test_parse_tcp_zero_data_offset);
  RUN_TEST(test_parse_tcp_incomplete_options);
  RUN_TEST(test_parse_tcp_missing_options);
  RUN_TEST(test_parse_tcp_incomplete_maximum_header);
  RUN_TEST(test_parse_tcp_with_options);
  RUN_TEST(test_parse_tcp_options_no_payload);
  RUN_TEST(test_parse_tcp_maximum_header);
  RUN_TEST(test_parse_tcp_with_payload);
  RUN_TEST(test_parse_tcp_no_flags);
  RUN_TEST(test_parse_tcp_all_flags);
  RUN_TEST(test_parse_tcp_data_offset_lower_bits);
  RUN_TEST(test_parse_tcp_sequence_ack_boundaries);
  RUN_TEST(test_parse_tcp_port_boundaries);
  RUN_TEST(test_parse_tcp_zero_window);
  RUN_TEST(test_parse_tcp_maximum_window);
  RUN_TEST(test_parse_tcp_urgent_pointer);
  RUN_TEST(test_parse_tcp_zero_checksum);
  RUN_TEST(test_parse_tcp_preserve_header_on_failure);
  RUN_TEST(test_parse_udp_valid_header);
  RUN_TEST(test_parse_udp_null_data);
  RUN_TEST(test_parse_udp_null_header);
  RUN_TEST(test_parse_udp_short_header);
  RUN_TEST(test_parse_udp_zero_captured_length);
  RUN_TEST(test_parse_udp_incomplete_header);
  RUN_TEST(test_parse_udp_length_too_small);
  RUN_TEST(test_parse_udp_zero_length_field);
  RUN_TEST(test_parse_udp_length_exceeds_ip_payload);
  RUN_TEST(test_parse_udp_ip_payload_too_small);
  RUN_TEST(test_parse_udp_zero_ip_payload);
  RUN_TEST(test_parse_udp_minimum_length);
  RUN_TEST(test_parse_udp_snaplen);
  RUN_TEST(test_parse_udp_snaplen_header_only);
  RUN_TEST(test_parse_udp_snaplen_invalid_length);
  RUN_TEST(test_parse_udp_length_less_than_ip_payload);
  RUN_TEST(test_parse_udp_zero_checksum);
  RUN_TEST(test_parse_udp_maximum_checksum);
  RUN_TEST(test_parse_udp_nonzero_checksum);
  RUN_TEST(test_parse_udp_port_boundaries);
  RUN_TEST(test_parse_udp_maximum_ipv4_udp_length);
  RUN_TEST(test_parse_udp_length_field_over_ipv4_limit);
  RUN_TEST(test_parse_udp_odd_payload_length);
  RUN_TEST(test_parse_udp_preserve_header_on_failure);
  RUN_TEST(test_ipv4_is_fragment_null_header);
  RUN_TEST(test_ipv4_is_fragment_unfragmented);
  RUN_TEST(test_ipv4_is_fragment_more_fragments);
  RUN_TEST(test_ipv4_is_fragment_nonzero_offset);
  RUN_TEST(test_ipv4_is_fragment_mf_and_offset);
  RUN_TEST(test_ipv4_is_fragment_dont_fragment);
  RUN_TEST(test_ipv4_is_fragment_reserved_flag);
  RUN_TEST(test_ipv4_is_fragment_minimum_offset);
  RUN_TEST(test_ipv4_is_fragment_maximum_offset);
  RUN_TEST(test_ipv4_is_fragment_df_and_offset);
  RUN_TEST(test_ipv4_is_fragment_all_bits_set);
  RUN_TEST(test_ipv4_is_fragment_preserve_header);
  RUN_TEST(test_internet_checksum_null_data);
  RUN_TEST(test_internet_checksum_null_zero_length);
  RUN_TEST(test_internet_checksum_zero_length);
  RUN_TEST(test_internet_checksum_single_zero_byte);
  RUN_TEST(test_internet_checksum_single_byte);
  RUN_TEST(test_internet_checksum_single_maximum_byte);
  RUN_TEST(test_internet_checksum_single_word);
  RUN_TEST(test_internet_checksum_even_length);
  RUN_TEST(test_internet_checksum_odd_length);
  RUN_TEST(test_internet_checksum_all_zeros_even);
  RUN_TEST(test_internet_checksum_all_zeros_odd);
  RUN_TEST(test_internet_checksum_maximum_word);
  RUN_TEST(test_internet_checksum_all_ones_even);
  RUN_TEST(test_internet_checksum_carry);
  RUN_TEST(test_internet_checksum_repeated_carry);
  RUN_TEST(test_internet_checksum_odd_length_carry);
  RUN_TEST(test_internet_checksum_rfc1071_example);
  RUN_TEST(test_internet_checksum_valid_checksum);
  RUN_TEST(test_internet_checksum_invalid_checksum);
  RUN_TEST(test_internet_checksum_corrupted_data);
  RUN_TEST(test_internet_checksum_generate_and_verify);
  RUN_TEST(test_internet_checksum_preserve_data);
  RUN_TEST(test_internet_checksum_ignore_extra_bytes);
  RUN_TEST(test_internet_checksum_large_input);
  RUN_TEST(test_ipv4_checksum_valid_correct_checksum);
  RUN_TEST(test_ipv4_checksum_valid_incorrect_checksum);
  RUN_TEST(test_ipv4_checksum_valid_null_data);
  RUN_TEST(test_ipv4_checksum_valid_header_too_small);
  RUN_TEST(test_ipv4_checksum_valid_zero_header_length);
  RUN_TEST(test_ipv4_checksum_valid_small_aligned_header);
  RUN_TEST(test_ipv4_checksum_valid_header_too_large);
  RUN_TEST(test_ipv4_checksum_valid_header_above_maximum);
  RUN_TEST(test_ipv4_checksum_valid_header_size_max);
  RUN_TEST(test_ipv4_checksum_valid_unaligned_header);
  RUN_TEST(test_ipv4_checksum_valid_unaligned_maximum);
  RUN_TEST(test_ipv4_checksum_valid_incomplete_header);
  RUN_TEST(test_ipv4_checksum_valid_zero_captured_length);
  RUN_TEST(test_ipv4_checksum_valid_incomplete_options);
  RUN_TEST(test_ipv4_checksum_valid_incomplete_maximum);
  RUN_TEST(test_ipv4_checksum_valid_with_options);
  RUN_TEST(test_ipv4_checksum_valid_corrupted_options);
  RUN_TEST(test_ipv4_checksum_valid_maximum_header);
  RUN_TEST(test_ipv4_checksum_valid_ignore_payload);
  RUN_TEST(test_ipv4_checksum_valid_snaplen);
  RUN_TEST(test_ipv4_checksum_valid_ignore_padding);
  RUN_TEST(test_ipv4_checksum_valid_corrupted_header);
  RUN_TEST(test_ipv4_checksum_valid_zero_checksum);
  RUN_TEST(test_ipv4_checksum_valid_correct_zero_checksum);
  RUN_TEST(test_ipv4_checksum_valid_generated_checksum);
  RUN_TEST(test_ipv4_checksum_valid_preserve_data);
  RUN_TEST(test_transport_checksum_tcp_valid);
  RUN_TEST(test_transport_checksum_tcp_invalid);
  RUN_TEST(test_transport_checksum_udp_valid);
  RUN_TEST(test_transport_checksum_udp_invalid);
  RUN_TEST(test_transport_checksum_null_data);
  RUN_TEST(test_transport_checksum_invalid_protocol);
  RUN_TEST(test_transport_checksum_tcp_short_segment);
  RUN_TEST(test_transport_checksum_tcp_zero_length);
  RUN_TEST(test_transport_checksum_udp_short_segment);
  RUN_TEST(test_transport_checksum_udp_zero_length);
  RUN_TEST(test_transport_checksum_udp_none);
  RUN_TEST(test_transport_checksum_tcp_zero_invalid);
  RUN_TEST(test_transport_checksum_tcp_zero_valid);
  RUN_TEST(test_transport_checksum_tcp_partial);
  RUN_TEST(test_transport_checksum_udp_partial);
  RUN_TEST(test_transport_checksum_udp_partial_none);
  RUN_TEST(test_transport_checksum_tcp_odd_length);
  RUN_TEST(test_transport_checksum_udp_odd_length);
  RUN_TEST(test_transport_checksum_udp_minimum_length);
  RUN_TEST(test_transport_checksum_invalid_source_ip);
  RUN_TEST(test_transport_checksum_invalid_destination_ip);
  RUN_TEST(test_transport_checksum_protocol_mismatch);
  RUN_TEST(test_transport_checksum_length_mismatch);
  RUN_TEST(test_transport_checksum_tcp_corrupted_payload);
  RUN_TEST(test_transport_checksum_udp_corrupted_payload);
  RUN_TEST(test_transport_checksum_tcp_ignore_padding);
  RUN_TEST(test_transport_checksum_udp_ignore_padding);
  RUN_TEST(test_transport_checksum_odd_length_ignore_extra);
  RUN_TEST(test_transport_checksum_repeated_carry);
  RUN_TEST(test_transport_checksum_udp_invalid_length_none);
  RUN_TEST(test_transport_checksum_zero_captured_length);
  RUN_TEST(test_transport_checksum_preserve_data);
  RUN_TEST(test_checksum_status_string_ok);
  RUN_TEST(test_checksum_status_string_bad);
  RUN_TEST(test_checksum_status_string_none);
  RUN_TEST(test_checksum_status_string_partial);
  RUN_TEST(test_checksum_status_string_unknown);
  RUN_TEST(test_format_mac_valid);
  RUN_TEST(test_format_mac_null_mac);
  RUN_TEST(test_format_mac_null_out);
  RUN_TEST(test_format_mac_short_mac);
  RUN_TEST(test_format_mac_long_mac);
  RUN_TEST(test_format_mac_zero_mac_length);
  RUN_TEST(test_format_mac_short_output);
  RUN_TEST(test_format_mac_zero_output_length);
  RUN_TEST(test_format_mac_single_byte_output);
  RUN_TEST(test_format_mac_exact_output_size);
  RUN_TEST(test_format_mac_large_output);
  RUN_TEST(test_format_mac_leading_zeros);
  RUN_TEST(test_format_mac_lowercase);
  RUN_TEST(test_format_mac_all_zeros);
  RUN_TEST(test_format_mac_broadcast);
  RUN_TEST(test_format_mac_separators);
  RUN_TEST(test_format_mac_preserve_output_null_mac);
  RUN_TEST(test_format_mac_preserve_output_invalid_mac_length);
  RUN_TEST(test_format_mac_preserve_output_short_buffer);
  RUN_TEST(test_format_mac_preserve_input);
  RUN_TEST(test_format_ip_valid);
  RUN_TEST(test_format_ip_null_out);
  RUN_TEST(test_format_ip_short_output);
  RUN_TEST(test_format_ip_zero_output_length);
  RUN_TEST(test_format_ip_single_byte_output);
  RUN_TEST(test_format_ip_exact_output_size);
  RUN_TEST(test_format_ip_large_output);
  RUN_TEST(test_format_ip_all_zeros);
  RUN_TEST(test_format_ip_broadcast);
  RUN_TEST(test_format_ip_byte_order);
  RUN_TEST(test_format_ip_high_byte_values);
  RUN_TEST(test_format_ip_first_octet);
  RUN_TEST(test_format_ip_second_octet);
  RUN_TEST(test_format_ip_third_octet);
  RUN_TEST(test_format_ip_fourth_octet);
  RUN_TEST(test_format_ip_no_leading_zeros);
  RUN_TEST(test_format_ip_decimal_boundaries);
  RUN_TEST(test_format_ip_loopback);
  RUN_TEST(test_format_ip_multicast);
  RUN_TEST(test_format_ip_short_string_termination);
  RUN_TEST(test_format_ip_short_address_small_buffer);
  RUN_TEST(test_format_ip_preserve_output_short_buffer);
  RUN_TEST(test_format_ip_preserve_output_zero_length);
  RUN_TEST(test_format_ip_reuse_output);
  RUN_TEST(test_format_tcp_flags_null_out);
  RUN_TEST(test_format_tcp_flags_short_output);
  RUN_TEST(test_format_tcp_flags_zero_output_length);
  RUN_TEST(test_format_tcp_flags_single_byte_output);
  RUN_TEST(test_format_tcp_flags_none);
  RUN_TEST(test_format_tcp_flags_fin);
  RUN_TEST(test_format_tcp_flags_syn);
  RUN_TEST(test_format_tcp_flags_rst);
  RUN_TEST(test_format_tcp_flags_psh);
  RUN_TEST(test_format_tcp_flags_urg);
  RUN_TEST(test_format_tcp_flags_ece);
  RUN_TEST(test_format_tcp_flags_cwr);
  RUN_TEST(test_format_tcp_flags_ack);
  RUN_TEST(test_format_tcp_flags_all);
  RUN_TEST(test_format_tcp_flags_syn_ack);
  RUN_TEST(test_format_tcp_flags_fin_ack);
  RUN_TEST(test_format_tcp_flags_psh_ack);
  RUN_TEST(test_format_tcp_flags_rst_ack);
  RUN_TEST(test_format_tcp_flags_urg_ack);
  RUN_TEST(test_format_tcp_flags_ack_last);
  RUN_TEST(test_format_tcp_flags_mixed_order);
  RUN_TEST(test_format_tcp_flags_all_except_ack);
  RUN_TEST(test_format_tcp_flags_exact_output_size);
  RUN_TEST(test_format_tcp_flags_large_output);
  RUN_TEST(test_format_tcp_flags_single_flag_termination);
  RUN_TEST(test_format_tcp_flags_none_termination);
  RUN_TEST(test_format_tcp_flags_single_flag_small_buffer);
  RUN_TEST(test_format_tcp_flags_none_small_buffer);
  RUN_TEST(test_format_tcp_flags_preserve_output_short_buffer);
  RUN_TEST(test_format_tcp_flags_preserve_output_zero_length);
  RUN_TEST(test_format_tcp_flags_reuse_output);
  RUN_TEST(test_decode_frame_null_data);
  RUN_TEST(test_decode_frame_null_decoded);
  RUN_TEST(test_decode_frame_invalid_lengths);
  RUN_TEST(test_decode_frame_malformed_ethernet);
  RUN_TEST(test_decode_frame_empty_ethernet);
  RUN_TEST(test_decode_frame_other_ethertype);
  RUN_TEST(test_decode_frame_ethertype_leading_zeros);
  RUN_TEST(test_decode_frame_arp_request);
  RUN_TEST(test_decode_frame_arp_reply);
  RUN_TEST(test_decode_frame_arp_unknown_opcode);
  RUN_TEST(test_decode_frame_arp_short_header);
  RUN_TEST(test_decode_frame_arp_invalid_hardware_type);
  RUN_TEST(test_decode_frame_arp_invalid_protocol_type);
  RUN_TEST(test_decode_frame_arp_invalid_hardware_len);
  RUN_TEST(test_decode_frame_arp_invalid_protocol_len);
  RUN_TEST(test_decode_frame_arp_padding);
  RUN_TEST(test_decode_frame_ipv4_short_header);
  RUN_TEST(test_decode_frame_ipv4_invalid_version);
  RUN_TEST(test_decode_frame_ipv4_invalid_ihl);
  RUN_TEST(test_decode_frame_ipv4_incomplete_options);
  RUN_TEST(test_decode_frame_ipv4_total_length_too_small);
  RUN_TEST(test_decode_frame_ipv4_total_length_exceeds_capture);
  RUN_TEST(test_decode_frame_ipv4_bad_checksum);
  RUN_TEST(test_decode_frame_ipv4_more_fragments);
  RUN_TEST(test_decode_frame_ipv4_fragment_offset);
  RUN_TEST(test_decode_frame_ipv4_bad_checksum_fragment);
  RUN_TEST(test_decode_frame_fragment_before_transport);
  RUN_TEST(test_decode_frame_ipv4_other_protocol);
  RUN_TEST(test_decode_frame_tcp_valid);
  RUN_TEST(test_decode_frame_tcp_bad_checksum);
  RUN_TEST(test_decode_frame_tcp_odd_payload);
  RUN_TEST(test_decode_frame_tcp_partial);
  RUN_TEST(test_decode_frame_tcp_short_header);
  RUN_TEST(test_decode_frame_tcp_invalid_data_offset);
  RUN_TEST(test_decode_frame_tcp_incomplete_options);
  RUN_TEST(test_decode_frame_tcp_with_options);
  RUN_TEST(test_decode_frame_tcp_padding);
  RUN_TEST(test_decode_frame_tcp_padding_short_header);
  RUN_TEST(test_decode_frame_tcp_all_flags);
  RUN_TEST(test_decode_frame_tcp_no_flags);
  RUN_TEST(test_decode_frame_udp_valid);
  RUN_TEST(test_decode_frame_udp_bad_checksum);
  RUN_TEST(test_decode_frame_udp_no_checksum);
  RUN_TEST(test_decode_frame_udp_partial);
  RUN_TEST(test_decode_frame_udp_partial_none);
  RUN_TEST(test_decode_frame_udp_short_header);
  RUN_TEST(test_decode_frame_udp_length_too_small);
  RUN_TEST(test_decode_frame_udp_length_exceeds_ip_payload);
  RUN_TEST(test_decode_frame_udp_odd_payload);
  RUN_TEST(test_decode_frame_udp_empty_payload);
  RUN_TEST(test_decode_frame_udp_padding);
  RUN_TEST(test_decode_frame_udp_length_less_than_ip_payload);
  RUN_TEST(test_decode_frame_udp_padding_short_header);
  RUN_TEST(test_decode_frame_preserve_output);
  RUN_TEST(test_decode_frame_reset_flow);
  RUN_TEST(test_decode_frame_malformed_reset_flow);
  RUN_TEST(test_decode_frame_preserve_input);
  RUN_TEST(test_endpoint_equal_identical);
  RUN_TEST(test_endpoint_equal_different_ip);
  RUN_TEST(test_endpoint_equal_different_port);
  RUN_TEST(test_endpoint_equal_both_different);
  RUN_TEST(test_endpoint_equal_min_values);
  RUN_TEST(test_endpoint_equal_max_values);
  RUN_TEST(test_endpoint_equal_ip_boundaries);
  RUN_TEST(test_endpoint_equal_port_boundaries);
  RUN_TEST(test_endpoint_equal_different_first_octet);
  RUN_TEST(test_endpoint_equal_different_second_octet);
  RUN_TEST(test_endpoint_equal_different_third_octet);
  RUN_TEST(test_endpoint_equal_different_fourth_octet);
  RUN_TEST(test_endpoint_equal_port_upper_byte);
  RUN_TEST(test_endpoint_equal_symmetric_true);
  RUN_TEST(test_endpoint_equal_symmetric_false);
  RUN_TEST(test_endpoint_equal_self);
  RUN_TEST(test_flow_matches_null_flow);
  RUN_TEST(test_flow_matches_protocol_mismatch);
  RUN_TEST(test_flow_matches_reverse_protocol_mismatch);
  RUN_TEST(test_flow_matches_udp_protocol_mismatch);
  RUN_TEST(test_flow_matches_forward);
  RUN_TEST(test_flow_matches_reverse);
  RUN_TEST(test_flow_matches_forward_partial);
  RUN_TEST(test_flow_matches_forward_different_source);
  RUN_TEST(test_flow_matches_reverse_partial);
  RUN_TEST(test_flow_matches_reverse_different_destination);
  RUN_TEST(test_flow_matches_neither_endpoint);
  RUN_TEST(test_flow_matches_different_source_port);
  RUN_TEST(test_flow_matches_different_destination_port);
  RUN_TEST(test_flow_matches_both_ports_different);
  RUN_TEST(test_flow_matches_different_source_ip);
  RUN_TEST(test_flow_matches_different_destination_ip);
  RUN_TEST(test_flow_matches_both_ips_different);
  RUN_TEST(test_flow_matches_udp_forward);
  RUN_TEST(test_flow_matches_udp_reverse);
  RUN_TEST(test_flow_matches_udp_no_match);
  RUN_TEST(test_flow_matches_both_endpoint_a);
  RUN_TEST(test_flow_matches_both_endpoint_b);
  RUN_TEST(test_flow_matches_identical_endpoints);
  RUN_TEST(test_flow_matches_identical_endpoints_partial);
  RUN_TEST(test_flow_matches_same_ip_forward);
  RUN_TEST(test_flow_matches_same_ip_reverse);
  RUN_TEST(test_flow_matches_same_port_forward);
  RUN_TEST(test_flow_matches_same_port_reverse);
  RUN_TEST(test_flow_matches_boundary_values_forward);
  RUN_TEST(test_flow_matches_boundary_values_reverse);
  RUN_TEST(test_flow_matches_zero_counters);
  RUN_TEST(test_flow_matches_max_counters);
  RUN_TEST(test_flow_matches_preserve_flow);
  RUN_TEST(test_flow_table_create_success);
  RUN_TEST(test_flow_table_create_empty_count);
  RUN_TEST(test_flow_table_create_empty_entries);
  RUN_TEST(test_flow_table_create_multiple);
  RUN_TEST(test_flow_table_create_after_destroy);
  RUN_TEST(test_flow_table_create_independent);
  RUN_TEST(test_flow_table_destroy_null_pointer);
  RUN_TEST(test_flow_table_destroy_null_table);
  RUN_TEST(test_flow_table_destroy_empty);
  RUN_TEST(test_flow_table_destroy_twice);
  RUN_TEST(test_flow_table_destroy_multiple);
  RUN_TEST(test_flow_table_destroy_recreate);
  RUN_TEST(test_flow_table_destroy_single_flow);
  RUN_TEST(test_flow_table_destroy_multiple_flows);
  RUN_TEST(test_flow_table_destroy_expanded_table);
  RUN_TEST(test_flow_table_count_null);
  RUN_TEST(test_flow_table_count_empty);
  RUN_TEST(test_flow_table_count_destroyed);
  RUN_TEST(test_flow_table_count_single_flow);
  RUN_TEST(test_flow_table_count_multiple_flows);
  RUN_TEST(test_flow_table_count_existing_flow);
  RUN_TEST(test_flow_table_count_reverse_flow);
  RUN_TEST(test_flow_table_count_different_protocols);
  RUN_TEST(test_flow_table_count_capacity_growth);
  RUN_TEST(test_flow_table_count_independent_tables);
  RUN_TEST(test_flow_table_count_failed_add);
  RUN_TEST(test_flow_table_count_repeated_calls);
  RUN_TEST(test_flow_table_get_null_table);
  RUN_TEST(test_flow_table_get_empty_table);
  RUN_TEST(test_flow_table_get_empty_nonzero_index);
  RUN_TEST(test_flow_table_get_max_index);
  RUN_TEST(test_flow_table_get_destroyed);
  RUN_TEST(test_flow_table_get_single_flow);
  RUN_TEST(test_flow_table_get_udp_flow);
  RUN_TEST(test_flow_table_get_multiple_flows);
  RUN_TEST(test_flow_table_get_index_equal_count);
  RUN_TEST(test_flow_table_get_index_greater_count);
  RUN_TEST(test_flow_table_get_unused_capacity);
  RUN_TEST(test_flow_table_get_last_valid_index);
  RUN_TEST(test_flow_table_get_updated_counters);
  RUN_TEST(test_flow_table_get_bidirectional);
  RUN_TEST(test_flow_table_get_different_protocols);
  RUN_TEST(test_flow_table_get_capacity_growth);
  RUN_TEST(test_flow_table_get_endpoint_boundaries);
  RUN_TEST(test_flow_table_get_independent_tables);
  RUN_TEST(test_flow_table_get_repeated);
  RUN_TEST(test_flow_table_add_null_table);
  RUN_TEST(test_flow_table_add_invalid_protocol);
  RUN_TEST(test_flow_table_add_invalid_protocol_populated);
  RUN_TEST(test_flow_table_add_first_tcp);
  RUN_TEST(test_flow_table_add_first_udp);
  RUN_TEST(test_flow_table_add_existing_forward);
  RUN_TEST(test_flow_table_add_existing_reverse);
  RUN_TEST(test_flow_table_add_udp_bidirectional);
  RUN_TEST(test_flow_table_add_available_capacity);
  RUN_TEST(test_flow_table_add_different_protocols);
  RUN_TEST(test_flow_table_add_different_source_ip);
  RUN_TEST(test_flow_table_add_different_destination_ip);
  RUN_TEST(test_flow_table_add_different_source_port);
  RUN_TEST(test_flow_table_add_different_destination_port);
  RUN_TEST(test_flow_table_add_match_later_entry);
  RUN_TEST(test_flow_table_add_fill_initial_capacity);
  RUN_TEST(test_flow_table_add_capacity_growth);
  RUN_TEST(test_flow_table_add_multiple_expansions);
  RUN_TEST(test_flow_table_add_update_full_table);
  RUN_TEST(test_flow_table_add_preserve_order);
  RUN_TEST(test_flow_table_add_zero_length);
  RUN_TEST(test_flow_table_add_zero_length_update);
  RUN_TEST(test_flow_table_add_max_length);
  RUN_TEST(test_flow_table_add_bytes_exceed_uint32);
  RUN_TEST(test_flow_table_add_endpoint_boundaries);
  RUN_TEST(test_flow_table_add_identical_endpoints);
  RUN_TEST(test_flow_table_add_packet_overflow);
  RUN_TEST(test_flow_table_add_packet_counter_boundary);
  RUN_TEST(test_flow_table_add_byte_overflow);
  RUN_TEST(test_flow_table_add_byte_counter_boundary);
  RUN_TEST(test_flow_table_add_max_bytes_zero_length);
  RUN_TEST(test_flow_table_add_independent_tables);
  RUN_TEST(test_flow_table_next_capacity_null_output);
  RUN_TEST(test_flow_table_next_capacity_initial);
  RUN_TEST(test_flow_table_next_capacity_double);
  RUN_TEST(test_flow_table_next_capacity_doubling_overflow);
  RUN_TEST(test_flow_table_next_capacity_allocation_overflow);
  RUN_TEST(test_flow_table_next_capacity_max_safe);
  RUN_TEST(test_flow_table_next_capacity_above_safe_limit);
  RUN_TEST(test_flow_table_next_capacity_preserve_output);
  RUN_TEST(test_flow_table_print_null_table);
  RUN_TEST(test_flow_table_print_null_output);
  RUN_TEST(test_flow_table_print_both_null);
  RUN_TEST(test_flow_table_print_empty);
  RUN_TEST(test_flow_table_print_single_tcp);
  RUN_TEST(test_flow_table_print_single_udp);
  RUN_TEST(test_flow_table_print_multiple_tcp);
  RUN_TEST(test_flow_table_print_multiple_udp);
  RUN_TEST(test_flow_table_print_mixed_protocols);
  RUN_TEST(test_flow_table_print_aggregated_counters);
  RUN_TEST(test_flow_table_print_bidirectional_tcp);
  RUN_TEST(test_flow_table_print_bidirectional_udp);
  RUN_TEST(test_flow_table_print_original_direction);
  RUN_TEST(test_flow_table_print_preserve_order);
  RUN_TEST(test_flow_table_print_min_endpoint);
  RUN_TEST(test_flow_table_print_max_endpoint);
  RUN_TEST(test_flow_table_print_zero_bytes);
  RUN_TEST(test_flow_table_print_large_byte_count);
  RUN_TEST(test_flow_table_print_max_counters);
  RUN_TEST(test_flow_table_print_capacity_growth);
  RUN_TEST(test_flow_table_print_preserve_table);
  RUN_TEST(test_flow_table_print_repeated);
  RUN_TEST(test_flow_table_print_output_failure);
  RUN_TEST(test_frame_elapsed_us_identical);
  RUN_TEST(test_frame_elapsed_us_zero);
  RUN_TEST(test_frame_elapsed_us_positive_microseconds);
  RUN_TEST(test_frame_elapsed_us_negative_microseconds);
  RUN_TEST(test_frame_elapsed_us_one_second);
  RUN_TEST(test_frame_elapsed_us_multiple_seconds);
  RUN_TEST(test_frame_elapsed_us_both_increase);
  RUN_TEST(test_frame_elapsed_us_rollover);
  RUN_TEST(test_frame_elapsed_us_one_microsecond);
  RUN_TEST(test_frame_elapsed_us_one_microsecond_rollover);
  RUN_TEST(test_frame_elapsed_us_negative_one_microsecond);
  RUN_TEST(test_frame_elapsed_us_negative_rollover_one);
  RUN_TEST(test_frame_elapsed_us_negative_second);
  RUN_TEST(test_frame_elapsed_us_negative_multiple_seconds);
  RUN_TEST(test_frame_elapsed_us_both_decrease);
  RUN_TEST(test_frame_elapsed_us_negative_seconds_positive_usec);
  RUN_TEST(test_frame_elapsed_us_exceeds_int32);
  RUN_TEST(test_frame_elapsed_us_exceeds_uint32);
  RUN_TEST(test_frame_elapsed_us_below_int32_min);
  RUN_TEST(test_frame_elapsed_us_max_seconds);
  RUN_TEST(test_frame_elapsed_us_min_seconds);
  RUN_TEST(test_frame_elapsed_us_max_timestamp);
  RUN_TEST(test_frame_elapsed_us_min_timestamp);
  RUN_TEST(test_frame_elapsed_us_identical_max);
  RUN_TEST(test_frame_elapsed_us_max_seconds_rollover);
  RUN_TEST(test_frame_elapsed_us_max_input);
  RUN_TEST(test_frame_elapsed_us_min_input);
  RUN_TEST(test_process_capture_null_data);
  RUN_TEST(test_process_capture_null_output);
  RUN_TEST(test_process_capture_null_error);
  RUN_TEST(test_process_capture_all_null);
  RUN_TEST(test_process_capture_zero_length);
  RUN_TEST(test_process_capture_short_header);
  RUN_TEST(test_process_capture_invalid_magic);
  RUN_TEST(test_process_capture_pcapng);
  RUN_TEST(test_process_capture_invalid_version);
  RUN_TEST(test_process_capture_invalid_link_type);
  RUN_TEST(test_process_capture_empty_normal);
  RUN_TEST(test_process_capture_empty_summary);
  RUN_TEST(test_process_capture_single_ethernet);
  RUN_TEST(test_process_capture_single_arp);
  RUN_TEST(test_process_capture_single_tcp);
  RUN_TEST(test_process_capture_single_udp);
  RUN_TEST(test_process_capture_summary_tcp);
  RUN_TEST(test_process_capture_summary_udp);
  RUN_TEST(test_process_capture_summary_no_flows);
  RUN_TEST(test_process_capture_aggregate_tcp);
  RUN_TEST(test_process_capture_bidirectional_tcp);
  RUN_TEST(test_process_capture_mixed_frames);
  RUN_TEST(test_process_capture_zero_first_timestamp);
  RUN_TEST(test_process_capture_timestamp_rollover);
  RUN_TEST(test_process_capture_negative_timestamp);
  RUN_TEST(test_process_capture_identical_timestamps);
  RUN_TEST(test_process_capture_malformed_ethernet);
  RUN_TEST(test_process_capture_zero_length_frame);
  RUN_TEST(test_process_capture_malformed_arp);
  RUN_TEST(test_process_capture_malformed_ipv4);
  RUN_TEST(test_process_capture_continue_after_malformed);
  RUN_TEST(test_process_capture_bad_tcp_checksum);
  RUN_TEST(test_process_capture_bad_ipv4_checksum);
  RUN_TEST(test_process_capture_udp_no_checksum);
  RUN_TEST(test_process_capture_snaplen_truncated);
  RUN_TEST(test_process_capture_original_length);
  RUN_TEST(test_process_capture_short_record_header);
  RUN_TEST(test_process_capture_short_record_data);
  RUN_TEST(test_process_capture_invalid_record_length);
  RUN_TEST(test_process_capture_error_after_valid_frame);
  RUN_TEST(test_process_capture_error_summary_only);
  RUN_TEST(test_process_capture_error_frame_number);
  RUN_TEST(test_process_capture_big_endian);
  RUN_TEST(test_process_capture_frame_output_failure);
  RUN_TEST(test_process_capture_separator_output_failure);
  RUN_TEST(test_process_capture_summary_output_failure);
  return UNITY_END();
}
