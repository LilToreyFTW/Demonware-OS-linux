/* Demonware-OS Network Stack & TCP/IP Support */
#ifndef NETWORK_H
#define NETWORK_H

#include "types.h"

// Network protocol constants
#define NET_MTU_SIZE 1500              // Maximum Transmission Unit
#define NET_MAX_PACKETS 1024           // Maximum packets in buffer
#define NET_MAX_CONNECTIONS 64         // Maximum concurrent connections
#define NET_MAX_INTERFACES 8           // Maximum network interfaces

// Ethernet header
typedef struct {
    uint8_t dest_mac[6];              // Destination MAC address
    uint8_t src_mac[6];               // Source MAC address
    uint16_t ethertype;               // EtherType (0x0800 = IPv4)
} __attribute__((packed)) eth_header_t;

// IPv4 header
typedef struct {
    uint8_t version_ihl;              // Version (4) + IHL (5)
    uint8_t dscp_ecn;                 // DSCP + ECN
    uint16_t total_length;            // Total length
    uint16_t identification;          // Identification
    uint16_t flags_fragment;          // Flags + Fragment offset
    uint8_t ttl;                      // Time to live
    uint8_t protocol;                 // Protocol (6 = TCP, 17 = UDP)
    uint16_t header_checksum;         // Header checksum
    uint32_t src_ip;                  // Source IP address
    uint32_t dst_ip;                  // Destination IP address
} __attribute__((packed)) ipv4_header_t;

// TCP header
typedef struct {
    uint16_t src_port;                // Source port
    uint16_t dst_port;                // Destination port
    uint32_t seq_num;                 // Sequence number
    uint32_t ack_num;                 // Acknowledgment number
    uint8_t data_offset;              // Data offset + reserved
    uint8_t flags;                   // Flags (SYN, ACK, FIN, etc)
    uint16_t window_size;             // Window size
    uint16_t checksum;                // Checksum
    uint16_t urgent_ptr;              // Urgent pointer
} __attribute__((packed)) tcp_header_t;

// UDP header
typedef struct {
    uint16_t src_port;                // Source port
    uint16_t dst_port;                // Destination port
    uint16_t length;                  // Length
    uint16_t checksum;                // Checksum
} __attribute__((packed)) udp_header_t;

// ICMP header
typedef struct {
    uint8_t type;                     // ICMP type
    uint8_t code;                     // ICMP code
    uint16_t checksum;                // Checksum
    uint32_t rest;                    // Rest of header (type-specific)
} __attribute__((packed)) icmp_header_t;

// ARP header
typedef struct {
    uint16_t hardware_type;           // Hardware type (1 = Ethernet)
    uint16_t protocol_type;           // Protocol type (0x0800 = IPv4)
    uint8_t hardware_len;             // Hardware address length (6)
    uint8_t protocol_len;             // Protocol address length (4)
    uint16_t operation;               // Operation (1 = request, 2 = reply)
    uint8_t sender_mac[6];            // Sender MAC address
    uint32_t sender_ip;               // Sender IP address
    uint8_t target_mac[6];            // Target MAC address
    uint32_t target_ip;               // Target IP address
} __attribute__((packed)) arp_header_t;

// Network interface structure
typedef struct {
    char name[16];                    // Interface name (eth0, wlan0, etc)
    uint8_t mac_address[6];           // MAC address
    uint32_t ip_address;              // IP address
    uint32_t netmask;                 // Subnet mask
    uint32_t gateway;                 // Default gateway
    uint32_t dns_server;              // DNS server
    uint8_t is_up;                    // Interface is up
    uint8_t is_dhcp;                  // DHCP enabled
    uint16_t mtu;                     // Maximum transmission unit
    uint32_t rx_packets;              // Received packets
    uint32_t tx_packets;              // Transmitted packets
    uint32_t rx_bytes;                // Received bytes
    uint32_t tx_bytes;                // Transmitted bytes
    uint32_t rx_errors;               // Receive errors
    uint32_t tx_errors;               // Transmit errors
} net_interface_t;

