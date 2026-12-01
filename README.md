# Project 4

- Name: Amanda Tuttle
- Email: amandatuttle631@u.boisestate.edu
- Class: CS525-001

## Known Bugs or Issues

There are no bugs or logical errors that I know of, but I am missing code coverage in a few places. Most of the lines missing coverage can only be hit via memory allocation failure, but are not direct calls to system methods, so cannot be excluded with gcovr. 

## Experience

This project went fairly smoothly for me--most of the issues I encountered were due to user error (I was the problem). By this point I've figured out how to most effectively prompt AI to generate code that will need the least modification (eg. including that code that can't be hit with unit tests either needs to be excluded in the case of a system call or explained why it can't be hit otherwise), though I still had some trouble when I tried to add more detail to my prompt and somehow broke everything by doing so. When I took the extra instruction out, it worked perfectly, and to be perfectly honest I have no idea why. 

My approach to writing lab.c was to write one function, write the unit tests for that function, and make sure I was at 100% coverage before moving on--this worked most of the way until I had to write the flow table functions, where most of the tests needed to have other flow table functions written to work. I was very surprised when I had to abandon my one at a time approach for this section and everything still seemed to work. 

The other "issue" I encountered is that after I made sure all my tests were passing and I had almost 100% code coverage, I wrote main, ran ./build/release/myapp malformed.pcap | diff - malformed.txt, and the diff was the whole file. I was shocked at how I could be passing all 600 something unit tests just for the code to not work. I tried troubleshooting by just running ./build/release/myapp malformed.pcap, and nothing printed. My suspicions rose. I ran ./build/release/myapp: nothing. It was at this point I figured out my problem: I never recompiled the code after writing main. 

## Design

This program is designed for testability by splitting all functionality into 3 layers: the pcap reader, the header parsers, and decoding & reporting. The split is as follows:

The pcap reader: read_u16, read_u32, pcap_open, pcap_next, pcap_error. This layer allows for generation of artificial captures for testing without needing actual pcap files. 

The header parsers: parse_ethernet, parse_arp, parse_ipv4, parse_tcp, parse_udp, ipv4_is_fragrment, internet_checksum, ipv4_checksum_valid, transport_checksum, checksum_status_string, format_mac, format_ip, format_tcp_flags. This layer can create individual headers for testing without needing and entire ethernet frame or pcap capture. 

Decoding and reporting: decode_frame, endpoint_equal, flow_matches, flow_table_create, flow_table_destroy, flow_table_count, flow_table_get, flow_table_add, flow_table_next_capacity, flow_table_print, frame_elapsed_us, process_capture. This layer uses the functionality of layers 1 and 2 decode complete ethernet frames, where testing can be done by comparing the decoded frames to expected results. 


## Wireshark

1. A table with one row per flow: your packets and bytes next to Wireshark's.


| Protocol | Endpoint A          | Endpoint B             | My Packets | Wireshark Packets | My Bytes | Wireshark Bytes |
| -------- | ------------------- | ---------------------- | ---------- | ----------------- | -------- | --------------- |
| UDP      | `0.0.0.0:68`        | `255.255.255.255:67`   | 2          | 2                 | 684      | 684             |
| UDP      | `68.85.2.1:67`      | `255.255.255.255:68`   | 2          | 2                 | 684      | 684             |
| UDP      | `68.85.2.101:51334` | `68.87.71.226:53`      | 2          | 2                 | 164      | 164             |
| TCP      | `68.85.2.101:49152` | `64.233.169.105:80`    | 13         | 13                | 4403     | 4 kB            |
| UDP      | `68.85.2.101:41337` | `64.233.169.105:33434` | 1          | 1                 | 82       | 82              |

2. Any disagreement you found, what caused it, and how you fixed it.

I didn't find any disagreement aside from the fact that wireshark rounds to 4kB and my program specifically outputs 4403 bytes. It's been a while since I've used wireshark, so there were a few times where I thought my output didn't match what wireshark was getting, but it turned out I was just looking in the wrong place. For instance, it looked like wireshark was consistently reading a longer byte length than my program was showing, but that was because I was looking at the length of the total packet, and not the size of the payload, which I only needed to scroll a little further down to find. 

3. Short answers to these, using frame numbers from your output:

a. Why do the first DHCP messages come from 0.0.0.0 and go to 255.255.255.255?

This is because 0.0.0.0 is a device that has not yet been given an IP address sending out a broadcast message to all devices on the network via 255.255.255.255 to find the DHCP server.

b. The ARP request is 42 bytes and the reply is 60. Why?

The reply has ethernet padding. The request ARP likely doesn't show padding because it was captured on the sending host before the padding was added.

c. Which frame has a bad checksum, and what did TCP do about it? Name the frames.

Frame 15 had a bad checksum, so the receiver of the bad checksum sent a duplicate ACK (frame 17) which prompted the sender to retransmit the bad packet (frame 18). 

d. What is frame 24, and what made the router send it?

Frame 24 is an ICMP TTL (time to live) exceeded message, which is generated when an IPv4 packet's TTL reaches zero. 

4. Open snaplen.pcap and look at what Wireshark says about frame 15.

Wireshark says frame 15 is an HTTP/1.1 200 OK response with a TCP payload of 1460 bytes.
