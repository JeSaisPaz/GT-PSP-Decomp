// The game's memory, which is the process's own, and its functions, for the race's part of the mod library.
#pragma once

#include "native/gt_guest_abi.h"
#include "native/gt_guest_abi.h"
#include "native/gt_native_fn.h"

#include <cstdint>

namespace gt::mod::race {

template <class T>
T& at(std::uint32_t address) {
  return *reinterpret_cast<T*>(static_cast<std::uintptr_t>(address));
}

// The game's code has its own calling convention on Windows (gt_guest_abi.h).
template <class F>
struct GameFunction;
template <class R, class... A>
struct GameFunction<R(A...)> {
  using Pointer = R(GT_GUEST_ABI*)(A...);
};
template <class F>
typename GameFunction<F>::Pointer game_function(std::uint32_t va) {
  return reinterpret_cast<typename GameFunction<F>::Pointer>(const_cast<void*>(gt_native_fn_for_guest(0x08804000u + va)));
}

}  // namespace gt::mod::race
