// gtts:unsafe/net runtime interface: explicit loopback TCP/UDP endpoints,
// typed adapters, deterministic live loopback core and test double. MIT.
#pragma once

#include <cstddef>
#include <memory>
#include <string>
#include <string_view>
#include <vector>

#include "mod/api/gtts.hpp"

namespace gtts {

constexpr size_t kNetMaxPayload = 4096;
// Endpoint table and queue caps (per mod; V11 H7).
constexpr size_t kNetMaxConnections = 16;
constexpr size_t kNetMaxListeners = 4;
constexpr size_t kNetMaxPendingPerListener = 4;
constexpr size_t kNetMaxUdpSockets = 4;
constexpr size_t kNetMaxQueueMessages = 16;
constexpr size_t kNetMaxQueueBytes = 16384;

struct UdpPacket {
  std::string data;
  std::string host;
  int port = 0;
  bool operator==(const UdpPacket&) const = default;
};

class IUnsafeNet {
 public:
  virtual ~IUnsafeNet() = default;
  virtual Result tcp_connect(std::string_view host, int port, int timeout_ms, std::string* out_id) = 0;
  virtual Result tcp_send(std::string_view connection_id, std::string_view data) = 0;
  virtual Result tcp_receive(std::string_view connection_id, int max_bytes, int timeout_ms,
                             std::string* out_data) = 0;
  virtual Result tcp_close(std::string_view connection_id) = 0;
  virtual Result tcp_listen(int port, std::string* out_id) = 0;
  virtual Result tcp_accept(std::string_view listener_id, int timeout_ms, std::string* out_id) = 0;
  virtual Result tcp_close_listener(std::string_view listener_id) = 0;
  virtual Result udp_bind(int port, std::string* out_id) = 0;
  virtual Result udp_send(std::string_view socket_id, std::string_view host, int port,
                          std::string_view data) = 0;
  virtual Result udp_receive(std::string_view socket_id, int timeout_ms, UdpPacket* out) = 0;
  virtual Result udp_close(std::string_view socket_id) = 0;
};

// Deterministic in-memory loopback transport (no OS sockets, no raw sockets).
class NetCore final : public IUnsafeNet {
 public:
  explicit NetCore(bool permission_granted = false) : permission_granted_(permission_granted) {}
  void set_permission(bool granted) { permission_granted_ = granted; }
  void set_grant(const ModGrant& grant) { set_permission(grant.allows("net", true)); }
  Result tcp_connect(std::string_view host, int port, int timeout_ms, std::string* out_id) override;
  Result tcp_send(std::string_view connection_id, std::string_view data) override;
  Result tcp_receive(std::string_view connection_id, int max_bytes, int timeout_ms,
                     std::string* out_data) override;
  Result tcp_close(std::string_view connection_id) override;
  Result tcp_listen(int port, std::string* out_id) override;
  Result tcp_accept(std::string_view listener_id, int timeout_ms, std::string* out_id) override;
  Result tcp_close_listener(std::string_view listener_id) override;
  Result udp_bind(int port, std::string* out_id) override;
  Result udp_send(std::string_view socket_id, std::string_view host, int port,
                  std::string_view data) override;
  Result udp_receive(std::string_view socket_id, int timeout_ms, UdpPacket* out) override;
  Result udp_close(std::string_view socket_id) override;

