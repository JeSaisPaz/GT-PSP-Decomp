// Real-route Adhoc VM trace capture hook for gt_headless / gt_play.
//
// Recomp9's runtime/app parses --adhoc-trace-json and calls these functions at
// startup, once per vblank, and on shutdown.  The implementation (route_trace.cpp)
// records Adhoc module loads, frame metadata and per-opcode execution events in
// gtts-route-trace-v1 JSON so tools/gtts/diff can compute real-route bytecode
// coverage and diff engines.  It only observes the recompiled VM today; gtts and
// readable runtime dispatch is a separate G3 backend boundary.
#ifndef GT_ADHOC_ROUTE_TRACE_HPP
#define GT_ADHOC_ROUTE_TRACE_HPP

#include <cstddef>
#include <cstdint>

namespace psprecomp {
class Runtime;
class AllegrexContext;
}

namespace gt::adhoc {

// Called once after runtime/HLE/VFS init, before the game entry runs.
// vm_name is "recompiled", "gtts" or "readable".  Returns 0 on success, negative
// with a diagnostic when the trace cannot be opened/initialized.
int gt_adhoc_route_configure(psprecomp::Runtime& rt, psprecomp::AllegrexContext& ctx,
                             const char* vm_name, const char* trace_json_path);

// Called once per guest vblank from the presentation hook (optional metadata).
void gt_adhoc_route_frame(psprecomp::Runtime& rt, psprecomp::AllegrexContext& ctx,
                          std::uint32_t frame_index);

// Observer API for the gtts/readable runtime-dispatch backends (the recompiled
// route records itself through the raw handler hook).  IDs returned are the
// frame/module ids used in gtts-route-trace-v1; UINT32_MAX means rejected.
// A module is registered once when loaded; frames are registered with their
// structural parent/slot/op metadata (matching coverage.mjs frame keys); each
// executed instruction calls vm_opcode with a caller-stable thread id.
std::uint32_t gt_adhoc_route_vm_module(const char* kind, const char* path,
                                       const char* hash_hex,
                                       const unsigned char* bytes,
                                       std::size_t bytes_len);
std::uint32_t gt_adhoc_route_vm_frame(std::uint32_t module_id,
                                      std::int32_t parent_frame_id,
                                      std::uint32_t slot, std::uint32_t op,
                                      std::uint32_t nins, std::uint32_t line,
                                      const char* source, const char* name);
void gt_adhoc_route_vm_opcode(std::uint32_t thread_id, std::uint32_t frame_id,
                              std::uint32_t pc, std::uint32_t op);

// Convenience for the runtime dispatch which already parsed the real guest
// HCode/HInst tree: walk root_code's guest HCode tree (including nested child
// frames for FUNCTION_DEFINE/METHOD_DEFINE/FUNCTION_CONST/METHOD_CONST),
// register the module and every frame, return the module id and set
// out_root_frame_id.  Look up the route frame id for an active guest HInst via
// gt_adhoc_route_guest_frame_for_hinst; emit execution with
// gt_adhoc_route_guest_opcode(thread_id, hinst, pc, op).
std::uint32_t gt_adhoc_route_guest_module(psprecomp::Runtime& rt,
                                          std::uint32_t root_code,
                                          const char* kind, const char* path,
                                          const char* hash_hex,
                                          const unsigned char* bytes,
                                          std::size_t bytes_len,
                                          std::uint32_t* out_root_frame_id);
std::uint32_t gt_adhoc_route_guest_frame_for_hinst(std::uint32_t hinst);
void gt_adhoc_route_guest_opcode(std::uint32_t thread_id, std::uint32_t hinst,
                                 std::uint32_t pc, std::uint32_t op);

// Finalizes and closes the trace JSON.  Idempotent; also called on exceptions.
void gt_adhoc_route_finish(psprecomp::Runtime& rt, psprecomp::AllegrexContext& ctx,
                           std::uint32_t frame_index);

}  // namespace gt::adhoc

#endif
