// gtts:unsafe/net runtime tests: endpoint validation/allowlist, loopback TCP
// and UDP flows, bounds, timeouts, close semantics and permission denial.
#include <cstdio>
#include <string>

#include "mod/api/gtts_unsafe_net.hpp"

static int g_failures = 0;

#define CHECK(cond)                                                          \
  do {                                                                       \
    if (!(cond)) {                                                           \
      std::fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond);  \
      ++g_failures;                                                          \
    }                                                                        \
  } while (0)

using namespace gtts;

static std::string describe(const Result& r) {
  return r.ok ? "ok" : "error:" + r.code;
}

int main() {
  // Endpoint validation and allowlist.
  NetCore net(true);
  std::string id;
  CHECK(describe(call_net_tcp_listen(net, 80, &id)) == "error:invalid_endpoint");
  CHECK(describe(call_net_tcp_listen(net, 0, &id)) == "error:invalid_endpoint");
  CHECK(describe(call_net_tcp_listen(net, 65536, &id)) == "error:invalid_endpoint");
  CHECK(describe(call_net_udp_bind(net, 80, &id)) == "error:invalid_endpoint");
  CHECK(describe(call_net_tcp_connect(net, "127.0.0.1", 35000, 0, &id)) == "error:invalid_endpoint");
  CHECK(describe(call_net_tcp_connect(net, "127.0.0.1", 35000, 30001, &id)) == "error:invalid_endpoint");
  CHECK(describe(call_net_tcp_connect(net, "", 35000, 1000, &id)) == "error:invalid_endpoint");
  CHECK(describe(call_net_tcp_connect(net, "bad host", 35000, 1000, &id)) == "error:invalid_endpoint");
  CHECK(describe(call_net_tcp_connect(net, "example.com", 35000, 1000, &id)) == "error:endpoint_denied");
  CHECK(describe(call_net_tcp_connect(net, "192.168.1.10", 35000, 1000, &id)) == "error:endpoint_denied");
  CHECK(describe(call_net_udp_send(net, "Bad Id", "127.0.0.1", 35000, "x")) == "error:invalid_id");
  CHECK(describe(call_net_udp_send(net, "udp-1", "example.com", 35000, "x")) == "error:endpoint_denied");

  // TCP loopback flow.
  std::string listener_id, client_id, server_id;
  CHECK(describe(call_net_tcp_listen(net, 35000, &listener_id)) == "ok" && listener_id == "listener-1");
  CHECK(describe(call_net_tcp_listen(net, 35000, &id)) == "error:address_in_use");
  CHECK(describe(call_net_tcp_connect(net, "localhost", 35000, 1000, &client_id)) == "ok");
  CHECK(client_id == "conn-1");
  CHECK(describe(call_net_tcp_accept(net, listener_id, 1000, &server_id)) == "ok" && server_id == "conn-2");
  CHECK(describe(call_net_tcp_accept(net, listener_id, 1000, &id)) == "error:timeout");
  CHECK(describe(call_net_tcp_send(net, client_id, "ping")) == "ok");
  CHECK(describe(call_net_tcp_send(net, server_id, "pong")) == "ok");
  std::string data;
  CHECK(describe(call_net_tcp_receive(net, server_id, 4, 1000, &data)) == "ok" && data == "ping");
  CHECK(describe(call_net_tcp_receive(net, server_id, 16, 1000, &data)) == "error:timeout");
  CHECK(describe(call_net_tcp_receive(net, client_id, 32, 1000, &data)) == "ok" && data == "pong");
  CHECK(describe(call_net_tcp_send(net, client_id, "hello")) == "ok");
  CHECK(describe(call_net_tcp_receive(net, server_id, 2, 1000, &data)) == "error:buffer_limit");
  CHECK(describe(call_net_tcp_receive(net, server_id, 5, 1000, &data)) == "ok" && data == "hello");
  CHECK(describe(call_net_tcp_receive(net, server_id, 0, 1000, &data)) == "error:buffer_limit");
  CHECK(describe(call_net_tcp_send(net, client_id, "")) == "error:invalid_data");
  CHECK(describe(call_net_tcp_send(net, client_id, std::string(4097, 'x'))) == "error:payload_too_large");
  CHECK(describe(call_net_tcp_send(net, "missing", "x")) == "error:unknown_endpoint");
  CHECK(describe(call_net_tcp_receive(net, "missing", 4, 1000, &data)) == "error:unknown_endpoint");
  CHECK(describe(call_net_tcp_accept(net, "missing", 1000, &id)) == "error:unknown_endpoint");
  CHECK(describe(call_net_tcp_send(net, "Bad Id", "x")) == "error:invalid_id");
  // Close semantics: peer closed and queue drained -> connection_closed.
  CHECK(describe(call_net_tcp_close(net, client_id)) == "ok");
  CHECK(describe(call_net_tcp_send(net, client_id, "x")) == "error:unknown_endpoint");
  CHECK(describe(call_net_tcp_close(net, client_id)) == "error:unknown_endpoint");
  CHECK(describe(call_net_tcp_receive(net, server_id, 16, 1000, &data)) == "error:connection_closed");
  CHECK(describe(call_net_tcp_close_listener(net, listener_id)) == "ok");
  CHECK(describe(call_net_tcp_close_listener(net, listener_id)) == "error:unknown_endpoint");
  CHECK(describe(call_net_tcp_connect(net, "127.0.0.1", 35000, 1000, &id)) == "error:connection_failed");

  // UDP loopback flow.
  std::string sock_a, sock_b;
  CHECK(describe(call_net_udp_bind(net, 36000, &sock_a)) == "ok");
  CHECK(describe(call_net_udp_bind(net, 36000, &id)) == "error:address_in_use");
  CHECK(describe(call_net_udp_bind(net, 36001, &sock_b)) == "ok");
  CHECK(describe(call_net_udp_send(net, sock_a, "127.0.0.1", 36001, "hello")) == "ok");
  UdpPacket packet;
  CHECK(describe(call_net_udp_receive(net, sock_b, 1000, &packet)) == "ok");
  CHECK(packet.data == "hello" && packet.host == "127.0.0.1" && packet.port == 36000);
  CHECK(describe(call_net_udp_receive(net, sock_b, 1000, &packet)) == "error:timeout");
  CHECK(describe(call_net_udp_send(net, sock_a, "127.0.0.1", 36001, "")) == "error:invalid_data");
  CHECK(describe(call_net_udp_send(net, sock_a, "127.0.0.1", 36001, std::string(4097, 'x'))) == "error:payload_too_large");
  CHECK(describe(call_net_udp_send(net, sock_a, "example.com", 36001, "x")) == "error:endpoint_denied");
  CHECK(describe(call_net_udp_send(net, sock_a, "127.0.0.1", 80, "x")) == "error:invalid_endpoint");
  CHECK(describe(call_net_udp_send(net, "missing", "127.0.0.1", 36001, "x")) == "error:unknown_endpoint");
  CHECK(describe(call_net_udp_receive(net, "missing", 1000, &packet)) == "error:unknown_endpoint");
  CHECK(describe(call_net_udp_send(net, sock_a, "127.0.0.1", 36009, "drop")) == "ok");  // UDP fire-and-forget
  CHECK(describe(call_net_udp_receive(net, sock_a, 1000, &packet)) == "error:timeout");
  CHECK(describe(call_net_udp_close(net, sock_a)) == "ok");
  CHECK(describe(call_net_udp_close(net, sock_a)) == "error:unknown_endpoint");
  CHECK(describe(call_net_udp_send(net, sock_a, "127.0.0.1", 36001, "x")) == "error:unknown_endpoint");
  CHECK(describe(call_net_udp_bind(net, 36000, &id)) == "ok");  // port reusable after close

  // Permission denial applies to every operation.
  NetCore denied(false);
  CHECK(describe(call_net_tcp_listen(denied, 35100, &id)) == "error:permission_denied");
  CHECK(describe(call_net_tcp_connect(denied, "127.0.0.1", 35100, 1000, &id)) == "error:permission_denied");
  CHECK(describe(call_net_udp_bind(denied, 36100, &id)) == "error:permission_denied");
  CHECK(describe(call_net_udp_close(denied, "udp-1")) == "error:permission_denied");
  CHECK(describe(call_net_tcp_send(denied, "conn-1", "x")) == "error:permission_denied");

  // V11 H7: table/queue caps, listener-close cleanup and default-deny grant.
  {
    NetCore capped(true);
    std::string ids[5];
    for (int i = 0; i < static_cast<int>(kNetMaxListeners); ++i) {
      CHECK(describe(call_net_tcp_listen(capped, 37000 + i, &ids[i])) == "ok");
    }
    CHECK(describe(call_net_tcp_listen(capped, 37000 + static_cast<int>(kNetMaxListeners), &ids[4])) ==
          "error:resource_limit");

    NetCore cleanup(true);
    std::string listener_id, client_id;
    CHECK(describe(call_net_tcp_listen(cleanup, 37100, &listener_id)) == "ok");
    CHECK(describe(call_net_tcp_connect(cleanup, "127.0.0.1", 37100, 1000, &client_id)) == "ok");
    CHECK(describe(call_net_tcp_close_listener(cleanup, listener_id)) == "ok");
    CHECK(describe(call_net_tcp_receive(cleanup, client_id, 16, 1000, &data)) == "error:connection_closed");

    NetCore pending_cap(true);
    std::string pending_listener;
    CHECK(describe(call_net_tcp_listen(pending_cap, 37200, &pending_listener)) == "ok");
    for (int i = 0; i < static_cast<int>(kNetMaxPendingPerListener); ++i) {
      CHECK(describe(call_net_tcp_connect(pending_cap, "127.0.0.1", 37200, 1000, &id)) == "ok");
    }
    CHECK(describe(call_net_tcp_connect(pending_cap, "127.0.0.1", 37200, 1000, &id)) == "error:resource_limit");

    NetCore conn_cap(true);
    std::string conn_listeners[4];
    for (int i = 0; i < 4; ++i) {
      CHECK(describe(call_net_tcp_listen(conn_cap, 37300 + i, &conn_listeners[i])) == "ok");
    }
    bool hit_conn_limit = false;
    for (int l = 0; l < 4 && !hit_conn_limit; ++l) {
      for (int n = 0; n < static_cast<int>(kNetMaxPendingPerListener); ++n) {
        const Result r = call_net_tcp_connect(conn_cap, "127.0.0.1", 37300 + l, 1000, &id);
        if (!r.ok && r.code == "resource_limit") {
          hit_conn_limit = true;
          break;
        }
        CHECK(r.ok);
      }
    }
    CHECK(hit_conn_limit);

    NetCore queue_cap(true);
    std::string q_listener, q_client, q_server;
    CHECK(describe(call_net_tcp_listen(queue_cap, 37400, &q_listener)) == "ok");
    CHECK(describe(call_net_tcp_connect(queue_cap, "127.0.0.1", 37400, 1000, &q_client)) == "ok");
    CHECK(describe(call_net_tcp_accept(queue_cap, q_listener, 1000, &q_server)) == "ok");
    for (int i = 0; i < static_cast<int>(kNetMaxQueueMessages); ++i) {
      CHECK(describe(call_net_tcp_send(queue_cap, q_client, "x")) == "ok");
    }
    CHECK(describe(call_net_tcp_send(queue_cap, q_client, "x")) == "error:queue_full");
    for (int i = 0; i < static_cast<int>(kNetMaxQueueMessages); ++i) {
      CHECK(describe(call_net_tcp_receive(queue_cap, q_server, 16, 1000, &data)) == "ok");
    }
    for (int i = 0; i < 4; ++i) {
      CHECK(describe(call_net_tcp_send(queue_cap, q_client, std::string(kNetMaxPayload, 'y'))) == "ok");
    }
    CHECK(describe(call_net_tcp_send(queue_cap, q_client, "z")) == "error:queue_full");

    NetCore udp_cap(true);
    std::string udp_ids[5];
    for (int i = 0; i < static_cast<int>(kNetMaxUdpSockets); ++i) {
      CHECK(describe(call_net_udp_bind(udp_cap, 37500 + i, &udp_ids[i])) == "ok");
    }
    CHECK(describe(call_net_udp_bind(udp_cap, 37500 + static_cast<int>(kNetMaxUdpSockets), &udp_ids[4])) ==
          "error:resource_limit");

    NetCore udp_queue(true);
    std::string udp_a, udp_b;
    CHECK(describe(call_net_udp_bind(udp_queue, 37600, &udp_a)) == "ok");
    CHECK(describe(call_net_udp_bind(udp_queue, 37601, &udp_b)) == "ok");
    for (int i = 0; i < static_cast<int>(kNetMaxQueueMessages); ++i) {
      CHECK(describe(call_net_udp_send(udp_queue, udp_a, "127.0.0.1", 37601, "x")) == "ok");
    }
    CHECK(describe(call_net_udp_send(udp_queue, udp_a, "127.0.0.1", 37601, "x")) == "error:queue_full");
    for (int i = 0; i < static_cast<int>(kNetMaxQueueMessages); ++i) {
      CHECK(describe(call_net_udp_receive(udp_queue, udp_b, 1000, &packet)) == "ok");
    }
    for (int i = 0; i < 4; ++i) {
      CHECK(describe(call_net_udp_send(udp_queue, udp_a, "127.0.0.1", 37601, std::string(kNetMaxPayload, 'q'))) == "ok");
    }
    CHECK(describe(call_net_udp_send(udp_queue, udp_a, "127.0.0.1", 37601, "q")) == "error:queue_full");

    ModGrant net_grant;
    net_grant.mod_id = "net-regression";
    net_grant.permissions = {"net"};
    net_grant.unsafe = true;
    net_grant.player_granted = true;
    NetCore default_net;
    CHECK(describe(call_net_tcp_listen(default_net, 37700, &id)) == "error:permission_denied");
    default_net.set_grant(net_grant);
    CHECK(describe(call_net_tcp_listen(default_net, 37700, &id)) == "ok");
  }

  if (g_failures) {
    std::fprintf(stderr, "gtts_unsafe_net_tests: %d failure(s)\n", g_failures);
    return 1;
  }
  std::printf("gtts_unsafe_net_tests: PASS (endpoint validation, TCP/UDP loopback, bounds, permissions)\n");
  return 0;
}
