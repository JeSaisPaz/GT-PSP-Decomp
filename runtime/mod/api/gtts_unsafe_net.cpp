// gtts:unsafe/net live implementation: deterministic in-memory loopback TCP
// and UDP endpoints with bounded payloads, explicit allowlist and typed adapters.
#include "mod/api/gtts_unsafe_net.hpp"

namespace gtts {

namespace {

bool valid_net_id(std::string_view id) {
  if (id.empty() || id.size() > 32) return false;
  char first = id[0];
  if (!((first >= 'a' && first <= 'z') || (first >= '0' && first <= '9'))) return false;
  for (size_t i = 1; i < id.size(); ++i) {
    char c = id[i];
    bool ok = (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '_' || c == '.' || c == '-';
    if (!ok) return false;
  }
  return true;
}

Result validate_id(const char* field, std::string_view id) {
  if (!valid_net_id(id)) return Result::fail("invalid_id", std::string(field) + " must match [a-z0-9][a-z0-9_.-]{0,31}");
  return Result::success();
}

Result validate_port(int port) {
  if (port < 1024 || port > 65535) {
    return Result::fail("invalid_endpoint", "port must be in 1024..65535");
  }
  return Result::success();
}

Result validate_timeout(int timeout_ms) {
  if (timeout_ms < 1 || timeout_ms > 30000) {
    return Result::fail("invalid_endpoint", "timeoutMs must be in 1..30000");
  }
  return Result::success();
}

Result validate_endpoint(std::string_view host, int port, std::string* canonical_host) {
  if (host.empty() || host.size() > 255) {
    return Result::fail("invalid_endpoint", "host must be 1 to 255 characters");
  }
  for (char c : host) {
    bool ok = (c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') ||
              c == '.' || c == ':' || c == '-';
    if (!ok) return Result::fail("invalid_endpoint", "host contains an unsupported character");
  }
  Result r = validate_port(port);
  if (!r.ok) return r;
  if (host == "127.0.0.1" || host == "localhost") {
    if (canonical_host) *canonical_host = "127.0.0.1";
    return Result::success();
  }
  return Result::fail("endpoint_denied", "host is not in the endpoint allowlist: " + std::string(host));
}

Result validate_data(std::string_view data) {
  if (data.empty()) return Result::fail("invalid_data", "data must not be empty");
  if (data.size() > kNetMaxPayload) {
    return Result::fail("payload_too_large", "data exceeds 4096 bytes");
  }
  return Result::success();
}

Result queue_has_room(const std::vector<std::string>& queue, std::string_view data) {
  if (queue.size() >= kNetMaxQueueMessages) {
    return Result::fail("queue_full", "endpoint queue reached the 16 message limit");
  }
  size_t bytes = 0;
  for (const auto& message : queue) bytes += message.size();
  if (bytes + data.size() > kNetMaxQueueBytes) {
    return Result::fail("queue_full", "endpoint queue reached the 16384 byte limit");
  }
  return Result::success();
}

}  // namespace

Result call_net_tcp_connect(IUnsafeNet& net, std::string_view host, int port, int timeout_ms,
                            std::string* out_id) {
  std::string canonical;
  Result r = validate_endpoint(host, port, &canonical);
  if (!r.ok) return r;
  r = validate_timeout(timeout_ms);
  if (!r.ok) return r;
  return net.tcp_connect(canonical, port, timeout_ms, out_id);
}

Result call_net_tcp_send(IUnsafeNet& net, std::string_view connection_id, std::string_view data) {
  Result r = validate_id("connectionId", connection_id);
  if (!r.ok) return r;
  r = validate_data(data);
  if (!r.ok) return r;
  return net.tcp_send(connection_id, data);
}

Result call_net_tcp_receive(IUnsafeNet& net, std::string_view connection_id, int max_bytes, int timeout_ms,
                            std::string* out_data) {
  Result r = validate_id("connectionId", connection_id);
  if (!r.ok) return r;
  if (max_bytes < 1 || max_bytes > 4096) {
    return Result::fail("buffer_limit", "maxBytes must be in 1..4096");
  }
  r = validate_timeout(timeout_ms);
  if (!r.ok) return r;
  return net.tcp_receive(connection_id, max_bytes, timeout_ms, out_data);
}

Result call_net_tcp_close(IUnsafeNet& net, std::string_view connection_id) {
  Result r = validate_id("connectionId", connection_id);
  if (!r.ok) return r;
  return net.tcp_close(connection_id);
}

Result call_net_tcp_listen(IUnsafeNet& net, int port, std::string* out_id) {
  Result r = validate_port(port);
  if (!r.ok) return r;
  return net.tcp_listen(port, out_id);
}

Result call_net_tcp_accept(IUnsafeNet& net, std::string_view listener_id, int timeout_ms,
                           std::string* out_id) {
  Result r = validate_id("listenerId", listener_id);
  if (!r.ok) return r;
  r = validate_timeout(timeout_ms);
  if (!r.ok) return r;
  return net.tcp_accept(listener_id, timeout_ms, out_id);
}

Result call_net_tcp_close_listener(IUnsafeNet& net, std::string_view listener_id) {
  Result r = validate_id("listenerId", listener_id);
  if (!r.ok) return r;
  return net.tcp_close_listener(listener_id);
}

Result call_net_udp_bind(IUnsafeNet& net, int port, std::string* out_id) {
  Result r = validate_port(port);
  if (!r.ok) return r;
  return net.udp_bind(port, out_id);
}

Result call_net_udp_send(IUnsafeNet& net, std::string_view socket_id, std::string_view host, int port,
                         std::string_view data) {
  Result r = validate_id("socketId", socket_id);
  if (!r.ok) return r;
  std::string canonical;
  r = validate_endpoint(host, port, &canonical);
  if (!r.ok) return r;
  r = validate_data(data);
  if (!r.ok) return r;
  return net.udp_send(socket_id, canonical, port, data);
}

Result call_net_udp_receive(IUnsafeNet& net, std::string_view socket_id, int timeout_ms, UdpPacket* out) {
  Result r = validate_id("socketId", socket_id);
  if (!r.ok) return r;
  r = validate_timeout(timeout_ms);
  if (!r.ok) return r;
  return net.udp_receive(socket_id, timeout_ms, out);
}

Result call_net_udp_close(IUnsafeNet& net, std::string_view socket_id) {
  Result r = validate_id("socketId", socket_id);
  if (!r.ok) return r;
  return net.udp_close(socket_id);
}

// NetCore -------------------------------------------------------------------

Result NetCore::denied() const {
  return permission_granted_ ? Result::success()
                             : Result::fail("permission_denied", "the mod does not have the net permission");
}

NetCore::Connection* NetCore::find_connection(std::string_view id) {
  for (auto& conn : connections_) {
    if (conn.id == id) return &conn;
  }
  return nullptr;
}

NetCore::Listener* NetCore::find_listener(std::string_view id) {
  for (auto& listener : listeners_) {
    if (listener.id == id) return &listener;
  }
  return nullptr;
}

NetCore::Socket* NetCore::find_socket(std::string_view id) {
  for (auto& socket : sockets_) {
    if (socket.id == id) return &socket;
  }
  return nullptr;
}

Result NetCore::tcp_listen(int port, std::string* out_id) {
  Result r = denied();
  if (!r.ok) return r;
  for (const auto& listener : listeners_) {
    if (listener.port == port) return Result::fail("address_in_use", "port already in use");
  }
  if (listeners_.size() >= kNetMaxListeners) {
    return Result::fail("resource_limit", "listener limit reached");
  }
  Listener listener;
  listener.id = "listener-" + std::to_string(next_listener_++);
  listener.port = port;
  listeners_.push_back(listener);
  if (out_id) *out_id = listener.id;
  return Result::success();
}

Result NetCore::tcp_connect(std::string_view /*host*/, int port, int /*timeout_ms*/, std::string* out_id) {
  Result r = denied();
  if (!r.ok) return r;
  Listener* listener = nullptr;
  for (auto& l : listeners_) {
    if (l.port == port) {
      listener = &l;
      break;
    }
  }
  if (!listener) return Result::fail("connection_failed", "no listener at endpoint");
  if (listener->pending.size() >= kNetMaxPendingPerListener) {
    return Result::fail("resource_limit", "pending connection limit reached");
  }
  if (connections_.size() + 2 > kNetMaxConnections) {
    return Result::fail("resource_limit", "connection limit reached");
  }
  auto channel = std::make_shared<Channel>();
  Connection client;
  client.id = "conn-" + std::to_string(next_connection_++);
  client.side = 0;
  client.channel = channel;
  Connection server;
  server.id = "conn-" + std::to_string(next_connection_++);
  server.side = 1;
  server.channel = channel;
  const std::string client_id = client.id;
  const std::string server_id = server.id;
  connections_.push_back(std::move(client));
  connections_.push_back(std::move(server));
  listener->pending.push_back(server_id);
  if (out_id) *out_id = client_id;
  return Result::success();
}

Result NetCore::tcp_accept(std::string_view listener_id, int /*timeout_ms*/, std::string* out_id) {
  Result r = denied();
  if (!r.ok) return r;
  Listener* listener = find_listener(listener_id);
  if (!listener) return Result::fail("unknown_endpoint", "unknown listener: " + std::string(listener_id));
  if (listener->pending.empty()) return Result::fail("timeout", "no pending connection");
  if (out_id) *out_id = listener->pending.front();
  listener->pending.erase(listener->pending.begin());
  return Result::success();
}

Result NetCore::tcp_close_listener(std::string_view listener_id) {
  Result r = denied();
  if (!r.ok) return r;
  for (auto it = listeners_.begin(); it != listeners_.end(); ++it) {
    if (it->id == listener_id) {
      // Drop pending server ends and notify their clients through the channel.
      for (const auto& pending_id : it->pending) {
        for (auto cit = connections_.begin(); cit != connections_.end(); ++cit) {
          if (cit->id == pending_id) {
            cit->channel->server_closed = true;
            connections_.erase(cit);
            break;
          }
        }
      }
      listeners_.erase(it);
      return Result::success();
    }
  }
  return Result::fail("unknown_endpoint", "unknown listener: " + std::string(listener_id));
}

Result NetCore::tcp_send(std::string_view connection_id, std::string_view data) {
  Result r = denied();
  if (!r.ok) return r;
  Connection* conn = find_connection(connection_id);
  if (!conn) return Result::fail("unknown_endpoint", "unknown connection: " + std::string(connection_id));
  std::vector<std::string>& queue = conn->side == 0 ? conn->channel->to_server : conn->channel->to_client;
  Result qr = queue_has_room(queue, data);
  if (!qr.ok) return qr;
  queue.emplace_back(data);
  return Result::success();
}

Result NetCore::tcp_receive(std::string_view connection_id, int max_bytes, int /*timeout_ms*/,
                            std::string* out_data) {
  Result r = denied();
  if (!r.ok) return r;
  Connection* conn = find_connection(connection_id);
  if (!conn) return Result::fail("unknown_endpoint", "unknown connection: " + std::string(connection_id));
  std::vector<std::string>& queue = conn->side == 0 ? conn->channel->to_client : conn->channel->to_server;
  if (!queue.empty()) {
    if (queue.front().size() > static_cast<size_t>(max_bytes)) {
      return Result::fail("buffer_limit", "message exceeds maxBytes");
    }
    if (out_data) *out_data = queue.front();
    queue.erase(queue.begin());
    return Result::success();
  }
  const bool peer_closed = conn->side == 0 ? conn->channel->server_closed : conn->channel->client_closed;
  if (peer_closed) return Result::fail("connection_closed", "peer closed the connection");
  return Result::fail("timeout", "no queued data");
}

Result NetCore::tcp_close(std::string_view connection_id) {
  Result r = denied();
  if (!r.ok) return r;
  for (auto it = connections_.begin(); it != connections_.end(); ++it) {
    if (it->id == connection_id) {
      if (it->side == 0) it->channel->client_closed = true;
      else it->channel->server_closed = true;
      connections_.erase(it);
      return Result::success();
    }
  }
  return Result::fail("unknown_endpoint", "unknown connection: " + std::string(connection_id));
}

Result NetCore::udp_bind(int port, std::string* out_id) {
  Result r = denied();
  if (!r.ok) return r;
  for (const auto& socket : sockets_) {
    if (socket.port == port) return Result::fail("address_in_use", "port already bound");
  }
  if (sockets_.size() >= kNetMaxUdpSockets) {
    return Result::fail("resource_limit", "UDP socket limit reached");
  }
  Socket socket;
  socket.id = "udp-" + std::to_string(next_socket_++);
  socket.port = port;
  sockets_.push_back(socket);
  if (out_id) *out_id = socket.id;
  return Result::success();
}

Result NetCore::udp_send(std::string_view socket_id, std::string_view /*host*/, int port,
                         std::string_view data) {
  Result r = denied();
  if (!r.ok) return r;
  Socket* source = find_socket(socket_id);
  if (!source) return Result::fail("unknown_endpoint", "unknown socket: " + std::string(socket_id));
  for (auto& target : sockets_) {
    if (target.port == port) {
      if (target.queue.size() >= kNetMaxQueueMessages) {
        return Result::fail("queue_full", "endpoint queue reached the 16 message limit");
      }
      size_t bytes = 0;
      for (const auto& packet : target.queue) bytes += packet.data.size();
      if (bytes + data.size() > kNetMaxQueueBytes) {
        return Result::fail("queue_full", "endpoint queue reached the 16384 byte limit");
      }
      target.queue.push_back(UdpPacket{std::string(data), "127.0.0.1", source->port});
      break;
    }
  }
  return Result::success();
}

Result NetCore::udp_receive(std::string_view socket_id, int /*timeout_ms*/, UdpPacket* out) {
  Result r = denied();
  if (!r.ok) return r;
  Socket* socket = find_socket(socket_id);
  if (!socket) return Result::fail("unknown_endpoint", "unknown socket: " + std::string(socket_id));
  if (socket->queue.empty()) return Result::fail("timeout", "no queued datagram");
  if (out) *out = socket->queue.front();
  socket->queue.erase(socket->queue.begin());
  return Result::success();
}

Result NetCore::udp_close(std::string_view socket_id) {
  Result r = denied();
  if (!r.ok) return r;
  for (auto it = sockets_.begin(); it != sockets_.end(); ++it) {
    if (it->id == socket_id) {
      sockets_.erase(it);
      return Result::success();
    }
  }
  return Result::fail("unknown_endpoint", "unknown socket: " + std::string(socket_id));
}

}  // namespace gtts
