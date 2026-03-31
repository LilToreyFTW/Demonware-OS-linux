/* Demonware-OS Network Stack & TCP/IP Implementation */
#include "network.h"
#include "kernel.h"
#include "graphics.h"
#include <string.h>

// Global network state
static net_state_t net_state;

// Initialize network stack
char net_init(void) {
    // Clear network state
    memset(&net_state, 0, sizeof(net_state_t));
    
    // Set initial configuration
    net_state.config.dhcp_enabled = 1;
    net_state.config.auto_dns = 1;
    strcpy(net_state.config.hostname, "demonware-os");
    strcpy(net_state.config.domain, "local");
    
    // Initialize default interface (eth0)
    uint8_t default_mac[6] = {0x52, 0x54, 0x00, 0x12, 0x34, 0x56};
    net_add_interface("eth0", default_mac, 0xC0A80164, 0xFFFFFF00); // 192.168.1.100/24
    
    // Set default gateway and DNS
    net_set_gateway(0xC0A80101); // 192.168.1.1
    net_set_dns_server(0x08080808); // 8.8.8.8
    
    net_state.next_socket_id = 1;
    net_state.is_initialized = 1;
    
    return 0;
}

// Start network stack
char net_start(void) {
    if (!net_state.is_initialized) {
        return -1;
    }
    
    net_state.is_running = 1;
    
    // Bring up all interfaces
    for (uint32_t i = 0; i < net_state.interface_count; i++) {
        net_set_interface_up(net_state.interfaces[i].name);
    }
    
    return 0;
}

// Stop network stack
char net_stop(void) {
    net_state.is_running = 0;
    
    // Bring down all interfaces
    for (uint32_t i = 0; i < net_state.interface_count; i++) {
        net_set_interface_down(net_state.interfaces[i].name);
    }
    
    return 0;
}

// Shutdown network stack
char net_shutdown(void) {
    net_stop();
    net_state.is_initialized = 0;
    return 0;
}

// ============================================================================
// INTERFACE MANAGEMENT
// ============================================================================

char net_add_interface(const char* name, const uint8_t* mac, uint32_t ip, uint32_t netmask) {
    if (net_state.interface_count >= NET_MAX_INTERFACES) {
        return -1; // Too many interfaces
    }
    
    net_interface_t* iface = &net_state.interfaces[net_state.interface_count];
    
    strcpy(iface->name, name);
    memcpy(iface->mac_address, mac, 6);
    iface->ip_address = ip;
    iface->netmask = netmask;
    iface->is_up = 0;
    iface->is_dhcp = net_state.config.dhcp_enabled;
    iface->mtu = NET_MTU_SIZE;
    
    // Reset statistics
    iface->rx_packets = 0;
    iface->tx_packets = 0;
    iface->rx_bytes = 0;
    iface->tx_bytes = 0;
    iface->rx_errors = 0;
    iface->tx_errors = 0;
    
    net_state.interface_count++;
    return 0;
}

char net_remove_interface(const char* name) {
    for (uint32_t i = 0; i < net_state.interface_count; i++) {
        if (strcmp(net_state.interfaces[i].name, name) == 0) {
            // Shift remaining interfaces
            for (uint32_t j = i; j < net_state.interface_count - 1; j++) {
                net_state.interfaces[j] = net_state.interfaces[j + 1];
            }
            net_state.interface_count--;
            return 0;
        }
    }
    return -1; // Interface not found
}

char net_set_interface_up(const char* name) {
    for (uint32_t i = 0; i < net_state.interface_count; i++) {
        if (strcmp(net_state.interfaces[i].name, name) == 0) {
            net_state.interfaces[i].is_up = 1;
            return 0;
        }
    }
    return -1; // Interface not found
}

char net_set_interface_down(const char* name) {
    for (uint32_t i = 0; i < net_state.interface_count; i++) {
        if (strcmp(net_state.interfaces[i].name, name) == 0) {
            net_state.interfaces[i].is_up = 0;
            return 0;
        }
    }
    return -1; // Interface not found
}

char net_set_interface_ip(const char* name, uint32_t ip) {
    for (uint32_t i = 0; i < net_state.interface_count; i++) {
        if (strcmp(net_state.interfaces[i].name, name) == 0) {
            net_state.interfaces[i].ip_address = ip;
            return 0;
        }
    }
    return -1; // Interface not found
}

char net_set_interface_netmask(const char* name, uint32_t netmask) {
    for (uint32_t i = 0; i < net_state.interface_count; i++) {
        if (strcmp(net_state.interfaces[i].name, name) == 0) {
            net_state.interfaces[i].netmask = netmask;
            return 0;
        }
    }
    return -1; // Interface not found
}

