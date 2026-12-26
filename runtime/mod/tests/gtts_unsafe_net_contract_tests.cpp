// Shared contract test: gtts:unsafe/net loopback core and standalone double
// produce identical results/observations and matching call records.
#include <cstdio>
#include <string>
#include <vector>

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

struct Observation {
  std::vector<std::string> outcomes;
  bool operator==(const Observation&) const = default;
};

static std::string describe(const Result& r) {
  return r.ok ? "ok" : "error:" + r.code;
}

static void note(Observation& obs, const Result& r, const std::string& value = {}) {
  obs.outcomes.push_back(describe(r) + (value.empty() ? "" : ":" + value));
}

static Observation scenario(IUnsafeNet& net) {
  Observation obs;
  std::string listener, client, server, sock_a, sock_b, data, id;
  Result r;
  r = call_net_tcp_listen(net, 80, &id);
  note(obs, r);
  r = call_net_tcp_listen(net, 35000, &listener);
  note(obs, r, r.ok ? listener : "");
  r = call_net_tcp_listen(net, 35000, &id);
  note(obs, r);
  r = call_net_tcp_connect(net, "example.com", 35000, 1000, &id);
  note(obs, r);
  r = call_net_tcp_connect(net, "localhost", 35000, 1000, &client);
  note(obs, r, r.ok ? client : "");
  r = call_net_tcp_accept(net, listener, 1000, &server);
  note(obs, r, r.ok ? server : "");
  r = call_net_tcp_accept(net, listener, 1000, &id);
  note(obs, r);
  r = call_net_tcp_send(net, client, "ping");
  note(obs, r);
  r = call_net_tcp_receive(net, server, 16, 1000, &data);
  note(obs, r, r.ok ? data : "");
  r = call_net_tcp_receive(net, server, 16, 1000, &data);
  note(obs, r);
  r = call_net_tcp_send(net, client, "hello");
  note(obs, r);
  r = call_net_tcp_receive(net, server, 2, 1000, &data);
  note(obs, r);
  r = call_net_tcp_receive(net, server, 5, 1000, &data);
  note(obs, r, r.ok ? data : "");
  r = call_net_tcp_send(net, server, "pong");
  note(obs, r);
  r = call_net_tcp_receive(net, client, 16, 1000, &data);
  note(obs, r, r.ok ? data : "");
  r = call_net_tcp_close(net, client);
  note(obs, r);
  r = call_net_tcp_receive(net, server, 16, 1000, &data);
  note(obs, r);
  r = call_net_tcp_close(net, client);
  note(obs, r);
  r = call_net_tcp_close_listener(net, listener);
  note(obs, r);
  r = call_net_tcp_close_listener(net, "missing");
  note(obs, r);
  r = call_net_tcp_connect(net, "127.0.0.1", 35000, 1000, &id);
  note(obs, r);
  r = call_net_udp_bind(net, 36000, &sock_a);
  note(obs, r, r.ok ? sock_a : "");
  r = call_net_udp_bind(net, 36000, &id);
  note(obs, r);
  r = call_net_udp_bind(net, 36001, &sock_b);
  note(obs, r, r.ok ? sock_b : "");
  r = call_net_udp_send(net, sock_a, "127.0.0.1", 36001, "hello");
  note(obs, r);
  UdpPacket packet;
  r = call_net_udp_receive(net, sock_b, 1000, &packet);
  note(obs, r, r.ok ? packet.data + "@" + packet.host + ":" + std::to_string(packet.port) : "");
  r = call_net_udp_receive(net, sock_b, 1000, &packet);
  note(obs, r);
  r = call_net_udp_send(net, "missing", "127.0.0.1", 36001, "x");
  note(obs, r);
  r = call_net_udp_close(net, sock_a);
  note(obs, r);
  r = call_net_udp_close(net, sock_a);
  note(obs, r);
  r = call_net_udp_send(net, "Bad Id", "127.0.0.1", 36001, "x");
  note(obs, r);
  return obs;
}

