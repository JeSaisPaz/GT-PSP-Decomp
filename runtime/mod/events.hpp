// B5: core event sites and payload helpers for the hook loader.
#pragma once

#include <cstdint>
#include <functional>
#include <string>
#include <string_view>
#include <vector>

#include "mod/api/gtts.hpp"

namespace gt::mod {

struct CoreEvent {
  gtts::EventKind kind = gtts::EventKind::GameStart;
  int frame = 0;
  std::string menu_id;
  std::string course_id;
};

bool parse_core_event(std::string_view name, gtts::EventKind* out);
const char* core_event_name(gtts::EventKind kind);
gtts::EventPayload to_event_payload(const CoreEvent& event);

// Deterministic event sites wired to game/app hooks in the runtime. A sink is
// invoked synchronously at the frame boundary; sites never throw.
class EventSites {
 public:
  using Sink = std::function<void(const CoreEvent&)>;

  void set_sink(Sink sink) { sink_ = std::move(sink); }
  void clear_sink() { sink_ = Sink{}; }

  void fire_game_start();
  void fire_menu_open(std::string_view menu_id);
  void fire_race_start(std::string_view course_id);
  void fire_race_end(std::string_view course_id);
  void fire_frame(int frame);

  const std::vector<CoreEvent>& fired() const { return fired_; }
  void clear_fired() { fired_.clear(); }

 private:
  void emit(CoreEvent event);
  Sink sink_;
  std::vector<CoreEvent> fired_;
};

}  // namespace gt::mod
