#ifndef LAB_H
#define LAB_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <stdio.h>

/* ============================================================
 * Constants
 * ============================================================ */

/* Pcap constants */
#define PCAP_MAGIC           0xa1b2c3d4
#define PCAPNG_MAGIC         0x0a0d0d0a
#define PCAP_HEADER_LEN      24
#define PCAP_RECORD_LEN      16
#define PCAP_MAJOR_VERSION   2
#define PCAP_LINK_ETHERNET   1

/* Header lengths in bytes */
#define ETHERNET_HEADER_LEN  14
#define ARP_HEADER_LEN       28
#define IPV4_MIN_HEADER_LEN  20
#define TCP_MIN_HEADER_LEN   20
#define UDP_HEADER_LEN       8
#define MAC_ADDR_LEN         6

/* Ethernet types */
#define ETHERTYPE_IPV4       0x0800
#define ETHERTYPE_ARP        0x0806

/* ARP constants */
#define ARP_HW_ETHERNET      1
#define ARP_REQUEST          1
#define ARP_REPLY            2

/* IPv4 protocol numbers */
#define PROTO_TCP            6
#define PROTO_UDP            17

/* IPv4 fragmentation masks */
#define IPV4_MORE_FRAGMENTS  0x2000
#define IPV4_FRAGMENT_OFFSET 0x1fff

/* TCP flags */
#define TCP_FIN              0x01
#define TCP_SYN              0x02
#define TCP_RST              0x04
#define TCP_PSH              0x08
#define TCP_ACK              0x10
#define TCP_URG              0x20
#define TCP_ECE              0x40
#define TCP_CWR              0x80

/* String buffer sizes, including the null terminator */
#define MAC_STR_LEN          18
#define IP_STR_LEN           16
#define TCP_FLAGS_STR_LEN    9
#define FRAME_DESC_LEN       256


/* ============================================================
 * Layer 1: Pcap Reader
 * ============================================================ */

/*
 * Byte order of the machine that created the pcap file.
 * Applies only to pcap file and record headers.
 * Ethernet frames always use network byte order.
 */
typedef enum {
    PCAP_LITTLE_ENDIAN,
    PCAP_BIG_ENDIAN
} pcap_byte_order_t;


/*
 * Possible results of opening a pcap file or reading a record.
 */
typedef enum {
    PCAP_OK = 0,
    PCAP_EOF,
    PCAP_ERR_INVALID_ARGUMENT,
    PCAP_ERR_SHORT_HEADER,
    PCAP_ERR_MAGIC,
    PCAP_ERR_PCAPNG,
    PCAP_ERR_VERSION,
    PCAP_ERR_LINK_TYPE,
    PCAP_ERR_SHORT_RECORD,
    PCAP_ERR_SHORT_DATA,
    PCAP_ERR_RECORD_LENGTH
} pcap_status_t;


/*
 * State of an in-memory pcap reader.
 *
 * The reader does not own the data buffer and does not allocate
 * or free memory. The caller must keep the buffer valid while
 * the reader is being used.
 */
typedef struct {
    const uint8_t *data;
    size_t length;
    size_t offset;

    pcap_byte_order_t byte_order;

    uint16_t major_version;
    uint16_t minor_version;

    uint32_t snaplen;
    uint32_t link_type;

    /* Number of records successfully read */
    size_t frame_number;
} pcap_reader_t;


/*
 * A single record extracted from a pcap file.
 *
 * data points into the original capture buffer.
 * captured_len is the number of bytes available in data.
 * original_len is the original frame length on the wire.
 */
typedef struct {
    uint32_t ts_sec;
    uint32_t ts_usec;
    uint32_t captured_len;
    uint32_t original_len;

    const uint8_t *data;
} pcap_record_t;


/*
 * Read an unsigned 16-bit integer from a byte buffer using
 * the specified byte order.
 *
 * Must construct the value using shifts and bitwise OR.
 * Must not read more than len bytes.
 *
 * Returns true on success, or false if the arguments are
 * invalid or fewer than 2 bytes are available.
 */
bool read_u16(const uint8_t *data,
              size_t len,
              pcap_byte_order_t byte_order,
              uint16_t *value);