static Observation cap_scenario(IUnsafeNet& net) {
  Observation obs;
  std::string ids[5], listener, client, server, data, udp_ids[5];
  Result r;
  for (int i = 0; i < static_cast<int>(kNetMaxListeners); ++i) {
    r = call_net_tcp_listen(net, 37000 + i, &ids[i]);
    note(obs, r, r.ok ? ids[i] : "");
  }
  r = call_net_tcp_listen(net, 37000 + static_cast<int>(kNetMaxListeners), &ids[4]);
  note(obs, r);
  for (int i = 0; i < static_cast<int>(kNetMaxListeners); ++i) {
    r = call_net_tcp_close_listener(net, ids[i]);
    note(obs, r);
  }
  r = call_net_tcp_listen(net, 37200, &listener);
  note(obs, r, r.ok ? listener : "");
  r = call_net_tcp_connect(net, "127.0.0.1", 37200, 1000, &client);
  note(obs, r, r.ok ? client : "");
  r = call_net_tcp_accept(net, listener, 1000, &server);
  note(obs, r, r.ok ? server : "");
  for (int i = 0; i < static_cast<int>(kNetMaxQueueMessages); ++i) {
    r = call_net_tcp_send(net, client, "x");
    note(obs, r);
  }
  r = call_net_tcp_send(net, client, "x");
  note(obs, r);
  for (int i = 0; i < static_cast<int>(kNetMaxQueueMessages); ++i) {
    r = call_net_tcp_receive(net, server, 16, 1000, &data);
    note(obs, r, r.ok ? data : "");
  }
  r = call_net_tcp_send(net, client, std::string(kNetMaxPayload, 'y'));
  note(obs, r);
  r = call_net_tcp_receive(net, server, static_cast<int>(kNetMaxPayload), 1000, &data);
  note(obs, r, r.ok ? std::to_string(data.size()) : "");
  r = call_net_tcp_close_listener(net, listener);
  note(obs, r);
  std::string pending_listener, pending_client;
  r = call_net_tcp_listen(net, 37201, &pending_listener);
  note(obs, r, r.ok ? pending_listener : "");
  r = call_net_tcp_connect(net, "127.0.0.1", 37201, 1000, &pending_client);
  note(obs, r, r.ok ? pending_client : "");
  r = call_net_tcp_close_listener(net, pending_listener);
  note(obs, r);
  r = call_net_tcp_receive(net, pending_client, 16, 1000, &data);
  note(obs, r);
  // Queue byte cap: 4 * 4096 = 16384 fits, a 5th message is queue_full.
  r = call_net_udp_bind(net, 37400, &udp_ids[0]);
  note(obs, r, r.ok ? udp_ids[0] : "");
  r = call_net_udp_bind(net, 37401, &udp_ids[1]);
  note(obs, r, r.ok ? udp_ids[1] : "");
  for (int i = 0; i < 4; ++i) {
    r = call_net_udp_send(net, udp_ids[0], "127.0.0.1", 37401, std::string(kNetMaxPayload, 'z'));
    note(obs, r);
  }
  r = call_net_udp_send(net, udp_ids[0], "127.0.0.1", 37401, "z");
  note(obs, r);
  r = call_net_udp_close(net, udp_ids[0]);
  note(obs, r);
  r = call_net_udp_close(net, udp_ids[1]);
  note(obs, r);
  for (int i = 0; i < static_cast<int>(kNetMaxUdpSockets); ++i) {
    r = call_net_udp_bind(net, 37500 + i, &udp_ids[i]);
    note(obs, r, r.ok ? udp_ids[i] : "");
  }
  r = call_net_udp_bind(net, 37500 + static_cast<int>(kNetMaxUdpSockets), &udp_ids[4]);
  note(obs, r);
  return obs;
}

static void add(std::vector<NetCallRecord>& out, const char* op, const char* a, const char* b, int index,
                bool ok, const char* code) {
  out.push_back(NetCallRecord{op, a, b, index, ok, code});
}

