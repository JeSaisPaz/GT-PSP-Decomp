// gtts:physics, gtts:camera and gtts:scene in the recompiled build, a tool for tests: a race asks its mods only in the
// game's own code (runtime/native/race_hooks.c). In place of host_physics, host_camera, host_scene and host_drive.
#include "mod/api/gtts_host.hpp"
#include "mod/api/race_track.hpp"

namespace gt::mod {
namespace {

Value missing(HostContext&, std::span<const Value>) {
  return failure("unavailable", "not in the recompiled game, a tool for tests");
}
Value no(HostContext&, std::span<const Value>) { return false; }

}  // namespace

void register_physics_host() {
  for (const char* name : {"physics.check", "physics.set", "physics.reset", "physics.push", "physics.place", "physics.telemetry", "physics.setup", "physics.tyres", "physics.wheels", "physics.forces"})
    host_register(name, &missing);
  host_register("physics.changed", &no);
  host_register("physics.driving", &no);
}

void register_camera_host() {
  for (const char* name : {"camera.view", "camera.shot", "camera.reset"}) host_register(name, &missing);
}

void register_scene_host() {
  for (const char* name : {"scene.set", "scene.reset"}) host_register(name, &missing);
}

void register_drive_host() {}

bool race::name_course(std::uint32_t, const std::string&) { return false; }

}  // namespace gt::mod
