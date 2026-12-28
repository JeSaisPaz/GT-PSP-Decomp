// The PC Options natives (mod/pc_natives.hpp) in gt_native, for a game whose script engine runs
// native, recompiled (--recomp-list) or both.
#pragma once

#include "gt_game_image.h"
#include "mod/pc_natives.hpp"
#include "recomp_bridge.hpp"

#include <functional>

namespace gt::native {

// Adds the natives when the game creates MSystemPatch. `host` must outlive the run; `recomp` is null
// without --recomp-list. Without this call the game gets no natives. While `clear_air` says so, the
// course's fog starts farther out.
void install_pc_natives(pc::Host &host, RecompBridge *recomp, std::function<float()> fog_scale);

// The game's side of the hooks: a --code image calls these through GtGameHost, a linked game through its own
// --wrap. They do nothing before install_pc_natives.
GT_GUEST_ABI void pc_native_call(std::uint32_t which, std::uint32_t out, std::uint32_t argc, std::uint32_t argv);
GT_GUEST_ABI void pc_module_created(std::uint32_t module);
GT_GUEST_ABI float pc_fog_scale();
GT_GUEST_ABI void pc_race_pad(std::uint32_t state);
GT_GUEST_ABI void pc_menu_input(std::uint32_t device);
GT_GUEST_ABI void script_fault(const char *source, std::uint32_t line, const char *words, const char *name);
GT_GUEST_ABI void script_number(char *text, std::uint32_t size, double value, std::uint32_t single);
GT_GUEST_ABI std::uint32_t script_memory();
GT_GUEST_ABI std::uint32_t volume_file(const char *name, std::uint32_t *file);
GT_GUEST_ABI void menu_key(void *widget, std::uint32_t context, std::uint32_t event);
GT_GUEST_ABI std::uint32_t race_hook(std::uint32_t point, std::uint32_t a, std::uint32_t b, std::uint32_t c); // race_hooks.h
GT_GUEST_ABI std::uint32_t garage_call(std::uint32_t op, const void *collection, const void *in, std::uint32_t in_size,
                                       const void *vacant, void *out);
// With --code the natives the game calls are the image's (GtGameImage::pc_natives).
void use_image_natives(void (*const *fns)(std::uint32_t, std::uint32_t, std::uint32_t));

} // namespace gt::native