char net_get_interface_info(const char* name, net_interface_t* info) {
    for (uint32_t i = 0; i < net_state.interface_count; i++) {
        if (strcmp(net_state.interfaces[i].name, name) == 0) {
            if (info) {
                memcpy(info, &net_state.interfaces[i], sizeof(net_interface_t));
            }
            return 0;
        }
    }
    return -1; // Interface not found
}

// ============================================================================
// PACKET PROCESSING
// ============================================================================

char net_receive_packet(net_packet_t* packet) {
    if (!packet || net_state.packet_count >= NET_MAX_PACKETS) {
        return -1;
    }
    
    // Add packet to buffer
    memcpy(&net_state.packets[net_state.packet_count], packet, sizeof(net_packet_t));
    net_state.packet_count++;
    
    // Update statistics
    net_state.stats.total_packets_rx++;
    net_state.stats.total_bytes_rx += packet->length;
    
    // Process packet based on protocol
    switch (packet->protocol) {
        case PROTO_TCP:
            net_process_tcp_packet(packet->data, packet->length);
            break;
        case PROTO_UDP:
            net_process_udp_packet(packet->data, packet->length);
            break;
        case PROTO_ICMP:
            net_process_icmp_packet(packet->data, packet->length);
            break;
        default:
            break;
    }
    
    return 0;
}

char net_send_packet(net_packet_t* packet) {
    if (!packet || !net_state.is_running) {
        return -1;
    }
    
    // Update statistics
    net_state.stats.total_packets_tx++;
    net_state.stats.total_bytes_tx += packet->length;
    
    // Update interface statistics
    if (packet->interface_index < net_state.interface_count) {
        net_state.interfaces[packet->interface_index].tx_packets++;
        net_state.interfaces[packet->interface_index].tx_bytes += packet->length;
    }
    
    // In real implementation, would send to network hardware
    return 0;
}

char net_process_ethernet_frame(uint8_t* data, uint32_t length, uint8_t interface_index) {
    if (!data || length < sizeof(eth_header_t)) {
        return -1;
    }
    
    eth_header_t* eth = (eth_header_t*)data;
    
    // Check if packet is for us
    if (interface_index < net_state.interface_count) {
        net_interface_t* iface = &net_state.interfaces[interface_index];
        
        // Check destination MAC (broadcast or our MAC)
        if (memcmp(eth->dest_mac, iface->mac_address, 6) != 0 &&
            memcmp(eth->dest_mac, "\xFF\xFF\xFF\xFF\xFF\xFF", 6) != 0) {
            return -1; // Not for us
        }
    }
    
    // Process based on EtherType
    switch (ntohs(eth->ethertype)) {
        case 0x0800: // IPv4
            return net_process_ipv4_packet(data + sizeof(eth_header_t), 
                                          length - sizeof(eth_header_t));
        case 0x0806: // ARP
            return net_process_arp_packet(data + sizeof(eth_header_t), 
                                         length - sizeof(eth_header_t));
        default:
            return -1; // Unsupported protocol
    }
}

char net_process_ipv4_packet(uint8_t* data, uint32_t length) {
    if (!data || length < sizeof(ipv4_header_t)) {
        return -1;
    }
    
    ipv4_header_t* ip = (ipv4_header_t*)data;
    
    // Verify IPv4 version
    if ((ip->version_ihl >> 4) != 4) {
        return -1; // Not IPv4
    }
    
    // Verify checksum
    uint16_t received_checksum = ip->header_checksum;
    ip->header_checksum = 0;
    uint16_t calculated_checksum = net_checksum((uint16_t*)ip, ip->version_ihl & 0x0F * 4);
    
    if (received_checksum != calculated_checksum) {
        return -1; // Checksum error
    }
    
    // Process based on protocol
    switch (ip->protocol) {
        case PROTO_TCP:
            return net_process_tcp_packet(data + (ip->version_ihl & 0x0F) * 4, 
                                         length - (ip->version_ihl & 0x0F) * 4);
        case PROTO_UDP:
            return net_process_udp_packet(data + (ip->version_ihl & 0x0F) * 4, 
                                         length - (ip->version_ihl & 0x0F) * 4);
        case PROTO_ICMP:
            return net_process_icmp_packet(data + (ip->version_ihl & 0x0F) * 4, 
                                          length - (ip->version_ihl & 0x0F) * 4);
        default:
            return -1; // Unsupported protocol
    }
}