// Network connection structure
typedef struct {
    uint32_t src_ip;                  // Source IP
    uint32_t dst_ip;                  // Destination IP
    uint16_t src_port;                // Source port
    uint16_t dst_port;                // Destination port
    uint8_t protocol;                 // Protocol (TCP/UDP)
    uint8_t state;                    // Connection state
    uint32_t seq_num;                 // TCP sequence number
    uint32_t ack_num;                 // TCP acknowledgment number
    uint16_t window_size;             // TCP window size
    uint8_t is_active;                // Connection is active
    uint32_t created_time;            // Connection creation time
    uint32_t last_activity;           // Last activity time
} net_connection_t;

// Network packet structure
typedef struct {
    uint8_t data[NET_MTU_SIZE];       // Packet data
    uint32_t length;                  // Packet length
    uint32_t timestamp;               // Packet timestamp
    uint8_t interface_index;          // Interface index
    uint8_t protocol;                 // Protocol type
} net_packet_t;

// Network statistics
typedef struct {
    uint32_t total_packets_rx;        // Total packets received
    uint32_t total_packets_tx;        // Total packets transmitted
    uint32_t total_bytes_rx;          // Total bytes received
    uint32_t total_bytes_tx;          // Total bytes transmitted
    uint32_t packets_dropped;         // Packets dropped
    uint32_t errors_rx;               // Receive errors
    uint32_t errors_tx;               // Transmit errors
    uint32_t active_connections;      // Active connections
    uint32_t failed_connections;      // Failed connections
} net_stats_t;

// Socket structure
typedef struct {
    uint32_t socket_id;               // Socket ID
    uint8_t domain;                   // Socket domain (AF_INET)
    uint8_t type;                     // Socket type (SOCK_STREAM, SOCK_DGRAM)
    uint8_t protocol;                 // Protocol (IPPROTO_TCP, IPPROTO_UDP)
    uint32_t local_ip;                // Local IP address
    uint16_t local_port;              // Local port
    uint32_t remote_ip;               // Remote IP address
    uint16_t remote_port;             // Remote port
    uint8_t state;                    // Socket state
    uint8_t is_bound;                // Socket is bound
    uint8_t is_connected;             // Socket is connected
    uint32_t receive_buffer_size;     // Receive buffer size
    uint32_t send_buffer_size;        // Send buffer size
} net_socket_t;

// Network configuration
typedef struct {
    uint32_t default_gateway;         // Default gateway IP
    uint32_t primary_dns;             // Primary DNS server
    uint32_t secondary_dns;           // Secondary DNS server
    uint8_t dhcp_enabled;             // DHCP enabled
    uint8_t auto_dns;                 // Auto DNS configuration
    char hostname[64];                // System hostname
    char domain[64];                  // Domain name
} net_config_t;

// Network stack state
typedef struct {
    net_interface_t interfaces[NET_MAX_INTERFACES];  // Network interfaces
    net_connection_t connections[NET_MAX_CONNECTIONS]; // Connections
    net_packet_t packets[NET_MAX_PACKETS];           // Packet buffer
    net_socket_t sockets[NET_MAX_CONNECTIONS];       // Socket table
    net_stats_t stats;                 // Network statistics
    net_config_t config;               // Network configuration
    uint32_t packet_count;             // Number of packets in buffer
    uint32_t interface_count;          // Number of interfaces
    uint32_t connection_count;          // Number of connections
    uint32_t socket_count;             // Number of sockets
    uint32_t next_socket_id;           // Next socket ID
    uint8_t is_initialized;            // Network stack initialized
    uint8_t is_running;                // Network stack running
} net_state_t;

// Protocol constants
#define PROTO_TCP 6
#define PROTO_UDP 17
#define PROTO_ICMP 1
#define PROTO_ARP 0x0806

// Socket constants
#define AF_INET 2
#define SOCK_STREAM 1
#define SOCK_DGRAM 2
#define IPPROTO_TCP 6
#define IPPROTO_UDP 17

