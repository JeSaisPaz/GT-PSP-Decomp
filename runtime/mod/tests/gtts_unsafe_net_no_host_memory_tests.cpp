// gtts_unsafe_net_no_host_memory: proves unsafe net public values never carry
// host pointers/addresses and the module has no host-memory access surface.
#include <cstdio>
#include <fstream>
#include <sstream>
#include <string>

#include "mod/api/gtts_unsafe_net.hpp"

using namespace gtts;

static int g_failures = 0;

#define CHECK(cond)                                                          \
  do {                                                                       \
    if (!(cond)) {                                                           \
      std::fprintf(stderr, "FAIL %s:%d: %s\n", __FILE__, __LINE__, #cond);  \
      ++g_failures;                                                          \
    }                                                                        \
  } while (0)

static std::string read_file(const std::string& path) {
  std::ifstream in(path);
  std::stringstream buffer;
  buffer << in.rdbuf();
  return buffer.str();
}

int main() {
  const std::string root = GT_REPO_ROOT;
  const std::string decl = read_file(root + "/api/gtts.d.ts");
  const size_t start = decl.find("declare module \"gtts:unsafe/net\"");
  CHECK(start != std::string::npos);
  const size_t next = decl.find("declare module \"", start + 10);
  const std::string block = decl.substr(start, next == std::string::npos ? std::string::npos : next - start);
  {
    std::istringstream lines(block);
    std::string line;
    while (std::getline(lines, line)) {
      if (line.find("export ") == std::string::npos && line.find("readonly ") == std::string::npos) continue;
      for (const char* token : {"GuestPtr", "HObject", "AdhocGame", "uintptr", "pointer", "void*", "readMem", "writeMem", "hostAddress"}) {
        CHECK(line.find(token) == std::string::npos);
      }
    }
  }
  // UdpPacket only exposes plain text host plus int port.
  CHECK(block.find("readonly host: string;") != std::string::npos);
  CHECK(block.find("readonly port: int;") != std::string::npos);
  CHECK(block.find("readonly data: string;") != std::string::npos);

  // Runtime values contain no host addresses.
  std::string memory(64, 'x');
  const unsigned long long addr = static_cast<unsigned long long>(reinterpret_cast<uintptr_t>(memory.data()));
  char addr_hex[32];
  std::snprintf(addr_hex, sizeof(addr_hex), "%llx", addr);
  char addr_dec[32];
  std::snprintf(addr_dec, sizeof(addr_dec), "%llu", addr);

  NetCore net(true);
  std::string listener, client, server, sock_a, sock_b;
  CHECK(call_net_tcp_listen(net, 37000, &listener).ok);
  CHECK(call_net_tcp_connect(net, "127.0.0.1", 37000, 1000, &client).ok);
  CHECK(call_net_tcp_accept(net, listener, 1000, &server).ok);
  CHECK(call_net_tcp_send(net, client, "plain text").ok);
  std::string received;
  CHECK(call_net_tcp_receive(net, server, 64, 1000, &received).ok);
  CHECK(call_net_udp_bind(net, 37001, &sock_a).ok);
  CHECK(call_net_udp_bind(net, 37002, &sock_b).ok);
  CHECK(call_net_udp_send(net, sock_a, "127.0.0.1", 37002, "datagram").ok);
  UdpPacket packet;
  CHECK(call_net_udp_receive(net, sock_b, 1000, &packet).ok);

  std::string values[] = {listener, client, server, sock_a, sock_b, received, packet.data, packet.host,
                          std::to_string(packet.port)};
  for (const auto& value : values) {
    CHECK(value.find(addr_hex) == std::string::npos);
    CHECK(value.find(addr_dec) == std::string::npos);
    CHECK(value.find("0x") == std::string::npos);
  }
  CHECK(packet.host == "127.0.0.1");

  if (g_failures) {
    std::fprintf(stderr, "gtts_unsafe_net_no_host_memory_tests: %d failure(s)\n", g_failures);
    return 1;
  }
  std::printf("gtts_unsafe_net_no_host_memory_tests: PASS\n");
  return 0;
}
