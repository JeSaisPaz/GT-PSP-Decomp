// gtts:unsafe/net standalone test double: fixture loopback semantics plus an
// asserted call contract. Kept in sync by gtts_unsafe_net_contract_tests.
#include "mod/api/gtts_unsafe_net.hpp"

namespace gtts {

namespace {

Result double_queue_has_room(const std::vector<std::string>& queue, std::string_view data) {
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

Result NetDouble::record(const char* op, std::string_view a, std::string_view b, int index,
                         const Result& result) {
  calls_.push_back(NetCallRecord{op, std::string(a), std::string(b), index, result.ok,
                                 result.ok ? "" : result.code});
  return result;
}

Result NetDouble::denied(const char* op, std::string_view a, std::string_view b, int index) {
  return record(op, a, b, index,
                Result::fail("permission_denied", "the mod does not have the net permission"));
}

NetDouble::Connection* NetDouble::find_connection(std::string_view id) {
  for (auto& conn : connections_) {
    if (conn.id == id) return &conn;
  }
  return nullptr;
}

NetDouble::Listener* NetDouble::find_listener(std::string_view id) {
  for (auto& listener : listeners_) {
    if (listener.id == id) return &listener;
  }
  return nullptr;
}

NetDouble::Socket* NetDouble::find_socket(std::string_view id) {
  for (auto& socket : sockets_) {
    if (socket.id == id) return &socket;
  }
  return nullptr;
}

Result NetDouble::tcp_listen(int port, std::string* out_id) {
  if (!permission_granted_) return denied("tcpListen", {}, {}, port);
  for (const auto& listener : listeners_) {
    if (listener.port == port) {
      return record("tcpListen", {}, {}, port,
                    Result::fail("address_in_use", "port already in use"));
    }
  }
  if (listeners_.size() >= kNetMaxListeners) {
    return record("tcpListen", {}, {}, port,
                  Result::fail("resource_limit", "listener limit reached"));
  }
  Listener listener;
  listener.id = "listener-" + std::to_string(next_listener_++);
  listener.port = port;
  listeners_.push_back(listener);
  if (out_id) *out_id = listener.id;
  return record("tcpListen", {}, {}, port, Result::success());
}

Result NetDouble::tcp_connect(std::string_view host, int port, int /*timeout_ms*/, std::string* out_id) {
  if (!permission_granted_) return denied("tcpConnect", host, {}, port);
  Listener* listener = nullptr;
  for (auto& l : listeners_) {
    if (l.port == port) {
      listener = &l;
      break;
    }
  }
  if (!listener) {
    return record("tcpConnect", host, {}, port,
                  Result::fail("connection_failed", "no listener at endpoint"));
  }
  if (listener->pending.size() >= kNetMaxPendingPerListener) {
    return record("tcpConnect", host, {}, port,
                  Result::fail("resource_limit", "pending connection limit reached"));
  }
  if (connections_.size() + 2 > kNetMaxConnections) {
    return record("tcpConnect", host, {}, port,
                  Result::fail("resource_limit", "connection limit reached"));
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
  return record("tcpConnect", host, {}, port, Result::success());
}

Result NetDouble::tcp_accept(std::string_view listener_id, int timeout_ms, std::string* out_id) {
  if (!permission_granted_) return denied("tcpAccept", listener_id, {}, timeout_ms);
  Listener* listener = find_listener(listener_id);
  if (!listener) {
    return record("tcpAccept", listener_id, {}, timeout_ms,
                  Result::fail("unknown_endpoint", "unknown listener: " + std::string(listener_id)));
  }
  if (listener->pending.empty()) {
    return record("tcpAccept", listener_id, {}, timeout_ms, Result::fail("timeout", "no pending connection"));
  }
  if (out_id) *out_id = listener->pending.front();
  listener->pending.erase(listener->pending.begin());
  return record("tcpAccept", listener_id, {}, timeout_ms, Result::success());
}

Result NetDouble::tcp_close_listener(std::string_view listener_id) {
  if (!permission_granted_) return denied("tcpCloseListener", listener_id, {}, 0);
  for (auto it = listeners_.begin(); it != listeners_.end(); ++it) {
    if (it->id == listener_id) {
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
      return record("tcpCloseListener", listener_id, {}, 0, Result::success());
    }
  }
  return record("tcpCloseListener", listener_id, {}, 0,
                Result::fail("unknown_endpoint", "unknown listener: " + std::string(listener_id)));
}

Result NetDouble::tcp_send(std::string_view connection_id, std::string_view data) {
  if (!permission_granted_) return denied("tcpSend", connection_id, data, 0);
  Connection* conn = find_connection(connection_id);
  if (!conn) {
    return record("tcpSend", connection_id, data, 0,
                  Result::fail("unknown_endpoint", "unknown connection: " + std::string(connection_id)));
  }
  std::vector<std::string>& queue = conn->side == 0 ? conn->channel->to_server : conn->channel->to_client;
  Result qr = double_queue_has_room(queue, data);
  if (!qr.ok) return record("tcpSend", connection_id, data, 0, qr);
  queue.emplace_back(data);
  return record("tcpSend", connection_id, data, 0, Result::success());
}

Result NetDouble::tcp_receive(std::string_view connection_id, int max_bytes, int timeout_ms,
                              std::string* out_data) {
  if (!permission_granted_) {
    return denied("tcpReceive", connection_id, std::to_string(timeout_ms), max_bytes);
  }
  Connection* conn = find_connection(connection_id);
  if (!conn) {
    return record("tcpReceive", connection_id, std::to_string(timeout_ms), max_bytes,
                  Result::fail("unknown_endpoint", "unknown connection: " + std::string(connection_id)));
  }
  std::vector<std::string>& queue = conn->side == 0 ? conn->channel->to_client : conn->channel->to_server;
  if (!queue.empty()) {
    if (queue.front().size() > static_cast<size_t>(max_bytes)) {
      return record("tcpReceive", connection_id, std::to_string(timeout_ms), max_bytes,
                    Result::fail("buffer_limit", "message exceeds maxBytes"));
    }
    if (out_data) *out_data = queue.front();
    queue.erase(queue.begin());
    return record("tcpReceive", connection_id, std::to_string(timeout_ms), max_bytes, Result::success());
  }
  const bool peer_closed = conn->side == 0 ? conn->channel->server_closed : conn->channel->client_closed;
  if (peer_closed) {
    return record("tcpReceive", connection_id, std::to_string(timeout_ms), max_bytes,
                  Result::fail("connection_closed", "peer closed the connection"));
  }
  return record("tcpReceive", connection_id, std::to_string(timeout_ms), max_bytes,
                Result::fail("timeout", "no queued data"));
}

Result NetDouble::tcp_close(std::string_view connection_id) {
  if (!permission_granted_) return denied("tcpClose", connection_id, {}, 0);
  for (auto it = connections_.begin(); it != connections_.end(); ++it) {
    if (it->id == connection_id) {
      if (it->side == 0) it->channel->client_closed = true;
      else it->channel->server_closed = true;
      connections_.erase(it);
      return record("tcpClose", connection_id, {}, 0, Result::success());
    }
  }
  return record("tcpClose", connection_id, {}, 0,
                Result::fail("unknown_endpoint", "unknown connection: " + std::string(connection_id)));
}

Result NetDouble::udp_bind(int port, std::string* out_id) {
  if (!permission_granted_) return denied("udpBind", {}, {}, port);
  for (const auto& socket : sockets_) {
    if (socket.port == port) {
      return record("udpBind", {}, {}, port, Result::fail("address_in_use", "port already bound"));
    }
  }
  if (sockets_.size() >= kNetMaxUdpSockets) {
    return record("udpBind", {}, {}, port,
                  Result::fail("resource_limit", "UDP socket limit reached"));
  }
  Socket socket;
  socket.id = "udp-" + std::to_string(next_socket_++);
  socket.port = port;
  sockets_.push_back(socket);
  if (out_id) *out_id = socket.id;
  return record("udpBind", {}, {}, port, Result::success());
}

Result NetDouble::udp_send(std::string_view socket_id, std::string_view host, int port,
                           std::string_view data) {
  if (!permission_granted_) return denied("udpSend", socket_id, host, port);
  Socket* source = find_socket(socket_id);
  if (!source) {
    return record("udpSend", socket_id, host, port,
                  Result::fail("unknown_endpoint", "unknown socket: " + std::string(socket_id)));
  }
  for (auto& target : sockets_) {
    if (target.port == port) {
      if (target.queue.size() >= kNetMaxQueueMessages) {
        return record("udpSend", socket_id, host, port,
                      Result::fail("queue_full", "endpoint queue reached the 16 message limit"));
      }
      size_t bytes = 0;
      for (const auto& packet : target.queue) bytes += packet.data.size();
      if (bytes + data.size() > kNetMaxQueueBytes) {
        return record("udpSend", socket_id, host, port,
                      Result::fail("queue_full", "endpoint queue reached the 16384 byte limit"));
      }
      target.queue.push_back(UdpPacket{std::string(data), "127.0.0.1", source->port});
      break;
    }
  }
  return record("udpSend", socket_id, host, port, Result::success());
}

Result NetDouble::udp_receive(std::string_view socket_id, int timeout_ms, UdpPacket* out) {
  if (!permission_granted_) return denied("udpReceive", socket_id, {}, timeout_ms);
  Socket* socket = find_socket(socket_id);
  if (!socket) {
    return record("udpReceive", socket_id, {}, timeout_ms,
                  Result::fail("unknown_endpoint", "unknown socket: " + std::string(socket_id)));
  }
  if (socket->queue.empty()) {
    return record("udpReceive", socket_id, {}, timeout_ms, Result::fail("timeout", "no queued datagram"));
  }
  if (out) *out = socket->queue.front();
  socket->queue.erase(socket->queue.begin());
  return record("udpReceive", socket_id, {}, timeout_ms, Result::success());
}

Result NetDouble::udp_close(std::string_view socket_id) {
  if (!permission_granted_) return denied("udpClose", socket_id, {}, 0);
  for (auto it = sockets_.begin(); it != sockets_.end(); ++it) {
    if (it->id == socket_id) {
      sockets_.erase(it);
      return record("udpClose", socket_id, {}, 0, Result::success());
    }
  }
  return record("udpClose", socket_id, {}, 0,
                Result::fail("unknown_endpoint", "unknown socket: " + std::string(socket_id)));
}

std::string NetDouble::expect_calls(const std::vector<NetCallRecord>& expected) const {
  if (calls_.size() != expected.size()) {
    return "expected " + std::to_string(expected.size()) + " calls, got " + std::to_string(calls_.size());
  }
  for (size_t i = 0; i < calls_.size(); ++i) {
    if (!(calls_[i] == expected[i])) {
      return "call " + std::to_string(i) + " mismatch: expected " + expected[i].op + "/" + expected[i].a +
             "/" + expected[i].b + " idx=" + std::to_string(expected[i].index) +
             " ok=" + (expected[i].ok ? "1" : "0") + " code=" + expected[i].code + ", got " +
             calls_[i].op + "/" + calls_[i].a + "/" + calls_[i].b + " idx=" + std::to_string(calls_[i].index) +
             " ok=" + (calls_[i].ok ? "1" : "0") + " code=" + calls_[i].code;
    }
  }
  return {};
}

}  // namespace gtts
