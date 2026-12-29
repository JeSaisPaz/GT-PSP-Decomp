// What stands behind the pages of mods (gtts:ui): the model of a page, the texts of a mod, writing in a field and the
// container of the page's pictures.
#include "mod/mod_texts.hpp"
#include "mod/page_files.hpp"
#include "mod/page_model.hpp"
#include "mod/text_entry.hpp"

#include <algorithm>
#include <cstdio>
#include <filesystem>
#include <fstream>
#include <limits>

using namespace gt::mod;

namespace {

int failures = 0;

void check(bool ok, const char* what) {
  if (ok) return;
  ++failures;
  std::fprintf(stderr, "FAIL %s\n", what);
}

const Value kFunction = GameObject{4};
using Map = Value::Map;
using List = Value::List;

Value page(List items, Map more = {}) {
  Map out{{"title", "A page"}, {"items", std::move(items)}};
  for (auto& field : more) out.push_back(std::move(field));
  return out;
}
Value button(const char* id) { return Map{{"kind", "button"}, {"id", id}, {"text", id}, {"onPress", kFunction}}; }
Value slider(float min, float max, float step, float value) {
  return Map{{"kind", "slider"}, {"id", "s"}, {"min", min}, {"max", max}, {"step", step}, {"value", value}, {"onChange", kFunction}};
}

PageModel model() {
  return PageModel([](int mod, std::string_view picture) { return mod == 0 && picture == "logo"; });
}

std::string refused(const Value& what) {
  PageModel m = model();
  std::string id;
  const auto error = m.open(0, what, id);
  if (error && !m.empty()) return "open all the same";
  return error ? error->code + ": " + error->message : "";
}

void refusals() {
  check(refused(page({})).empty(), "a page may be empty");
  check(refused(5).starts_with("invalid_page"), "a number is no page");
  check(refused(Map{{"title", "x"}}) == "invalid_page: page: items is missing", "a page needs items");
  check(refused(page({Map{{"kind", "door"}}})).find("item \"item1\": kind") != std::string::npos, "an unknown kind is named with its item");
  check(refused(page({button("a"), button("a")})) == "invalid_page: two items have the id a", "ids are unique");
  check(refused(page({Map{{"kind", "button"}}})) == "invalid_page: item \"item1\": onPress must be a function", "a button needs its function");
  check(refused(page({Map{{"kind", "picture"}, {"picture", "none"}}})).starts_with("unknown_picture"), "a picture must be the mod's");
  check(refused(page({Map{{"kind", "picture"}, {"picture", "logo"}}})).empty(), "the mod's own picture");
  check(refused(page({}, {{"background", "logo"}})).empty() && refused(page({}, {{"background", "sea"}})).starts_with("unknown_picture"), "backgrounds");
  check(refused(page({}, {{"columns", 4}})).find("columns") != std::string::npos, "at most 3 columns");
  check(refused(page({}, {{"focus", "a"}})).find("focus") != std::string::npos, "the focus must be an item");
  check(refused(page({Map{{"kind", "label"}, {"text", std::string(1001, 'x')}}})).find("longer than 1000") != std::string::npos, "a label's length");
  check(refused(page(List(301, Map{{"kind", "gap"}}))).find("at most 300") != std::string::npos, "at most 300 items");
  // A slider that would divide by nothing or never end.
  for (const Value& bad : {slider(0, 0, 1, 0), slider(0, 10, 0, 0), slider(0, 10, -1, 0), slider(0, 1, 2, 0), slider(0, 1e6f, 1, 0), slider(0, 10, 1, 11),
                           slider(std::numeric_limits<float>::quiet_NaN(), 10, 1, 1)})
    check(refused(page({bad})).starts_with("invalid_page"), "a slider that cannot be");
  check(refused(page({Map{{"kind", "choice"}, {"options", List{"a"}}, {"index", 1}, {"onChange", kFunction}}})).starts_with("invalid_page"), "an index past the options");
  check(refused(page({Map{{"kind", "table"}, {"rows", List{List{"a"}, List{}}}}})).starts_with("invalid_page"), "a row without a text");
  check(refused(page({Map{{"kind", "canvas"}, {"width", 9}, {"height", 9}, {"draw", List{Map{{"shape", "rect"}, {"x", 0}, {"y", 0}, {"width", 5}, {"height", 5}, {"colour", "red"}}}}}}))
            .find("shape 1: colour") != std::string::npos, "a colour is #rrggbb");
}

void owners() {
  PageModel m = model();
  std::string mine, theirs, closed;
  check(!m.open(0, page({button("a")}), mine) && !m.open(1, page({}), theirs), "two mods open a page each");
  check(m.top_mod() == 1, "the last one is on top");
  check(m.update(0, theirs, Map{{"title", "x"}})->code == "unknown_page" && m.close(0, theirs, closed)->code == "unknown_page", "a mod reaches its own pages only");
  check(!m.close(0, "", closed) && closed == mine && m.top_id() == theirs, "without an id the mod's last page goes, also from below");
  for (int i = 0; i < PageLimits::kPages; ++i) check(!m.open(0, page({}), mine), "eight pages");
  check(m.open(0, page({}), mine)->code == "too_many_pages", "and no more");
  m.close_mod(0);
  check(m.top_id() == theirs, "a mod's pages go with it");
}

void changes() {
  PageModel m = model();
  std::string id;
  List items;
  for (int i = 0; i < 30; ++i) items.push_back(button(("b" + std::to_string(i)).c_str()));
  check(!m.open(0, page(items), id), "thirty buttons");
  m.view();
  for (int i = 0; i < 20; ++i) m.key("down");
  const Value before = m.view();
  check(before["lines"].list()->size() < 11, "only the lines in view");
  check(!m.update(0, id, Map{{"subtitle", "s"}, {"items", List{Map{{"id", "b20"}, {"text", "New"}}, Map{{"id", "b3"}, {"hidden", true}}}}}), "a change");
  const Value after = m.view();
  check(after["focus"] == before["focus"], "the chosen line stays");
  check(m.press(*after["focus"].integer())["id"] == Value("b20"), "and is the same item");
  check(after["subtitle"] == Value("s") && after["title"] == Value("A page"), "what is not named stays");
  // A change that is refused changes nothing.
  check(m.update(0, id, Map{{"title", "Other"}, {"items", List{Map{{"id", "b1"}, {"text", 5}}}}}).has_value() && m.view()["title"] == Value("A page"), "all or nothing");
  check(m.update(0, id, Map{{"items", List{Map{{"id", "b1"}, {"kind", "gap"}}}}}).has_value(), "a kind stays");
  check(m.update(0, id, Map{{"items", List{Map{{"id", "new"}}}}}).has_value() && !m.update(0, id, Map{{"items", List{button("new")}}}), "a new item needs all of it");
  // The chosen line is disabled: another one is chosen.
  m.update(0, id, Map{{"items", List{Map{{"id", "b20"}, {"disabled", true}}}}});
  check(m.press(*m.view()["focus"].integer())["id"] != Value("b20"), "a disabled line is not chosen");
}

void keys() {
  PageModel m = model();
  std::string id;
  List rows;
  for (int i = 0; i < 200; ++i) rows.push_back(List{std::to_string(i + 1), "x"});
  m.open(0, page({button("top"), Map{{"kind", "table"}, {"id", "t"}, {"rows", rows}, {"onPress", kFunction}}, button("end")}), id);
  m.view();
  check(m.key("up") && m.view()["focus"] == Value(-1), "above the first line is the way back");
  check(!m.key("up") && m.key("down") && m.press(*m.view()["focus"].integer())["id"] == Value("top"), "and down again");
  int steps = 0;
  while (m.key("down")) ++steps;
  check(steps == 201 && m.press(*m.view()["focus"].integer())["id"] == Value("end"), "every row is reached, then the end");
  while (m.key("pageup")) ++steps;
  check(steps < 240 && m.press(*m.view()["focus"].integer())["id"] == Value("top"), "whole pages at a time, and not to the way back");

  m.open(0, page({button("a"), button("b"), button("c"), button("d")}, {{"columns", 3}}), id);
  m.view();
  m.key("right");
  check(m.press(*m.view()["focus"].integer())["id"] == Value("b"), "to the right");
  m.key("down");
  check(m.press(*m.view()["focus"].integer())["id"] == Value("d"), "down to the closest");
  check(!m.key("right"), "nothing there");

  // A text longer than the page, with nothing to choose, is still read to its end.
  m.open(0, page({Map{{"kind", "label"}, {"text", std::string(500, '\n')}}}), id);
  m.view();
  check(m.key("down") && *m.view()["barTop"].number() > 0, "a page of text scrolls");
}

void values() {
  PageModel m = model();
  std::string id;
  m.open(0, page({slider(0.5f, 5, 0.1f, 1.5f), Map{{"kind", "toggle"}, {"id", "on"}, {"on", false}, {"onChange", kFunction}},
                  Map{{"kind", "choice"}, {"id", "c"}, {"options", List{"a", "b"}}, {"index", 0}, {"onChange", kFunction}}}), id);
  const Value shown = m.view();
  const auto line = [&](int i) { return *(*shown["lines"].list())[static_cast<std::size_t>(i)]["line"].integer(); };
  check(m.slider_text(line(0), 10) == "1.5" && m.slider_text(line(0), 45) == "5.0", "as many digits as the step has");
  check(m.set(line(0), 10).nil(), "the same value tells nothing");
  check(std::abs(*m.set(line(0), 20)["payload"]["value"].number() - 2.5f) < 1e-4f, "another one does");
  check(m.set(line(0), 46).nil() && m.set(line(2), 2).nil() && m.set(line(2), -1).nil(), "no value past the end");
  check(m.press(line(1))["payload"]["on"] == Value(true) && m.press(line(1))["payload"]["on"] == Value(false), "a toggle");
  check(m.set(line(2), 1)["payload"] == Value(Map{{"id", "c"}, {"index", 1}}), "a choice");
  check(m.press(99 * 4096).nil() && m.press(-1).nil() && m.set(-1, 0).nil(), "a line that is not there");
}

Value at(const char* id, int x, int y, int w, int h) {
  return Map{{"id", id}, {"label", id}, {"x", x}, {"y", y}, {"width", w}, {"height", h}};
}
// A world map as a career mod lays it out: thirteen places over the whole screen.
List world() {
  return {at("japan", 405, 69, 50, 65),     at("europe", 229, 51, 48, 64),  at("america", 75, 55, 67, 73),
          at("beginner", 0, 124, 69, 71),   at("amateur", 59, 141, 71, 72), at("pro", 178, 130, 67, 78),
          at("extreme", 254, 145, 67, 60),  at("endurance", 322, 134, 69, 64), at("rally", 124, 123, 67, 60),
          at("special", 153, 54, 64, 73),   at("onemake", 312, 72, 64, 43), at("beyond", 3, 79, 68, 46),
          at("bounty", 397, 150, 72, 54)};
}
Value map_item(List places, Map more = {}) {
  Map out{{"kind", "map"}, {"id", "world"}, {"picture", "logo"}, {"places", std::move(places)}, {"onPress", kFunction}};
  for (auto& field : more) out.push_back(std::move(field));
  return out;
}

void maps() {
  check(refused(page({map_item(world())})).empty(), "a map of thirteen places");
  check(refused(page({map_item({})})).find("1 to 32 places") != std::string::npos, "a map needs a place");
  check(refused(page({map_item(List(33, at("a", 0, 0, 1, 1)))})).find("1 to 32 places") != std::string::npos, "at most 32");
  check(refused(page({map_item({at("a", 0, 0, 9, 9), at("a", 9, 9, 9, 9)})})).find("used twice") != std::string::npos, "place ids are unique");
  check(refused(page({map_item({at("a", 470, 0, 11, 9)})})).find("on the screen") != std::string::npos, "not past the right edge");
  check(refused(page({map_item({at("a", 0, 270, 9, 3)})})).find("on the screen") != std::string::npos, "nor past the bottom");
  check(refused(page({map_item({at("a", -1, 0, 9, 9)})})).starts_with("invalid_page"), "nor left of it");
  check(refused(page({map_item({Map{{"id", "a"}}})})).find("x is missing") != std::string::npos, "a place needs its rectangle");
  check(refused(page({map_item({Map{{"id", "a"}, {"x", 0}, {"y", 0}, {"width", 9}, {"height", 9}, {"picture", "none"}}})})).starts_with("unknown_picture"),
        "a place's picture must be the mod's");
  check(refused(page({map_item(world(), {{"chosen", "mars"}})})).find("chosen") != std::string::npos, "the chosen place must be one of them");
  check(refused(page({map_item(world()), button("b")})) == "invalid_page: page: a map or a card row must be the only item", "a map is alone on its page");

  PageModel m = model();
  std::string id;
  check(!m.open(0, page({map_item(world(), {{"chosen", "japan"}})}), id), "opens");
  Value shown = m.view();
  check(shown["map"] == Value("logo") && shown["lines"].list()->size() == 13 && shown["barPart"].nil(), "the map and all its places, no scroll bar");
  const auto chosen = [&] { return m.press(*m.view()["focus"].integer())["payload"]["place"]; };
  check(chosen() == Value("japan"), "starts on the chosen place");
  const Value first = (*shown["lines"].list())[0];
  check(first["x"] == Value(405.0f) && first["y"] == Value(69.0f) && first["kind"] == Value("place"), "places are told where they are on the screen");

  const std::pair<const char*, const char*> ways[] = {{"left", "onemake"}, {"left", "europe"},  {"left", "special"}, {"left", "america"},
                                                      {"left", "beyond"},  {"down", "beginner"}, {"right", "amateur"}, {"right", "rally"},
                                                      {"right", "pro"},    {"right", "extreme"}, {"right", "endurance"}, {"right", "bounty"}};
  for (const auto& [way, place] : ways) check(m.key(way) && chosen() == Value(place), place);
  check(!m.key("right") && !m.key("down") && !m.key("pagedown"), "nothing further that way");
  check(m.key("up") && chosen() == Value("japan"), "up to japan");
  check(m.key("up") && m.view()["focus"] == Value(-1), "above the topmost is the way back");
  check(m.key("down") && chosen() == Value("japan"), "and down returns to the last place");

  // The mouse stands on a place, then the mod moves the choice and changes the picture.
  m.focus(1);
  check(chosen() == Value("europe"), "the mouse chooses");
  check(!m.update(0, id, Map{{"items", List{Map{{"id", "world"}, {"chosen", "rally"}}}}}), "a change of the chosen place");
  check(chosen() == Value("rally"), "moves the choice");
  check(!m.update(0, id, Map{{"items", List{Map{{"id", "world"}, {"disabled", true}}}}}) && m.view()["focus"] == Value(-1), "a disabled map offers only the way back");
}

// A map without its bars that draws texts and pictures, such as the notebook of a career.
void free_pages() {
  const auto words = [](const char* text, Map more = {}) {
    Map out{{"shape", "text"}, {"x", 40.0f}, {"y", 50.0f}, {"text", text}};
    for (auto& field : more) out.push_back(std::move(field));
    return Value(std::move(out));
  };
  const auto place = [&](const char* id, int y, List draw) { return Value(Map{{"id", id}, {"x", 400}, {"y", y}, {"width", 40}, {"height", 40}, {"draw", std::move(draw)}}); };
  const auto lines_of = [](const Value& view, const char* kind) {
    std::vector<Value> out;
    for (const Value& line : *view["lines"].list())
      if (line["kind"] == Value(kind)) out.push_back(line);
    return out;
  };
  const List places{place("keys", 100, {words("Prize Cars")}), place("pen", 200, {})};
  check(refused(page({map_item(places, {{"draw", List(65, words("x"))}})})).find("at most 64 shapes") != std::string::npos, "at most 64 shapes on a map");
  check(refused(page({map_item({place("a", 0, List(17, words("x")))})})).find("place 1: draw must be a list of at most 16") != std::string::npos, "and 16 of a place");
  check(refused(page({map_item(places, {{"draw", List{Map{{"shape", "picture"}, {"x", 0}, {"y", 0}, {"width", 9}, {"height", 9}, {"picture", "none"}}}}})})).starts_with("unknown_picture"), "of its pictures");
  check(refused(page({map_item(places, {{"draw", List{words("x", {{"width", 0}})}}})})).find("width must be from 1 to 480") != std::string::npos, "a text has some room");
  check(refused(page({map_item(places, {{"onChoose", 5}})})).find("onChoose must be a function") != std::string::npos, "onChoose is a function");

  PageModel m = model();
  std::string id;
  check(!m.open(0, page({map_item(places, {{"frame", false}, {"onChoose", kFunction}, {"draw", List{words("Total Prize Money", {{"width", 40}}), words("Day")}}})}), id), "a page of the mod's own");
  Value shown = m.view();
  check(shown["bare"] == Value(true), "it has no bars");
  const auto sheet = lines_of(shown, "sheet"), cover = lines_of(shown, "cover");
  check(sheet.size() == 1 && sheet[0]["x"] == Value(0.0f) && sheet[0]["w"] == Value(480.0f) && sheet[0]["draw"].list()->size() == 2, "its drawing covers the screen");
  check(*(*sheet[0]["draw"].list())[0]["narrow"].number() < 0.5f && *(*sheet[0]["draw"].list())[1]["narrow"].number() == 1.0f, "a text is narrowed to its room only when it must be");
  check(cover.size() == 1 && *(*cover[0]["draw"].list())[0]["text"].text() == "Prize Cars", "what belongs to the chosen place is drawn from the start");
  check(m.chosen().nil(), "the place it opens on is not told");
  check(!m.key("up") && m.key("down") && !m.key("down"), "up from the first place stays there, as there is no way back to choose");
  check(m.chosen()["payload"]["place"] == Value("pen") && m.chosen().nil(), "another place is told once");
  check(lines_of(m.view(), "cover").empty(), "a place that draws nothing covers nothing");
  check(!m.update(0, id, Map{{"items", List{Map{{"id", "world"}, {"chosen", "keys"}}}}}) && m.chosen().nil() && lines_of(m.view(), "cover").size() == 1, "nor is what the mod chose itself");
  check(!m.open(0, page({map_item(places)}), id) && m.view()["bare"] == Value(false) && lines_of(m.view(), "sheet").empty(), "a map as before");
  check(m.key("down") && m.chosen().nil(), "which nobody listens to");
}

// The car that turns on a page: where the camera must look for the box it is to stand in.
void cars_of_pages() {
  const auto car = [](Map fields) { return Map{{"car", std::move(fields)}}; };
  const auto camera = [](const Value& view, std::size_t i) { return *(*view["stage"]["camera"].list())[i].text(); };
  check(refused(page({}, car({{"carId", "s2000_99"}}))).empty(), "a car on a page");
  check(refused(page({}, car({{"colour", 1}}))) == "invalid_page: page: car: carId is missing", "a car needs its name");
  check(refused(page({}, car({{"carId", "s2000_99"}, {"colour", -1}}))).starts_with("invalid_page"), "no colour below 0");
  check(refused(page({}, car({{"carId", "s2000_99"}, {"x", 0}}))).find("y is missing") != std::string::npos, "a box is whole");
  const auto boxed = [&](int x, int y, int w, int h) { return refused(page({}, car({{"carId", "s2000_99"}, {"x", x}, {"y", y}, {"width", w}, {"height", h}}))); };
  check(boxed(20, 44, 216, 112).empty(), "a car in a box");
  check(boxed(300, 0, 200, 100).find("on the screen") != std::string::npos, "not past the right edge");
  check(boxed(0, 0, 100, 100).starts_with("invalid_page"), "nor too narrow to see");

  PageModel m = model();
  std::string id;
  check(!m.open(0, page({button("b")}), id) && m.view()["stage"].nil(), "a page without a car has no stage");
  check(!m.open(0, page({map_item(world())}, car({{"carId", "s2000_99"}, {"colour", 2}, {"text", "250 PS"}})), id), "a car on a map");
  Value shown = m.view();
  check(shown["stage"]["carId"] == Value("s2000_99") && shown["stage"]["colour"] == Value(2) && shown["stage"]["text"] == Value("250 PS"), "the car is told");
  check(camera(shown, 0) == "setCameraPosition -9.000 1.300 0.000" && camera(shown, 1) == "setCameraLookAt 0.000 0.400 0.000" &&
            camera(shown, 2) == "setCameraFovY 21.000", "between the bands of a map the camera is the dealership's");

  check(!m.update(0, id, car({{"x", 0}, {"y", 26}, {"width", 240}, {"height", 226}})), "half the screen");
  shown = m.view();
  // Half as large: tan(21 / 2) / 0.5 is tan(40.677 / 2). 120 dots left of the middle: the camera looks right of the car.
  check(camera(shown, 2) == "setCameraFovY 40.677" && camera(shown, 1) == "setCameraLookAt 0.000 0.400 2.958", "a smaller car, on the left");
  check(shown["stage"]["colour"] == Value(2), "what a change does not name stays");
  check(!m.update(0, id, car({{"carId", "integra_r_98"}})) && m.view()["stage"]["colour"] == Value(0), "another car comes in its first colour");
  check(!m.update(0, id, car({{"carId", ""}})) && m.view()["stage"].nil(), "an empty name takes the car away");
}

// The game's small pictures of cars, each in the colour the list says, its first where it says none.
void car_lists() {
  const auto cars = [](List list) { return Map{{"kind", "cars"}, {"id", "c"}, {"cars", std::move(list)}, {"onPress", kFunction}}; };
  check(refused(page({cars({"a_99", Map{{"carId", "a_99"}}, Map{{"carId", "a_99"}, {"colour", 3}}})})).empty(), "a car alone, or with its colour");
  check(refused(page({cars({Map{{"colour", 3}}})})).find("car 1: carId is missing") != std::string::npos, "a car needs its name");
  check(refused(page({cars({Map{{"carId", "a_99"}, {"colour", -1}}})})).find("colour") != std::string::npos, "no colour below 0");
  check(refused(page({cars({7})})).find("cars") != std::string::npos, "a number is no car");

  PageModel m = model();
  std::string id;
  check(!m.open(0, page({cars({"a_99", Map{{"carId", "a_99"}, {"colour", 3}}})}), id), "one car twice, in two colours");
  const Value view = m.view();
  const Value::List& lines = *view["lines"].list();
  check(lines[0]["carId"] == Value("a_99") && lines[0]["colour"] == Value(0) && lines[1]["colour"] == Value(3), "the colours are told");
  const Value pressed = m.press(lines[1]["line"].integer() != nullptr ? *lines[1]["line"].integer() : -1);
  check(pressed["payload"]["carId"] == Value("a_99") && pressed["payload"]["colour"] == Value(3), "a press says which colour");
}

Value card(const char* id, Map more = {}) {
  Map out{{"id", id}, {"picture", "logo"}, {"title", std::string("Cup ") + id}};
  for (auto& field : more) out.push_back(std::move(field));
  return out;
}
Value card_row(List cards, Map more = {}) {
  Map out{{"kind", "cards"}, {"id", "hall"}, {"cards", std::move(cards)}, {"onPress", kFunction}};
  for (auto& field : more) out.push_back(std::move(field));
  return out;
}

void card_rows() {
  check(refused(page({card_row({card("a")})})).empty(), "a row of one card");
  check(refused(page({card_row({})})).find("1 to 200 cards") != std::string::npos, "a row needs a card");
  check(refused(page({card_row(List(201, card("a")))})).find("1 to 200 cards") != std::string::npos, "at most 200");
  check(refused(page({card_row({card("a"), card("a")})})).find("used twice") != std::string::npos, "card ids are unique");
  check(refused(page({card_row({Map{{"id", "a"}}})})).find("picture is missing") != std::string::npos, "a card needs its picture");
  check(refused(page({card_row({card("a", {{"badge", "none"}})})})).starts_with("unknown_picture"), "a badge is a picture of the mod");
  check(refused(page({card_row({card("a")}, {{"chosen", "z"}})})).find("chosen") != std::string::npos, "the chosen card must be one of them");
  check(refused(page({card_row({card("a")}), button("b")})).find("only item") != std::string::npos, "a row is alone on its page");

  List cards;
  for (const char* id : {"a", "b", "c", "d", "e", "f", "g", "h"}) cards.push_back(card(id));
  cards[2] = card("c", {{"disabled", true}, {"help", "Locked"}, {"badge", "logo"}});
  PageModel m = model();
  std::string id;
  check(!m.open(0, page({card_row(cards, {{"chosen", "b"}})}), id), "opens");
  const auto lines = [&] { return *m.view()["lines"].list(); };
  const auto focus = [&] { return *m.view()["focus"].integer(); };
  Value shown = m.view();
  check(shown["caption"] == Value("Cup b") && shown["count"] == Value("2 / 8") && shown["before"] == Value(true) && shown["after"] == Value(true),
        "the chosen card's name and place");
  check(shown["lines"].list()->size() == 3, "only the three in view");
  const Value middle = lines()[1];
  check(middle["kind"] == Value("flyer") && middle["x"] == Value(82.0f) && middle["w"] == Value(316.0f) && middle["middle"] == Value(true) &&
            middle["line"] == Value(focus()),
        "the chosen one is in the middle and has the focus");
  check(m.press(focus())["payload"]["card"] == Value("b"), "the middle card opens");

  check(m.key("right") && m.view()["caption"] == Value("Cup c") && m.view()["help"] == Value("Locked"), "right brings the next one");
  check(m.press(focus()).nil(), "a disabled card does not open");
  check(lines()[1]["dull"] == Value(true) && lines()[1]["badge"] == Value("logo") && lines()[0]["dull"] == Value(false), "it is dimmed, with its badge");
  check(m.key("pagedown") && m.view()["count"] == Value("8 / 8") && m.view()["after"] == Value(false) && lines().size() == 2, "five on, to the last");
  check(!m.key("right"), "nothing past the last card");
  check(m.key("pageup") && m.view()["caption"] == Value("Cup c"), "and five back");

  // A card at a side comes to the middle when pressed; the mouse alone moves nothing.
  const int side = *lines()[2]["line"].integer();
  m.focus(side);
  check(m.view()["caption"] == Value("Cup c") && focus() == side, "the mouse marks a side card and the row stays");
  check(m.press(side).nil() && m.view()["caption"] == Value("Cup d"), "pressing it brings it to the middle");
  check(m.press(focus())["payload"]["card"] == Value("d"), "then it opens");

  check(m.key("up") && m.view()["focus"] == Value(-1) && !m.key("left") && m.key("down") && m.view()["caption"] == Value("Cup d"),
        "the way back, and down to the same card");
  check(!m.update(0, id, Map{{"items", List{Map{{"id", "hall"}, {"chosen", "h"}}}}}) && m.view()["caption"] == Value("Cup h"), "a change moves the row");
  check(!m.update(0, id, Map{{"items", List{Map{{"id", "hall"}, {"cards", List{card("a"), card("b")}}}}}}) && m.view()["count"] == Value("1 / 2"),
        "a shorter row starts over when its place is gone");
}

void lines_of_text() {
  check(wrapped("", 100) == std::vector<std::string>{""}, "an empty text is a line");
  check(wrapped("one two\nthree", 400) == std::vector<std::string>({"one two", "three"}), "a line break");
  const auto cut = wrapped("Donaudampfschifffahrtsgesellschaft and more", 60);
  check(cut.size() == 3 && cut[0].size() == 34, "a word is never cut");
}

void texts_of_mods() {
  namespace fs = std::filesystem;
  const fs::path root = fs::temp_directory_path() / "gt_pages_texts";
  fs::remove_all(root);
  fs::create_directories(root);
  std::ofstream(root / "en.json") << R"({"hello": "Hello {1} and {2}, {3}{x}", "only": "English"})";
  std::ofstream(root / "fr.json") << R"({"hello": "Bonjour {2} et {1}"})";
  std::ofstream(root / "es.json") << R"({"hello": 5})";
  std::ofstream(root / "de.json") << "{";
  std::ofstream(root / "xx.json") << "{}";
  std::string log;
  clear_mod_texts();
  load_mod_texts(0, root, [&](const std::string& line) { log += line + "\n"; });
  check(mod_text(0, "fr", "hello", {"A", "B"}) == "Bonjour B et A", "the player's language");
  check(mod_text(0, "fr", "only", {}) == "English" && mod_text(0, "es", "only", {}) == "English", "else English");
  check(mod_text(0, "en", "hello", {"A", "B"}) == "Hello A and B, {3}{x}", "a place without a value stays");
  check(mod_text(0, "en", "none", {}) == "none" && mod_text(1, "en", "hello", {}) == "hello", "else the key; other mods have their own");
  check(log.find("texts/es.json \"hello\" must be a text") != std::string::npos && log.find("texts/de.json is no JSON") != std::string::npos &&
            log.find("texts/xx.json is no language") != std::string::npos, "what is left out is told");
  check(language_code("GB") == "en" && language_code("FR") == "fr" && language_code("??") == "en", "the game's languages");
  fs::remove_all(root);
}

void writing() {
  using gt::pc::TextEntry;
  TextEntry entry;
  entry.type("x");
  check(entry.text().empty(), "nothing is written before it begins");
  entry.begin("Ad", 5);
  entry.type("é");
  check(entry.text() == "Adé" && !entry.refused(), "a letter with an accent");
  entry.type("中");
  check(entry.text() == "Adé" && entry.refused(), "a letter the game does not have");
  entry.type("xyz");
  check(entry.text() == "Adéxy" && entry.refused(), "no more than fit");
  entry.type("\xc3");
  for (int i = 0; i < 3; ++i) entry.erase();
  check(entry.text() == "Ad", "erasing takes whole letters");
  entry.finish(true);
  entry.type("z");
  check(entry.end() == TextEntry::End::Kept && entry.text() == "Ad", "kept");
}

void put(std::vector<std::uint8_t>& b, std::size_t at, std::uint32_t v) {
  for (int i = 0; i < 4; ++i) b[at + static_cast<std::size_t>(i)] = static_cast<std::uint8_t>(v >> (24 - 8 * i));
}
std::uint32_t get(const std::vector<std::uint8_t>& b, std::size_t at) {
  return std::uint32_t{b[at]} << 24 | std::uint32_t{b[at + 1]} << 16 | std::uint32_t{b[at + 2]} << 8 | b[at + 3];
}

// The game's containers hold the pictures; ours has those of the page, sorted by name and on its own places.
void containers() {
  const std::vector<std::string> names = {"image/component/psp/btn.png", "image/component/psp/btn_f.png", "image/component/psp/btn_off.png",
      "image/component/psp/cursor.png", "image/component/psp/dot.png", "image/component/psp/pulldown_base.png", "image/component/psp/pulldown_btn.png",
      "image/component/psp/pulldown_btn_i.png", "image/component/psp/pulldown_btn_over.png", "image/component/psp/pulldown_flame.png",
      "image/component/psp/pulldown_slider.png", "image/component/psp/pulldown_slider_i.png", "image/component/psp/pulldown_slider_over.png",
      "image/gt5m/bg/top.png", "image/gt5m/button/close_S.png", "image/gt5m/option/dot.png", "image/gt5m/panel/arc_head.png", "image/gt5m/test/fr_focus.png", "other.png"};
  std::vector<std::uint8_t> game(0x20 + 16 * names.size());
  std::copy_n("3bpg", 4, game.begin());
  put(game, 0x0c, static_cast<std::uint32_t>(names.size()));
  put(game, 0x10, 0x20);
  for (std::size_t i = 0; i < names.size(); ++i) {
    put(game, 0x20 + 16 * i, static_cast<std::uint32_t>(game.size()));
    game.insert(game.end(), names[i].begin(), names[i].end());
    game.push_back(0);
    put(game, 0x24 + 16 * i, static_cast<std::uint32_t>(game.size()));
    put(game, 0x28 + 16 * i, 3);
    game.insert(game.end(), {static_cast<std::uint8_t>(i), 1, 2});
  }
  std::vector<gt::vfs::Vfs::ModOverride> files;
  const auto read = [&](const std::string&, std::vector<std::uint8_t>* out) { return *out = game, true; };
  check(add_page_files(read, files) && pages_ready(), "the page's files");
  const auto it = std::find_if(files.begin(), files.end(), [](const auto& f) { return f.path == "projects/gt5m/gtmod/FR/PageRoot.gpb"; });
  check(it != files.end(), "one container for each language");
  if (it == files.end()) return;
  const std::vector<std::uint8_t>& ours = it->bytes;
  check(get(ours, 0x0c) == 14, "all but the background and those nobody asked for");
  std::string last;
  for (std::uint32_t i = 0; i < get(ours, 0x0c); ++i) {
    const std::string name(reinterpret_cast<const char*>(&ours[get(ours, 0x20 + 16 * i)]));
    const std::uint32_t data = get(ours, 0x24 + 16 * i);
    const auto index = static_cast<std::size_t>(std::find(names.begin(), names.end(), name) - names.begin());
    check(name > last && data % 0x80 == 0 && get(ours, 0x28 + 16 * i) == 3 && index < names.size() && ours[data] == index, "a picture is found again");
    last = name;
  }
  put(game, 0x0c, 0xffffffff);
  files.clear();
  check(!add_page_files(read, files) && files.empty() && !pages_ready(), "a damaged container gives no page");
}

}  // namespace

int main() {
  refusals();
  owners();
  changes();
  keys();
  values();
  maps();
  free_pages();
  cars_of_pages();
  car_lists();
  card_rows();
  lines_of_text();
  texts_of_mods();
  writing();
  containers();
  if (failures == 0) std::puts("pages: ok");
  return failures == 0 ? 0 : 1;
}