char net_process_tcp_packet(uint8_t* data, uint32_t length) {
    if (!data || length < sizeof(tcp_header_t)) {
        return -1;
    }
    
    tcp_header_t* tcp = (tcp_header_t*)data;
    
    // Find or create connection
    uint32_t connection_id = net_find_connection(0, 0, 0, 0, PROTO_TCP);
    
    // Process TCP flags
    if (tcp->flags & TCP_SYN) {
        // SYN packet - new connection
        if (connection_id == 0) {
            // Create new connection
            connection_id = net_create_connection(0, 0, 0, 0, PROTO_TCP);
            if (connection_id > 0) {
                net_update_connection_state(connection_id, CONN_STATE_SYN_RECEIVED);
            }
        }
    }
    
    if (tcp->flags & TCP_ACK) {
        // ACK packet
        if (connection_id > 0) {
            net_update_connection_state(connection_id, CONN_STATE_ESTABLISHED);
        }
    }
    
    if (tcp->flags & TCP_FIN) {
        // FIN packet - close connection
        if (connection_id > 0) {
            net_close_connection(connection_id);
        }
    }
    
    return 0;
}

char net_process_udp_packet(uint8_t* data, uint32_t length) {
    if (!data || length < sizeof(udp_header_t)) {
        return -1;
    }
    
    udp_header_t* udp = (udp_header_t*)data;
    
    // Process UDP packet
    // In real implementation, would deliver to socket
    
    return 0;
}

char net_process_icmp_packet(uint8_t* data, uint32_t length) {
    if (!data || length < sizeof(icmp_header_t)) {
        return -1;
    }
    
    icmp_header_t* icmp = (icmp_header_t*)data;
    
    switch (icmp->type) {
        case ICMP_ECHO_REQUEST:
            // Send echo reply
            icmp->type = ICMP_ECHO_REPLY;
            // In real implementation, would send reply
            break;
        case ICMP_ECHO_REPLY:
            // Echo reply received
            break;
        default:
            break;
    }
    
    return 0;
}

char net_process_arp_packet(uint8_t* data, uint32_t length) {
    if (!data || length < sizeof(arp_header_t)) {
        return -1;
    }
    
    arp_header_t* arp = (arp_header_t*)data;
    
    switch (ntohs(arp->operation)) {
        case 1: // ARP request
            return net_process_arp_request(arp, 0);
        case 2: // ARP reply
            return net_process_arp_reply(arp, 0);
        default:
            return -1;
    }
}

// ============================================================================
// CONNECTION MANAGEMENT
// ============================================================================

char net_create_connection(uint32_t src_ip, uint16_t src_port, uint32_t dst_ip, uint16_t dst_port, uint8_t protocol) {
    if (net_state.connection_count >= NET_MAX_CONNECTIONS) {
        return -1; // Too many connections
    }
    
    net_connection_t* conn = &net_state.connections[net_state.connection_count];
    
    conn->src_ip = src_ip;
    conn->src_port = src_port;
    conn->dst_ip = dst_ip;
    conn->dst_port = dst_port;
    conn->protocol = protocol;
    conn->state = CONN_STATE_CLOSED;
    conn->seq_num = 1000; // Initial sequence number
    conn->ack_num = 0;
    conn->window_size = 8192;
    conn->is_active = 1;
    conn->created_time = net_get_time();
    conn->last_activity = conn->created_time;
    
    net_state.connection_count++;
    net_state.stats.active_connections++;
    
    return net_state.connection_count; // Return connection ID
}

char net_close_connection(uint32_t connection_id) {
    if (connection_id == 0 || connection_id > net_state.connection_count) {
        return -1; // Invalid connection ID
    }
    
    net_connection_t* conn = &net_state.connections[connection_id - 1];
    conn->is_active = 0;
    conn->state = CONN_STATE_CLOSED;
    
    net_state.stats.active_connections--;
    return 0;
}

uint32_t net_find_connection(uint32_t src_ip, uint16_t src_port, uint32_t dst_ip, uint16_t dst_port, uint8_t protocol) {
    for (uint32_t i = 0; i < net_state.connection_count; i++) {
        net_connection_t* conn = &net_state.connections[i];
        
        if (conn->is_active && conn->protocol == protocol) {
            if (conn->src_ip == src_ip && conn->src_port == src_port &&
                conn->dst_ip == dst_ip && conn->dst_port == dst_port) {
                return i + 1; // Return connection ID (1-based)
            }
        }
    }
    
    return 0; // Connection not found
}

