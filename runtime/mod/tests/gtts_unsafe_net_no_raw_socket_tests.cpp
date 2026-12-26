// gtts_unsafe_net_no_raw_socket: proves the unsafe net module exposes no raw
// sockets, packet capture, privileged ports or OS socket/config knobs.
#include <cstdio>
#include <fstream>
#include <sstream>
#include <string>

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
  const std::string sources = read_file(root + "/runtime/mod/api/gtts_unsafe_net.hpp") +
                              read_file(root + "/runtime/mod/api/gtts_unsafe_net.cpp") +
                              read_file(root + "/runtime/mod/api/gtts_unsafe_net_double.cpp");
  CHECK(!sources.empty());
  const char* forbidden_source[] = {
      "SOCK_RAW", "AF_PACKET", "PF_PACKET", "sys/socket.h", "netinet/", "arpa/inet.h",
      "inet_pton", "inet_addr", "htons(", "getaddrinfo", "pcap", "ptrace",
      "reinterpret_cast", "uintptr_t", "/proc/self/mem", "mmap(",
  };
  for (const char* token : forbidden_source) {
    if (sources.find(token) != std::string::npos) {
      std::fprintf(stderr, "forbidden token in net sources: %s\n", token);
    }
    CHECK(sources.find(token) == std::string::npos);
  }
  // Even OS socket syscalls are absent from the loopback core/double.
  CHECK(sources.find("::socket(") == std::string::npos);
  CHECK(sources.find("::connect(") == std::string::npos);
  CHECK(sources.find("::bind(") == std::string::npos);

  const std::string decl = read_file(root + "/api/gtts.d.ts");
  const size_t start = decl.find("declare module \"gtts:unsafe/net\"");
  CHECK(start != std::string::npos);
  const size_t next = decl.find("declare module \"", start + 10);
  const std::string block = decl.substr(start, next == std::string::npos ? std::string::npos : next - start);
  CHECK(!block.empty());
  for (const char* forbidden_api : {"rawSocket", "raw_socket", "sniff", "capture", "packetFilter", "bindRaw"}) {
    CHECK(block.find(forbidden_api) == std::string::npos);
  }
  const char* expected_api[] = {
      "tcpConnect", "tcpSend", "tcpReceive", "tcpClose", "tcpListen",
      "tcpAccept", "tcpCloseListener", "udpBind", "udpSend", "udpReceive", "udpClose",
  };
  for (const char* fn : expected_api) CHECK(block.find(std::string("export function ") + fn + "(") != std::string::npos);

  const std::string registry = read_file(root + "/api/gtts-registry.json");
  const size_t rstart = registry.find("\"id\": \"gtts:unsafe/net\"");
  CHECK(rstart != std::string::npos);
  const size_t rnext = registry.find("\"id\": \"gtts:", rstart + 10);
  const std::string reg_block = registry.substr(rstart, rnext == std::string::npos ? std::string::npos : rnext - rstart);
  CHECK(reg_block.find("\"unsafe\": true") != std::string::npos);
  CHECK(reg_block.find("\"permissions\": [\n        \"net\"") != std::string::npos ||
        reg_block.find("\"net\"") != std::string::npos);
  for (const char* fn : expected_api) CHECK(reg_block.find(std::string("gtts_unsafe_net_") + fn) != std::string::npos);

  if (g_failures) {
    std::fprintf(stderr, "gtts_unsafe_net_no_raw_socket_tests: %d failure(s)\n", g_failures);
    return 1;
  }
  std::printf("gtts_unsafe_net_no_raw_socket_tests: PASS\n");
  return 0;
}
