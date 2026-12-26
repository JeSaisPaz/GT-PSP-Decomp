#include "mod/events.hpp"

#include <utility>

namespace gt::mod {

bool parse_core_event(std::string_view name, gtts::EventKind* out) {
  return gtts::parse_event_name(name, out);
}

const char* core_event_name(gtts::EventKind kind) {
  return gtts::event_name(kind);
}

gtts::EventPayload to_event_payload(const CoreEvent& event) {
  gtts::EventPayload payload;
  payload.kind = event.kind;
  payload.frame = event.frame;
  payload.menu_id = event.menu_id;
  payload.course_id = event.course_id;
  return payload;
}

void EventSites::emit(CoreEvent event) {
  fired_.push_back(event);
  if (sink_) sink_(fired_.back());
}

void EventSites::fire_game_start() {
  CoreEvent event;
  event.kind = gtts::EventKind::GameStart;
  emit(std::move(event));
}

void EventSites::fire_menu_open(std::string_view menu_id) {
  CoreEvent event;
  event.kind = gtts::EventKind::MenuOpen;
  event.menu_id = std::string(menu_id);
  emit(std::move(event));
}

void EventSites::fire_race_start(std::string_view course_id) {
  CoreEvent event;
  event.kind = gtts::EventKind::RaceStart;
  event.course_id = std::string(course_id);
  emit(std::move(event));
}

void EventSites::fire_race_end(std::string_view course_id) {
  CoreEvent event;
  event.kind = gtts::EventKind::RaceEnd;
  event.course_id = std::string(course_id);
  emit(std::move(event));
}

void EventSites::fire_frame(int frame) {
  CoreEvent event;
  event.kind = gtts::EventKind::Frame;
  event.frame = frame;
  emit(std::move(event));
}

}  // namespace gt::mod