char net_update_connection_state(uint32_t connection_id, uint8_t state) {
    if (connection_id == 0 || connection_id > net_state.connection_count) {
        return -1; // Invalid connection ID
    }
    
    net_connection_t* conn = &net_state.connections[connection_id - 1];
    conn->state = state;
    conn->last_activity = net_get_time();
    
    return 0;
}

// ============================================================================
// SOCKET API
// ============================================================================

uint32_t net_socket(uint8_t domain, uint8_t type, uint8_t protocol) {
    if (net_state.socket_count >= NET_MAX_CONNECTIONS) {
        return 0; // Too many sockets
    }
    
    if (domain != AF_INET) {
        return 0; // Unsupported domain
    }
    
    if (type != SOCK_STREAM && type != SOCK_DGRAM) {
        return 0; // Unsupported socket type
    }
    
    net_socket_t* sock = &net_state.sockets[net_state.socket_count];
    
    sock->socket_id = net_state.next_socket_id++;
    sock->domain = domain;
    sock->type = type;
    sock->protocol = protocol;
    sock->state = CONN_STATE_CLOSED;
    sock->is_bound = 0;
    sock->is_connected = 0;
    sock->receive_buffer_size = 8192;
    sock->send_buffer_size = 8192;
    
    net_state.socket_count++;
    return sock->socket_id;
}

char net_bind(uint32_t socket_id, uint32_t ip, uint16_t port) {
    for (uint32_t i = 0; i < net_state.socket_count; i++) {
        net_socket_t* sock = &net_state.sockets[i];
        
        if (sock->socket_id == socket_id) {
            sock->local_ip = ip;
            sock->local_port = port;
            sock->is_bound = 1;
            return 0;
        }
    }
    
    return -1; // Socket not found
}

char net_connect(uint32_t socket_id, uint32_t ip, uint16_t port) {
    for (uint32_t i = 0; i < net_state.socket_count; i++) {
        net_socket_t* sock = &net_state.sockets[i];
        
        if (sock->socket_id == socket_id) {
            sock->remote_ip = ip;
            sock->remote_port = port;
            sock->is_connected = 1;
            sock->state = CONN_STATE_ESTABLISHED;
            
            // Create connection
            net_create_connection(sock->local_ip, sock->local_port, ip, port, sock->protocol);
            
            return 0;
        }
    }
    
    return -1; // Socket not found
}

char net_listen(uint32_t socket_id, uint32_t backlog) {
    for (uint32_t i = 0; i < net_state.socket_count; i++) {
        net_socket_t* sock = &net_state.sockets[i];
        
        if (sock->socket_id == socket_id) {
            sock->state = CONN_STATE_LISTEN;
            return 0;
        }
    }
    
    return -1; // Socket not found
}

int net_send(uint32_t socket_id, const void* data, uint32_t length) {
    for (uint32_t i = 0; i < net_state.socket_count; i++) {
        net_socket_t* sock = &net_state.sockets[i];
        
        if (sock->socket_id == socket_id && sock->is_connected) {
            // In real implementation, would send data
            net_state.stats.total_bytes_tx += length;
            return length;
        }
    }
    
    return -1; // Socket not found or not connected
}

int net_recv(uint32_t socket_id, void* data, uint32_t length) {
    for (uint32_t i = 0; i < net_state.socket_count; i++) {
        net_socket_t* sock = &net_state.sockets[i];
        
        if (sock->socket_id == socket_id && sock->is_connected) {
            // In real implementation, would receive data
            net_state.stats.total_bytes_rx += length;
            return length;
        }
    }
    
    return -1; // Socket not found or not connected
}

char net_close(uint32_t socket_id) {
    for (uint32_t i = 0; i < net_state.socket_count; i++) {
        net_socket_t* sock = &net_state.sockets[i];
        
        if (sock->socket_id == socket_id) {
            sock->is_connected = 0;
            sock->state = CONN_STATE_CLOSED;
            
            // Close associated connection
            uint32_t conn_id = net_find_connection(sock->local_ip, sock->local_port,
                                                  sock->remote_ip, sock->remote_port, sock->protocol);
            if (conn_id > 0) {
                net_close_connection(conn_id);
            }
            
            return 0;
        }
    }
    
    return -1; // Socket not found
}

// ============================================================================
// ARP FUNCTIONS
// ============================================================================

char net_send_arp_request(uint32_t target_ip) {
    // In real implementation, would send ARP request
    return 0;
}

char net_send_arp_reply(uint32_t target_ip, const uint8_t* target_mac) {
    // In real implementation, would send ARP reply
    return 0;
}