/*
 * Read an unsigned 32-bit integer from a byte buffer using
 * the specified byte order.
 *
 * Must construct the value using shifts and bitwise OR.
 * Must not read more than len bytes.
 *
 * Returns true on success, or false if the arguments are
 * invalid or fewer than 4 bytes are available.
 */
bool read_u32(const uint8_t *data,
              size_t len,
              pcap_byte_order_t byte_order,
              uint32_t *value);


/*
 * Initialize a pcap reader using a capture already in memory.
 *
 * Validates:
 *   - Arguments
 *   - Minimum file header length
 *   - Magic number and byte order
 *   - Major version
 *   - Ethernet link type
 *
 * Detects pcapng files and returns a distinct error.
 *
 * On success, sets the reader offset to PCAP_HEADER_LEN
 * and initializes frame_number to zero.
 *
 * Returns PCAP_OK on success or the appropriate error status.
 */
pcap_status_t pcap_open(pcap_reader_t *reader,
                        const uint8_t *data,
                        size_t len);


/*
 * Read the next record from an initialized pcap reader.
 *
 * Validates that:
 *   - The complete record header is available.
 *   - Captured length does not exceed original length.
 *   - All captured frame bytes are available.
 *
 * On success, fills in record, advances the reader offset,
 * and increments the reader's frame number.
 *
 * On failure, does not advance the reader or increment
 * the frame number.
 *
 * Returns:
 *   PCAP_OK  - A record was successfully read.
 *   PCAP_EOF - The end of the capture was reached.
 *   Other    - The capture is malformed or arguments are invalid.
 */
pcap_status_t pcap_next(pcap_reader_t *reader,
                        pcap_record_t *record);


/*
 * Convert a pcap status code to a human-readable string.
 *
 * Returns a pointer to a constant string describing the status.
 * Returns an "unknown error" string for an unrecognized status.
 *
 * The returned string must not be modified or freed.
 */
const char *pcap_error(pcap_status_t status);


/* ============================================================
 * Layer 2: Header Parsers, Checksums, and Formatting
 * ============================================================ */

/*
 * All Ethernet, ARP, IPv4, TCP, and UDP header fields are
 * read in network byte order.
 *
 * Multi-byte integer fields in the parsed structures are
 * stored in host byte order.
 *
 * IPv4 addresses are represented as uint32_t values.
 * For example, 192.168.1.10 is represented as 0xc0a8010a.
 *
 * These structures represent decoded values, not the exact
 * memory layout of the headers on the wire.
 */


/*
 * Parsed Ethernet header.
 */
typedef struct {
    uint8_t dst_mac[MAC_ADDR_LEN];
    uint8_t src_mac[MAC_ADDR_LEN];

    uint16_t ethertype;
} ethernet_header_t;


/*
 * Parsed ARP header for IPv4 over Ethernet.
 */
typedef struct {
    uint16_t hardware_type;
    uint16_t protocol_type;

    uint8_t hardware_len;
    uint8_t protocol_len;

    uint16_t opcode;

    uint8_t sender_mac[MAC_ADDR_LEN];
    uint32_t sender_ip;

    uint8_t target_mac[MAC_ADDR_LEN];
    uint32_t target_ip;
} arp_header_t;


/*
 * Parsed IPv4 header.
 *
 * ihl is the raw Internet Header Length field in 32-bit words.
 * header_len is the actual header length in bytes.
 * total_len includes the IPv4 header and IPv4 payload.
 */
typedef struct {
    uint8_t version;
    uint8_t ihl;
    uint8_t header_len;

    uint8_t tos;
    uint16_t total_len;
    uint16_t identification;

    uint16_t flags_fragment;

    uint8_t ttl;
    uint8_t protocol;

    uint16_t checksum;

    uint32_t src_ip;
    uint32_t dst_ip;
} ipv4_header_t;


/*
 * Parsed TCP header.
 *
 * data_offset is the raw header length in 32-bit words.
 * header_len is the actual header length in bytes.
 *
 * Sequence, acknowledgment, and window fields contain
 * the raw values from the TCP header.
 */
