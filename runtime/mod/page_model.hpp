// The pages mods open over the game's menus (gtts:ui openPage): what is on them, where each line stands, which one is
// chosen and how far the page is scrolled. The game's script draws only the lines in view (runtime/mod/gtts/pages.ts),
// so a table of a thousand rows costs no more than a short one.
#pragma once

#include <functional>
#include <string>
#include <string_view>
#include <vector>

#include "mod/api/gtts_host.hpp"

namespace gt::mod {

// The same numbers are in tools/gtts/lib/tests/doubles.mjs and docs/modding.md.
struct PageLimits {
  static constexpr int kPages = 8;  // open at once, of one mod
  static constexpr std::size_t kItems = 300, kRows = 1000, kColumns = 8, kOptions = 100, kCars = 500, kShapes = 64;
  static constexpr std::size_t kPlaces = 32, kPlaceShapes = 16;                    // of a map; of a place
  static constexpr std::size_t kFlyers = 200;                                      // of a card row
  static constexpr std::size_t kTitle = 64, kText = 256, kLabel = 1000, kId = 64;  // bytes
  static constexpr int kInput = 64;                                                // letters
  static constexpr int kSteps = 10000;                                             // of a slider
};
// Where the lines are, on the game's screen of 480x272.
inline constexpr float kPageLeft = 20, kPageTop = 44, kPageWidth = 440, kPageHeight = 200;
// A map and a card row fill the screen instead: what they show stands anywhere on it.
inline constexpr int kScreenWidth = 480, kScreenHeight = 272;
// A card row on that screen: the chosen card in the middle, a smaller one peeking in from each side. A card is as wide
// as 450 is to 200.
inline constexpr float kMidX = 82, kMidY = 55, kMidW = 316, kMidH = 140;
inline constexpr float kSideLeft = -118, kSideRight = 408, kSideY = 83, kSideW = 190, kSideH = 84;

// The car of a page stands on the game's own car stage, which always fills the screen: a box on it is reached by aiming
// the camera. These are the dealership's camera, and the middle and the size of what it shows between a map's bands.
inline constexpr float kStageFar = 9, kStageUp = 1.3f, kStageAim = 0.4f, kStageFov = 21;
inline constexpr int kStageTop = 26, kStageHeight = 226, kStageLeastWidth = 120, kStageLeastHeight = 60;

struct PageError {
  std::string code, message;
};

class PageModel {
 public:
  using Known = std::function<bool(int mod, std::string_view picture)>;
  explicit PageModel(Known picture) : picture_(std::move(picture)) {}

  // Each answers the error, or none. `told` gets the page's id. A page that is refused changes nothing.
  std::optional<PageError> open(int mod, const Value& page, std::string& told);
  // Items are found by their id: what the change names is set, all else stays. A new id is added at the end.
  std::optional<PageError> update(int mod, std::string_view id, const Value& changes);
  // Without an id: the page of the mod that was opened last.
  std::optional<PageError> close(int mod, std::string_view id, std::string& closed);
  void close_mod(int mod);

  bool empty() const { return pages_.empty(); }
  std::string top_id() const { return pages_.empty() ? "" : pages_.back().id; }
  int top_mod() const { return pages_.empty() ? -1 : pages_.back().mod; }

  // Of the page on top. A line is a number: 1000 * the item + the row or the car in it; -1 is the way back.
  Value view();
  // Left or right on a chosen seek bar moves it: what is to be told, nil when the chosen item is none.
  Value nudge(std::string_view name);
  // "up", "down", "left", "right", "pageup", "pagedown". False when there is nowhere to go. On a map the arrows jump to
  // the nearest place that way, and up from the topmost one goes to the way back. In a card row left and right bring
  // the next card to the middle, page up and page down the fifth.
  bool key(std::string_view name);
  // On a map with an onChoose another place was chosen since this was last asked: what is to be told, else nil.
  Value chosen();
  void focus(int line);  // the mouse stands on it
  bool card_row() const { return !pages_.empty() && screen_of(pages_.back()) != nullptr && screen_of(pages_.back())->kind == Kind::Cards; }
  // The line was pressed: {id, call: "onPress"|"onChange", payload}, nil when nothing is to be told.
  Value press(int line);
  // A choice or a slider now stands at `index`: the same.
  Value set(int line, int index);
  std::string slider_text(int line, int index) const;
  // The text of an input, and its new one.
  const std::string* input(int line, int* max) const;
  Value typed(int line, std::string text);

