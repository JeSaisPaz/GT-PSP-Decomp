// The benchmark's door (runtime/mod/parts/benchmark): [what, ...] goes to the program, which sets g_bench when it
// has a window to run it in (runtime/native/bench.cpp).
#include "mod/api/host_bench.hpp"

namespace gt::mod {

std::function<Value(std::span<const Value>)> g_bench;

void register_bench_host() {
  host_register("bench", [](HostContext&, std::span<const Value> args) -> Value {
    return g_bench ? g_bench(args) : Value();
  });
}

}  // namespace gt::mod