// Connection states
#define CONN_STATE_CLOSED 0
#define CONN_STATE_LISTEN 1
#define CONN_STATE_SYN_SENT 2
#define CONN_STATE_SYN_RECEIVED 3
#define CONN_STATE_ESTABLISHED 4
#define CONN_STATE_FIN_WAIT_1 5
#define CONN_STATE_FIN_WAIT_2 6
#define CONN_STATE_CLOSE_WAIT 7
#define CONN_STATE_CLOSING 8
#define CONN_STATE_LAST_ACK 9
#define CONN_STATE_TIME_WAIT 10

// TCP flags
#define TCP_FIN 0x01
#define TCP_SYN 0x02
#define TCP_RST 0x04
#define TCP_PSH 0x08
#define TCP_ACK 0x10
#define TCP_URG 0x20

// ICMP types
#define ICMP_ECHO_REQUEST 8
#define ICMP_ECHO_REPLY 0
#define ICMP_DEST_UNREACH 3

// Network functions
char net_init(void);
char net_start(void);
char net_stop(void);
char net_shutdown(void);

// Interface management
char net_add_interface(const char* name, const uint8_t* mac, uint32_t ip, uint32_t netmask);
char net_remove_interface(const char* name);
char net_set_interface_up(const char* name);
char net_set_interface_down(const char* name);
char net_set_interface_ip(const char* name, uint32_t ip);
char net_set_interface_netmask(const char* name, uint32_t netmask);
char net_get_interface_info(const char* name, net_interface_t* info);

// Packet processing
char net_receive_packet(net_packet_t* packet);
char net_send_packet(net_packet_t* packet);
char net_process_ethernet_frame(uint8_t* data, uint32_t length, uint8_t interface_index);
char net_process_ipv4_packet(uint8_t* data, uint32_t length);
char net_process_tcp_packet(uint8_t* data, uint32_t length);
char net_process_udp_packet(uint8_t* data, uint32_t length);
char net_process_icmp_packet(uint8_t* data, uint32_t length);
char net_process_arp_packet(uint8_t* data, uint32_t length);

// Connection management
char net_create_connection(uint32_t src_ip, uint16_t src_port, uint32_t dst_ip, uint16_t dst_port, uint8_t protocol);
char net_close_connection(uint32_t connection_id);
char net_find_connection(uint32_t src_ip, uint16_t src_port, uint32_t dst_ip, uint16_t dst_port, uint8_t protocol);
char net_update_connection_state(uint32_t connection_id, uint8_t state);

// Socket API
uint32_t net_socket(uint8_t domain, uint8_t type, uint8_t protocol);
char net_bind(uint32_t socket_id, uint32_t ip, uint16_t port);
char net_connect(uint32_t socket_id, uint32_t ip, uint16_t port);
char net_listen(uint32_t socket_id, uint32_t backlog);
uint32_t net_accept(uint32_t socket_id, uint32_t* client_ip, uint16_t* client_port);
int net_send(uint32_t socket_id, const void* data, uint32_t length);
int net_recv(uint32_t socket_id, void* data, uint32_t length);
char net_close(uint32_t socket_id);

// ARP functions
char net_send_arp_request(uint32_t target_ip);
char net_send_arp_reply(uint32_t target_ip, const uint8_t* target_mac);
char net_process_arp_request(arp_header_t* arp, uint8_t interface_index);
char net_process_arp_reply(arp_header_t* arp, uint8_t interface_index);

// DNS functions
char net_dns_resolve(const char* hostname, uint32_t* ip_address);
char net_send_dns_query(const char* hostname);

// Utility functions
uint32_t net_ip_to_int(const char* ip_str);
char* net_int_to_ip(uint32_t ip, char* buffer);
uint16_t net_checksum(uint16_t* data, uint32_t length);
char net_mac_to_string(const uint8_t* mac, char* buffer);
char net_string_to_mac(const char* mac_str, uint8_t* mac);
uint32_t net_get_time(void);

// Configuration functions
char net_set_gateway(uint32_t gateway);
char net_set_dns_server(uint32_t dns_server);
char net_enable_dhcp(uint8_t enable);
char net_set_hostname(const char* hostname);

#endif // NETWORK_H