typedef struct {
    uint16_t src_port;
    uint16_t dst_port;

    uint32_t seq;
    uint32_t ack;

    uint8_t data_offset;
    uint8_t header_len;
    uint8_t flags;

    uint16_t window;
    uint16_t checksum;
    uint16_t urgent_ptr;
} tcp_header_t;


/*
 * Parsed UDP header.
 *
 * length includes the 8-byte UDP header and UDP payload.
 */
typedef struct {
    uint16_t src_port;
    uint16_t dst_port;

    uint16_t length;
    uint16_t checksum;
} udp_header_t;


/*
 * Possible transport checksum results.
 */
typedef enum {
    CHECKSUM_OK,
    CHECKSUM_BAD,
    CHECKSUM_NONE,
    CHECKSUM_PARTIAL
} checksum_status_t;


/*
 * Parse an Ethernet header.
 *
 * data points to the beginning of the Ethernet frame.
 * len is the number of captured frame bytes.
 *
 * Validates that at least 14 bytes are available.
 * An unrecognized EtherType is not considered malformed.
 *
 * Returns true on success or false on failure.
 */
bool parse_ethernet(const uint8_t *data,
                    size_t len,
                    ethernet_header_t *header);


/*
 * Parse an ARP header.
 *
 * data points to the beginning of the ARP message,
 * immediately after the Ethernet header.
 *
 * Validates:
 *   - At least 28 bytes are available.
 *   - Hardware type is Ethernet (1).
 *   - Protocol type is IPv4 (0x0800).
 *   - Hardware address length is 6.
 *   - Protocol address length is 4.
 *
 * An unrecognized opcode is not considered malformed.
 *
 * Returns true on success or false on failure.
 */
bool parse_arp(const uint8_t *data,
               size_t len,
               arp_header_t *header);


/*
 * Parse an IPv4 header.
 *
 * data points to the beginning of the IPv4 datagram.
 * len is the number of captured bytes following Ethernet.
 * truncated indicates that captured_len < original_len.
 *
 * Validates:
 *   - At least 20 bytes are available.
 *   - Version is 4.
 *   - IHL is at least 5.
 *   - The complete IPv4 header is available.
 *   - Total length is at least the IPv4 header length.
 *   - Total length does not exceed captured bytes unless
 *     the frame was truncated by the capture.
 *
 * Does not validate the IPv4 checksum or reject fragments.
 * Those checks are performed separately during decoding.
 *
 * Returns true on success or false on failure.
 */
bool parse_ipv4(const uint8_t *data,
                size_t len,
                bool truncated,
                ipv4_header_t *header);


/*
 * Parse a TCP header.
 *
 * data points to the beginning of the TCP segment.
 * len is the number of captured TCP bytes, excluding
 * Ethernet padding and the IPv4 header.
 *
 * Validates:
 *   - At least 20 bytes are available.
 *   - Data offset is at least 5.
 *   - The complete TCP header is available.
 *
 * Does not require the entire TCP payload to be captured.
 * Does not validate the TCP checksum.
 *
 * Returns true on success or false on failure.
 */
bool parse_tcp(const uint8_t *data,
               size_t len,
               tcp_header_t *header);


/*
 * Parse a UDP header.
 *
 * data points to the beginning of the UDP datagram.
 * len is the number of captured UDP bytes, excluding
 * Ethernet padding and the IPv4 header.
 *
 * ip_payload_len is the IPv4 payload length according
 * to the IPv4 total length and header length fields.
 *
 * Validates:
 *   - At least 8 bytes are available.
 *   - UDP length is at least 8.
 *   - UDP length does not exceed the IPv4 payload length.
 *
 * Does not require the entire UDP payload to be captured.
 * Does not validate the UDP checksum.
 *
 * Returns true on success or false on failure.
 */
bool parse_udp(const uint8_t *data,
               size_t len,
               size_t ip_payload_len,
               udp_header_t *header);


/*
 * Determine whether an IPv4 datagram is fragmented.
 *
 * A datagram is considered fragmented when:
 *   - The More Fragments (MF) flag is set, or
 *   - The fragment offset is nonzero.
 *
 * The Don't Fragment (DF) flag does not indicate fragmentation.
 *
 * Returns true if fragmented or false otherwise.
 * Returns false if header is NULL.
 */
bool ipv4_is_fragment(const ipv4_header_t *header);