 private:
  enum class Kind { Button, Toggle, Choice, Slider, Input, Label, Heading, Gap, Picture, Progress, Table, Cars, Canvas, Seek, Icons, Map, Cards };
  struct Item {
    std::string id;
    Kind kind = Kind::Label;
    std::string text, help, value, unit, picture;
    bool disabled = false, hidden = false, on = false, pressable = false, large = false;
    int index = 0, marked = -1, max_length = 32, width = 0, height = 0;
    float min = 0, max = 1, step = 1, number = 0;
    std::vector<std::string> options, head;
    struct Car {
      std::string id;
      int colour = 0;
    };
    std::vector<Car> cars;  // the game's small pictures
    struct Button {
      std::string id, picture, help;
    };
    std::vector<Button> buttons;  // of a row of icons
    struct Place {
      std::string id, label, help, picture;
      int x = 0, y = 0, w = 0, h = 0;  // on the screen
      Value::List draw;                // over all else while it is chosen
    };
    std::vector<Place> places;  // of a map; `index` is the one last chosen
    struct Flyer {
      std::string id, picture, title, help, badge;
      bool disabled = false;
    };
    std::vector<Flyer> flyers;  // of a card row; `index` is the one in the middle
    bool choose = false;        // a change has named that one: the focus goes there
    bool framed = true, choosable = false;  // of a map: the bars at its top and foot; whether it has an onChoose
    int chosen = 0;             // the place onChoose was last told of
    std::vector<std::vector<std::string>> rows;
    Value::List draw;
    int revision = 0;
  };
  struct Stage {
    std::string car, text;
    int colour = 0, x = 0, y = 0, w = 0, h = 0;  // without a width: all the page leaves free
  };
  struct Page {
    std::string id, title, subtitle, help, background = "dark";
    Stage stage;  // without a car: none
    int mod = -1, columns = 1, focus = kNowhere;
    float scroll = 0;
    std::vector<Item> items;
  };
  struct Line {
    int number;
    float x, y, w, h;
    bool focus;
  };
  static constexpr int kBack = -1, kNowhere = -2;

  std::optional<PageError> read_page(const Value& from, Page& page, bool change);
  static std::optional<PageError> read_cars(const Value& from, const std::string& where, std::vector<Item::Car>& out);
  static std::optional<PageError> read_stage(const Value& from, Stage& stage);
  static Value stage_view(const Page& page);
  std::optional<PageError> read_item(const Value& from, Item& item, int mod, bool change);
  std::vector<Line> lines(const Page& page) const;
  void show(const std::vector<Line>& all, int number);
  // The map or the card row on the page, or none. It fills the screen, so such a page does not scroll.
  static const Item* screen_of(const Page& page);
  static bool fills_screen(Kind kind) { return kind == Kind::Map || kind == Kind::Cards; }
  // The place nearest to `from` on that side, or none.
  static const Line* nearest(const std::vector<Line>& all, const Line& from, std::string_view way);
  Item* item_of(int line);
  const Item* item_of(int line) const { return const_cast<PageModel*>(this)->item_of(line); }
  static float height(const std::vector<Line>& all);
  static int steps(const Item& item);
  static std::string number_text(const Item& item, float value);

  Known picture_;
  std::vector<Page> pages_;  // the last one is shown
  int count_ = 0, revision_ = 0;
};

// The lines of `text` as the game's menus write it, none wider than `width` but where one word is.
std::vector<std::string> wrapped(const std::string& text, float width);
Value texts(const std::vector<std::string>& all);

}  // namespace gt::mod