 private:
  struct Channel {
    std::vector<std::string> to_client;
    std::vector<std::string> to_server;
    bool client_closed = false;
    bool server_closed = false;
  };
  struct Connection {
    std::string id;
    int side = 0;  // 0 = client end, 1 = server end
    std::shared_ptr<Channel> channel;
  };
  struct Listener {
    std::string id;
    int port = 0;
    std::vector<std::string> pending;
  };
  struct Socket {
    std::string id;
    int port = 0;
    std::vector<UdpPacket> queue;
  };
  Connection* find_connection(std::string_view id);
  Listener* find_listener(std::string_view id);
  Socket* find_socket(std::string_view id);
  Result denied() const;
  bool permission_granted_ = false;
  int next_connection_ = 1;
  int next_listener_ = 1;
  int next_socket_ = 1;
  std::vector<Connection> connections_;
  std::vector<Listener> listeners_;
  std::vector<Socket> sockets_;
};

Result call_net_tcp_connect(IUnsafeNet& net, std::string_view host, int port, int timeout_ms,
                            std::string* out_id);
Result call_net_tcp_send(IUnsafeNet& net, std::string_view connection_id, std::string_view data);
Result call_net_tcp_receive(IUnsafeNet& net, std::string_view connection_id, int max_bytes, int timeout_ms,
                            std::string* out_data);
Result call_net_tcp_close(IUnsafeNet& net, std::string_view connection_id);
Result call_net_tcp_listen(IUnsafeNet& net, int port, std::string* out_id);
Result call_net_tcp_accept(IUnsafeNet& net, std::string_view listener_id, int timeout_ms,
                           std::string* out_id);
Result call_net_tcp_close_listener(IUnsafeNet& net, std::string_view listener_id);
Result call_net_udp_bind(IUnsafeNet& net, int port, std::string* out_id);
Result call_net_udp_send(IUnsafeNet& net, std::string_view socket_id, std::string_view host, int port,
                         std::string_view data);
Result call_net_udp_receive(IUnsafeNet& net, std::string_view socket_id, int timeout_ms, UdpPacket* out);
Result call_net_udp_close(IUnsafeNet& net, std::string_view socket_id);

struct NetCallRecord {
  std::string op;
  std::string a;
  std::string b;
  int index = 0;
  bool ok = true;
  std::string code;
  bool operator==(const NetCallRecord&) const = default;
};

class NetDouble final : public IUnsafeNet {
 public:
  NetDouble() = default;
  void set_permission(bool granted) { permission_granted_ = granted; }
  void set_grant(const ModGrant& grant) { set_permission(grant.allows("net", true)); }
  Result tcp_connect(std::string_view host, int port, int timeout_ms, std::string* out_id) override;
  Result tcp_send(std::string_view connection_id, std::string_view data) override;
  Result tcp_receive(std::string_view connection_id, int max_bytes, int timeout_ms,
                     std::string* out_data) override;
  Result tcp_close(std::string_view connection_id) override;
  Result tcp_listen(int port, std::string* out_id) override;
  Result tcp_accept(std::string_view listener_id, int timeout_ms, std::string* out_id) override;
  Result tcp_close_listener(std::string_view listener_id) override;
  Result udp_bind(int port, std::string* out_id) override;
  Result udp_send(std::string_view socket_id, std::string_view host, int port,
                  std::string_view data) override;
  Result udp_receive(std::string_view socket_id, int timeout_ms, UdpPacket* out) override;
  Result udp_close(std::string_view socket_id) override;
  const std::vector<NetCallRecord>& calls() const { return calls_; }
  std::string expect_calls(const std::vector<NetCallRecord>& expected) const;

 private:
  struct Channel {
    std::vector<std::string> to_client;
    std::vector<std::string> to_server;
    bool client_closed = false;
    bool server_closed = false;
  };
  struct Connection {
    std::string id;
    int side = 0;
    std::shared_ptr<Channel> channel;
  };
  struct Listener {
    std::string id;
    int port = 0;
    std::vector<std::string> pending;
  };
  struct Socket {
    std::string id;
    int port = 0;
    std::vector<UdpPacket> queue;
  };
  Result record(const char* op, std::string_view a, std::string_view b, int index, const Result& result);
  Result denied(const char* op, std::string_view a, std::string_view b, int index);
  Connection* find_connection(std::string_view id);
  Listener* find_listener(std::string_view id);
  Socket* find_socket(std::string_view id);
  bool permission_granted_ = false;
  int next_connection_ = 1;
  int next_listener_ = 1;
  int next_socket_ = 1;
  std::vector<Connection> connections_;
  std::vector<Listener> listeners_;
  std::vector<Socket> sockets_;
  std::vector<NetCallRecord> calls_;
};

}  // namespace gtts