/*
 * Calculate the Internet checksum (RFC 1071).
 *
 * Interpret consecutive pairs of bytes as 16-bit
 * big-endian words and calculate their one's complement sum.
 *
 * If len is odd, pad the final byte with one zero byte
 * for the calculation only.
 *
 * Repeatedly fold carries into the lower 16 bits before
 * taking the one's complement of the result.
 *
 * The input buffer is not modified.
 *
 * Returns the calculated 16-bit checksum.
 * A valid header including its checksum produces 0x0000.
 * An empty buffer produces 0xffff.
 *
 * data must point to at least len bytes when len is nonzero.
 */
uint16_t internet_checksum(const uint8_t *data,
                           size_t len);


/*
 * Verify the IPv4 header checksum.
 *
 * data points to the beginning of the IPv4 header.
 * len is the number of available bytes.
 * header_len is the IPv4 header length in bytes.
 *
 * Includes any IPv4 options in the checksum calculation.
 *
 * Returns true if the checksum is valid.
 * Returns false if the checksum is invalid, the header
 * length is invalid, or insufficient bytes are available.
 */
bool ipv4_checksum_valid(const uint8_t *data,
                         size_t len,
                         size_t header_len);


/*
 * Verify a TCP or UDP checksum using the IPv4 pseudo header
 * and the complete transport segment.
 *
 * The pseudo header consists of:
 *   - Source IPv4 address (4 bytes)
 *   - Destination IPv4 address (4 bytes)
 *   - Zero byte (1 byte)
 *   - Protocol number (1 byte)
 *   - Transport segment length (2 bytes)
 *
 * data points to the beginning of the transport segment.
 * len is the captured transport length.
 * segment_len is the complete transport length according
 * to the protocol headers.
 * checksum is the raw TCP or UDP checksum field.
 *
 * For TCP, segment_len is the IPv4 payload length.
 * For UDP, segment_len is the UDP length field.
 *
 * Returns:
 *   CHECKSUM_NONE    - UDP checksum field is zero.
 *   CHECKSUM_PARTIAL - The complete segment is not captured.
 *   CHECKSUM_OK      - The checksum verifies.
 *   CHECKSUM_BAD     - The checksum does not verify or the
 *                      arguments are invalid.
 *
 * Does not allocate memory or modify the input segment.
 */
checksum_status_t transport_checksum(
    const uint8_t *data,
    size_t len,
    uint16_t segment_len,
    uint32_t src_ip,
    uint32_t dst_ip,
    uint8_t protocol,
    uint16_t checksum);


/*
 * Convert a checksum status to its required output string:
 *
 *   CHECKSUM_OK      -> "ok"
 *   CHECKSUM_BAD     -> "bad"
 *   CHECKSUM_NONE    -> "none"
 *   CHECKSUM_PARTIAL -> "partial"
 *
 * Returns a pointer to a constant string.
 * Returns "unknown" for an unrecognized status.
 */
const char *checksum_status_string(checksum_status_t status);


/*
 * Format a MAC address as six lowercase hexadecimal
 * pairs separated by colons.
 *
 * Example: 00:22:5f:4d:5e:6f
 *
 * mac_len must be at least MAC_ADDR_LEN.
 * out_len must be at least MAC_STR_LEN.
 *
 * Returns true on success or false if the arguments
 * are invalid or the output buffer is too small.
 */
bool format_mac(const uint8_t *mac,
                size_t mac_len,
                char *out,
                size_t out_len);


/*
 * Format an IPv4 address in dotted decimal notation.
 *
 * Example: 68.85.2.101
 *
 * The address is stored in host byte order.
 * out_len must be at least IP_STR_LEN.
 *
 * Returns true on success or false if the arguments
 * are invalid or the output buffer is too small.
 */
bool format_ip(uint32_t addr,
               char *out,
               size_t out_len);


/*
 * Format the TCP flags in the required order:
 *
 *   F S R P U E W .
 *
 * The ACK flag is represented by a period and is always
 * printed after the other flags.
 *
 * Examples:
 *   TCP_SYN           -> "S"
 *   TCP_SYN | TCP_ACK -> "S."
 *   TCP_ACK           -> "."
 *   0                 -> "none"
 *   0xff              -> "FSRPUEW."
 *
 * Does not include the surrounding square brackets.
 * out_len must be at least TCP_FLAGS_STR_LEN.
 *
 * Returns true on success or false if the arguments
 * are invalid or the output buffer is too small.
 */
