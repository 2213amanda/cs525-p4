#include <stdlib.h>
#include <stdio.h>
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
  return UNITY_END();
}