int main() {
  NetCore core(true);
  NetDouble dbl;
  dbl.set_permission(true);
  const Observation live = scenario(core);
  const Observation dbl_obs = scenario(dbl);
  CHECK(live == dbl_obs);
  if (!(live == dbl_obs)) {
    for (size_t i = 0; i < live.outcomes.size() && i < dbl_obs.outcomes.size(); ++i) {
      if (live.outcomes[i] != dbl_obs.outcomes[i]) {
        std::fprintf(stderr, "observation %zu: live=%s double=%s\n", i, live.outcomes[i].c_str(),
                     dbl_obs.outcomes[i].c_str());
        break;
      }
    }
  }

  std::vector<NetCallRecord> expected;
  add(expected, "tcpListen", "", "", 35000, true, "");
  add(expected, "tcpListen", "", "", 35000, false, "address_in_use");
  add(expected, "tcpConnect", "127.0.0.1", "", 35000, true, "");
  add(expected, "tcpAccept", "listener-1", "", 1000, true, "");
  add(expected, "tcpAccept", "listener-1", "", 1000, false, "timeout");
  add(expected, "tcpSend", "conn-1", "ping", 0, true, "");
  add(expected, "tcpReceive", "conn-2", "1000", 16, true, "");
  add(expected, "tcpReceive", "conn-2", "1000", 16, false, "timeout");
  add(expected, "tcpSend", "conn-1", "hello", 0, true, "");
  add(expected, "tcpReceive", "conn-2", "1000", 2, false, "buffer_limit");
  add(expected, "tcpReceive", "conn-2", "1000", 5, true, "");
  add(expected, "tcpSend", "conn-2", "pong", 0, true, "");
  add(expected, "tcpReceive", "conn-1", "1000", 16, true, "");
  add(expected, "tcpClose", "conn-1", "", 0, true, "");
  add(expected, "tcpReceive", "conn-2", "1000", 16, false, "connection_closed");
  add(expected, "tcpClose", "conn-1", "", 0, false, "unknown_endpoint");
  add(expected, "tcpCloseListener", "listener-1", "", 0, true, "");
  add(expected, "tcpCloseListener", "missing", "", 0, false, "unknown_endpoint");
  add(expected, "tcpConnect", "127.0.0.1", "", 35000, false, "connection_failed");
  add(expected, "udpBind", "", "", 36000, true, "");
  add(expected, "udpBind", "", "", 36000, false, "address_in_use");
  add(expected, "udpBind", "", "", 36001, true, "");
  add(expected, "udpSend", "udp-1", "127.0.0.1", 36001, true, "");
  add(expected, "udpReceive", "udp-2", "", 1000, true, "");
  add(expected, "udpReceive", "udp-2", "", 1000, false, "timeout");
  add(expected, "udpSend", "missing", "127.0.0.1", 36001, false, "unknown_endpoint");
  add(expected, "udpClose", "udp-1", "", 0, true, "");
  add(expected, "udpClose", "udp-1", "", 0, false, "unknown_endpoint");
  CHECK(dbl.expect_calls(expected).empty());
  if (!dbl.expect_calls(expected).empty()) {
    std::fprintf(stderr, "net calls: %s\n", dbl.expect_calls(expected).c_str());
  }
  auto tampered = expected;
  tampered[0].index = 35100;
  CHECK(!dbl.expect_calls(tampered).empty());

  // V11 C1/H7 regressions: default deny parity and cap/cleanup parity.
  NetCore deny_core;
  NetDouble deny_dbl;
  std::string denied_id;
  const Result deny_live = call_net_tcp_listen(deny_core, 37800, &denied_id);
  const Result deny_double = call_net_tcp_listen(deny_dbl, 37800, &denied_id);
  CHECK(describe(deny_live) == "error:permission_denied");
  CHECK(describe(deny_double) == "error:permission_denied");
  CHECK(deny_live.code == deny_double.code);

  NetCore cap_core(true);
  NetDouble cap_dbl;
  cap_dbl.set_permission(true);
  const Observation cap_live = cap_scenario(cap_core);
  const Observation cap_double = cap_scenario(cap_dbl);
  CHECK(cap_live == cap_double);
  if (!(cap_live == cap_double)) {
    for (size_t i = 0; i < cap_live.outcomes.size() && i < cap_double.outcomes.size(); ++i) {
      if (cap_live.outcomes[i] != cap_double.outcomes[i]) {
        std::fprintf(stderr, "cap observation %zu: live=%s double=%s\n", i, cap_live.outcomes[i].c_str(),
                     cap_double.outcomes[i].c_str());
        break;
      }
    }
  }

  if (g_failures) {
    std::fprintf(stderr, "gtts_unsafe_net_contract_tests: %d failure(s)\n", g_failures);
    return 1;
  }
  std::printf("gtts_unsafe_net_contract_tests: PASS (live vs double, %zu calls)\n", dbl.calls().size());
  return 0;
}