bool format_tcp_flags(uint8_t flags,
                      char *out,
                      size_t out_len);


/* ============================================================
 * Layer 3: Decoding and Reporting
 * ============================================================ */

/*
 * A TCP or UDP endpoint consists of an IPv4 address
 * and a transport port number.
 */
typedef struct {
    uint32_t ip;
    uint16_t port;
} endpoint_t;


/*
 * A bidirectional TCP or UDP flow.
 *
 * Endpoint A is the source of the first packet observed.
 * Endpoint B is the destination of the first packet observed.
 *
 * packets counts all successfully decoded TCP or UDP frames,
 * regardless of their checksum status.
 *
 * bytes is the sum of the original frame lengths on the wire.
 */
typedef struct {
    uint8_t protocol;

    endpoint_t a;
    endpoint_t b;

    uint64_t packets;
    uint64_t bytes;
} flow_t;


/*
 * Opaque dynamically allocated flow table.
 *
 * Its implementation is defined in lab.c.
 * Flows are stored in the order they are first observed.
 */
typedef struct flow_table flow_table_t;


/*
 * Result of decoding a single Ethernet frame.
 *
 * description contains the required frame description,
 * without the frame number, timestamp, or trailing newline.
 *
 * has_flow is true only when the frame produces a TCP
 * or UDP description.
 *
 * protocol, src, and dst are meaningful only when
 * has_flow is true.
 */
typedef struct {
    char description[FRAME_DESC_LEN];

    bool has_flow;
    uint8_t protocol;

    endpoint_t src;
    endpoint_t dst;
} decoded_frame_t;


/*
 * Decode a single Ethernet frame.
 *
 * data points to the beginning of the Ethernet frame.
 * captured_len is the number of available frame bytes.
 * original_len is the original frame length on the wire.
 *
 * Processes headers in the following order:
 *   1. Ethernet
 *   2. ARP or IPv4
 *   3. IPv4 header checksum
 *   4. IPv4 fragmentation
 *   5. IPv4 protocol
 *   6. TCP or UDP
 *   7. Transport checksum
 *
 * Ignores Ethernet padding beyond the IPv4 total length.
 * Generates the description of the first problem found
 * when a frame is malformed.
 *
 * Does not print anything or update a flow table.
 *
 * Returns true if a description was successfully generated,
 * including descriptions of malformed frames.
 *
 * Returns false only for invalid function arguments or
 * a failure to generate the description.
 */
bool decode_frame(const uint8_t *data,
                  size_t captured_len,
                  uint32_t original_len,
                  decoded_frame_t *decoded);


/*
 * Compare two endpoints.
 *
 * Two endpoints are equal if both their IP addresses
 * and their port numbers are equal.
 *
 * Returns true if the endpoints match or false otherwise.
 */
bool endpoint_equal(endpoint_t a,
                    endpoint_t b);


/*
 * Determine whether a packet belongs to an existing flow.
 *
 * The protocol must match, and the packet endpoints
 * must match the flow endpoints in either direction:
 *
 *   src == A and dst == B
 *              OR
 *   src == B and dst == A
 *
 * Returns true if the packet belongs to the flow.
 * Returns false if it does not match or flow is NULL.
 */
bool flow_matches(const flow_t *flow,
                  uint8_t protocol,
                  endpoint_t src,
                  endpoint_t dst);


/*
 * Allocate and initialize an empty flow table.
 *
 * Returns a pointer to the new flow table on success.
 * Returns NULL if memory allocation fails.
 *
 * The caller is responsible for destroying the table.
 */
flow_table_t *flow_table_create(void);


/*
 * Release all memory associated with a flow table.
 *
 * Accepts a pointer to the table pointer so that the caller's
 * pointer can be set to NULL after the table is freed.
 *
 * Returns true if a table was successfully destroyed.
 * Returns false if table or *table is NULL.
 */
bool flow_table_destroy(flow_table_t **table);