char net_process_arp_request(arp_header_t* arp, uint8_t interface_index) {
    // Check if request is for our IP
    if (interface_index < net_state.interface_count) {
        net_interface_t* iface = &net_state.interfaces[interface_index];
        
        if (arp->target_ip == iface->ip_address) {
            // Send ARP reply
            return net_send_arp_reply(arp->sender_ip, arp->sender_mac);
        }
    }
    
    return -1; // Not for us
}

char net_process_arp_reply(arp_header_t* arp, uint8_t interface_index) {
    // Process ARP reply - update ARP cache
    // In real implementation, would store MAC address
    return 0;
}

// ============================================================================
// DNS FUNCTIONS
// ============================================================================

char net_dns_resolve(const char* hostname, uint32_t* ip_address) {
    if (!hostname || !ip_address) {
        return -1;
    }
    
    // Simulated DNS resolution
    if (strcmp(hostname, "google.com") == 0) {
        *ip_address = 0x08080808; // 8.8.8.8
        return 0;
    } else if (strcmp(hostname, "localhost") == 0) {
        *ip_address = 0x7F000001; // 127.0.0.1
        return 0;
    }
    
    return -1; // Hostname not found
}

char net_send_dns_query(const char* hostname) {
    // In real implementation, would send DNS query
    return 0;
}

// ============================================================================
// UTILITY FUNCTIONS
// ============================================================================

uint32_t net_ip_to_int(const char* ip_str) {
    if (!ip_str) return 0;
    
    uint32_t ip = 0;
    uint8_t octets[4];
    int octet_count = 0;
    char* token = strtok((char*)ip_str, ".");
    
    while (token && octet_count < 4) {
        octets[octet_count] = atoi(token);
        token = strtok(NULL, ".");
        octet_count++;
    }
    
    if (octet_count == 4) {
        ip = (octets[0] << 24) | (octets[1] << 16) | (octets[2] << 8) | octets[3];
    }
    
    return ip;
}

char* net_int_to_ip(uint32_t ip, char* buffer) {
    if (!buffer) return NULL;
    
    sprintf(buffer, "%d.%d.%d.%d", 
           (ip >> 24) & 0xFF, (ip >> 16) & 0xFF, (ip >> 8) & 0xFF, ip & 0xFF);
    return buffer;
}

uint16_t net_checksum(uint16_t* data, uint32_t length) {
    uint32_t sum = 0;
    
    while (length > 1) {
        sum += *data++;
        length -= 2;
    }
    
    if (length == 1) {
        sum += *(uint8_t*)data;
    }
    
    while (sum >> 16) {
        sum = (sum & 0xFFFF) + (sum >> 16);
    }
    
    return (uint16_t)~sum;
}

char net_mac_to_string(const uint8_t* mac, char* buffer) {
    if (!mac || !buffer) return NULL;
    
    sprintf(buffer, "%02X:%02X:%02X:%02X:%02X:%02X",
           mac[0], mac[1], mac[2], mac[3], mac[4], mac[5]);
    return buffer;
}

char net_string_to_mac(const char* mac_str, uint8_t* mac) {
    if (!mac_str || !mac) return -1;
    
    // Parse MAC string (format: XX:XX:XX:XX:XX:XX)
    char* token = strtok((char*)mac_str, ":");
    int octet_count = 0;
    
    while (token && octet_count < 6) {
        mac[octet_count] = (uint8_t)strtol(token, NULL, 16);
        token = strtok(NULL, ":");
        octet_count++;
    }
    
    return (octet_count == 6) ? 0 : -1;
}

uint32_t net_get_time(void) {
    // Simulated time - in real implementation, would use system timer
    static uint32_t time_counter = 1000000;
    return time_counter++;
}

// ============================================================================
// CONFIGURATION FUNCTIONS
// ============================================================================

char net_set_gateway(uint32_t gateway) {
    net_state.config.default_gateway = gateway;
    return 0;
}

char net_set_dns_server(uint32_t dns_server) {
    net_state.config.primary_dns = dns_server;
    return 0;
}

char net_enable_dhcp(uint8_t enable) {
    net_state.config.dhcp_enabled = enable;
    
    // Update all interfaces
    for (uint32_t i = 0; i < net_state.interface_count; i++) {
        net_state.interfaces[i].is_dhcp = enable;
    }
    
    return 0;
}

char net_set_hostname(const char* hostname) {
    if (!hostname) return -1;
    
    strncpy(net_state.config.hostname, hostname, sizeof(net_state.config.hostname) - 1);
    net_state.config.hostname[sizeof(net_state.config.hostname) - 1] = '\0';
    
    return 0;
}