/*
 * Return the number of flows stored in the flow table.
 *
 * Returns zero if the table is empty or NULL.
 */
size_t flow_table_count(const flow_table_t *table);


/*
 * Retrieve a flow by its insertion-order index.
 *
 * Index 0 represents the first observed flow.
 *
 * Returns a pointer to the requested flow.
 * Returns NULL if the table is NULL or the index is invalid.
 *
 * The returned pointer must not be modified or freed.
 * It may become invalid after another flow is added or
 * the flow table is destroyed.
 */
const flow_t *flow_table_get(const flow_table_t *table,
                             size_t index);


/*
 * Add a packet to the flow table.
 *
 * Searches for an existing flow matching the protocol
 * and endpoints in either direction.
 *
 * If a matching flow exists:
 *   - Increment its packet count.
 *   - Add original_len to its byte count.
 *
 * Otherwise:
 *   - Create a new flow.
 *   - Set endpoint A to src.
 *   - Set endpoint B to dst.
 *   - Initialize packets to 1.
 *   - Initialize bytes to original_len.
 *
 * Only TCP and UDP protocols are accepted.
 * Expands the table when additional capacity is needed.
 *
 * Returns true on success.
 * Returns false on invalid arguments, allocation failure,
 * or arithmetic overflow.
 */
bool flow_table_add(flow_table_t *table,
                    uint8_t protocol,
                    endpoint_t src,
                    endpoint_t dst,
                    uint32_t original_len);

                    
/*
 * Calculate the next capacity of a flow table.
 *
 * If capacity is zero, the initial capacity is set to 4.
 * Otherwise, the current capacity is doubled.
 *
 * Checks for integer overflow when doubling the capacity and
 * when calculating the total allocation size in bytes.
 *
 * Returns true on success and stores the result in *new_capacity.
 * Returns false if new_capacity is NULL or either calculation
 * would overflow.
 *
 * The output value remains unchanged on failure.
 * This function does not allocate memory or modify a flow table.
 */
bool flow_table_next_capacity(size_t capacity,
                              size_t *new_capacity);                    


/*
 * Print all flows in the order they were first observed.
 *
 * Output format:
 *
 * TCP <A IP>:<A port> <> <B IP>:<B port> packets=<n> bytes=<n>
 * UDP <A IP>:<A port> <> <B IP>:<B port> packets=<n> bytes=<n>
 *
 * Each flow ends with a newline.
 * Does not print a leading or trailing blank line.
 *
 * Returns true on success, including an empty table.
 * Returns false on invalid arguments or an output error.
 */
bool flow_table_print(const flow_table_t *table,
                      FILE *out);


/*
 * Calculate the elapsed time in microseconds between
 * the first frame and the current frame.
 *
 * Uses signed 64-bit arithmetic to avoid overflow
 * and allow timestamps earlier than the first frame.
 *
 * Returns the current timestamp minus the first timestamp,
 * expressed in microseconds.
 */
int64_t frame_elapsed_us(uint32_t first_sec,
                         uint32_t first_usec,
                         uint32_t current_sec,
                         uint32_t current_usec);


/*
 * Process an entire pcap capture already in memory.
 *
 * Opens the pcap reader, reads each record, decodes frames,
 * updates the flow table, and generates the report.
 *
 * If summary_only is false:
 *   - Print each frame number, relative timestamp, and
 *     description to out.
 *   - Print a blank line after the last frame.
 *   - Print the flow summary.
 *
 * If summary_only is true:
 *   - Print only the flow summary.
 *   - Do not print frame lines or a blank line.
 *
 * Malformed frames do not terminate capture processing.
 *
 * If the pcap file itself is malformed:
 *   - Stop at the first invalid record.
 *   - Preserve any frame lines already printed.
 *   - Print an error message to err identifying the problem
 *     and frame number when applicable.
 *   - Do not print the flow summary.
 *
 * Frees all internally allocated memory before returning.
 *
 * Returns:
 *   0 - The entire capture was successfully processed.
 *   2 - Capture, allocation, argument, or output error.
 */
int process_capture(const uint8_t *data,
                    size_t len,
                    bool summary_only,
                    FILE *out,
                    FILE *err);

#endif /* LAB_H */