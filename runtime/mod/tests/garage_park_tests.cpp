// Cars of mods in the saved garage (tables/garage_park.hpp): out with the mod gone, back with it, nothing lost.
#include "mod/tables/garage_park.hpp"

#include <cstdio>
#include <cstdlib>
#include <cstring>

using namespace gt::mod;

namespace {

#define CHECK(x) \
  if (!(x)) { std::fprintf(stderr, "line %d: %s\n", __LINE__, #x); std::exit(1); }

constexpr std::size_t kVanilla = 3, kModKey = 0x6881;
constexpr std::uint32_t kNone = 0xffffffffu;
using Blob = std::vector<std::uint8_t>;

const std::vector<ModCar> kCars = {{"my_car", "my.mod", kModKey, 1}};

void put32(std::uint8_t* p, std::uint32_t v) { std::memcpy(p, &v, 4); }
std::uint32_t get32(const std::uint8_t* p) {
  std::uint32_t v;
  std::memcpy(&v, p, 4);
  return v;
}

std::size_t size_of(std::size_t records) {
  return kGarageHeader + records * kGarageRecord + 2 * kGarageList * 4 + kGarageFavourites * kCarParameter;
}
std::uint8_t* record(Blob& b, std::size_t i) { return b.data() + kGarageHeader + i * kGarageRecord; }
std::uint8_t* list(Blob& b, std::size_t which) { return record(b, get32(b.data())) + which * kGarageList * 4; }
std::uint8_t* favourite(Blob& b, std::size_t i) { return list(b, 2) + i * kCarParameter; }

Blob parameter(std::uint32_t code) {
  Blob p(kCarParameter, 0);
  put32(p.data() + 0x30, code);
  put32(p.data() + 0x34, code == kNone ? kNone : 0);
  return p;
}
void set_favourite(Blob& b, std::size_t i, std::uint32_t code) {
  std::memcpy(favourite(b, i), parameter(code).data(), kCarParameter);
}
void set_item(Blob& b, std::size_t which, std::size_t i, std::uint16_t id) {
  std::memcpy(list(b, which) + i * 4, &id, 2);
}

// A collection of `records` cars with nothing in it.
Blob empty(std::size_t records) {
  Blob b(size_of(records), 0);
  put32(b.data(), records);
  put32(b.data() + 0x10, kNone);
  put32(b.data() + 0x14, kNone);
  for (std::size_t i = 0; i < kGarageFavourites; ++i) set_favourite(b, i, kNone);
  return b;
}

// The live collection with the mod: its car owned (once), gained and driven last, a favourite and ridden.
Blob live_with_mod(std::size_t favourites_before) {
  Blob b = empty(kVanilla + 1);
  put32(b.data() + 4, 1);
  put32(b.data() + 8, 1);
  record(b, 1)[0] = 0x81, record(b, 1)[1] = 0x68, record(b, 1)[2] = 0x01;
  for (std::size_t which = 0; which < 2; ++which) {
    set_item(b, which, 0, 100);
    set_item(b, which, 1, kModKey);
  }
  for (std::size_t i = 0; i < favourites_before; ++i) set_favourite(b, i, 100 + i);
  set_favourite(b, favourites_before, kModKey);
  put32(b.data() + 0x10, kModKey);
  put32(b.data() + 0x14, 0);
  return b;
}

Blob save(const Blob& live, std::span<const ModCar> cars, const ParkedCars& parked) {
  Blob out;
  const Blob vacant = parameter(kNone);
  return garage_save(live, cars, parked, vacant, &out) ? out : live;
}
Blob load(const Blob& saved, std::span<const ModCar> cars, ParkedCars* parked) {
  Blob out;
  return garage_load(saved, cars, parked, &out) ? out : saved;
}

}  // namespace

int main() {
  ParkedCars parked;
  const Blob live = live_with_mod(2);
  const Blob saved = save(live, kCars, {});

  // The saved blob is a collection of the game's own cars, with ours behind it.
  CHECK(get32(saved.data()) == kVanilla && get32(saved.data() + 4) == 0 && get32(saved.data() + 8) == 0);
  CHECK(saved.size() > size_of(kVanilla));
  CHECK(load(saved, kCars, &parked) == live && parked.entries.empty());

  // Without the mod: nothing of it is seen (the ridden car too), and saving again writes the same bytes.
  Blob gone = load(saved, {}, &parked);
  CHECK(gone.size() == size_of(kVanilla) && parked.entries.size() == 5);
  CHECK(get32(gone.data() + 0x14) == kNone);
  CHECK(save(gone, {}, parked) == saved);

  // Meanwhile the player fills the favourites and the recent list and takes another car.
  for (std::size_t i = 0; i < kGarageFavourites; ++i) set_favourite(gone, i, 200 + i);
  for (std::size_t i = 0; i < kGarageList; ++i) set_item(gone, 0, i, 300 + i);
  put32(gone.data() + 0x10, 200);
  put32(gone.data() + 0x14, 0);
  const Blob busy = save(gone, {}, parked);
  Blob back = load(busy, kCars, &parked);
  CHECK(record(back, 1)[2] == 0x01 && get32(back.data() + 8) == 1);
  CHECK(get32(favourite(back, 29) + 0x30) == 229);  // the player's thirty stay
  CHECK(parked.entries.size() == 1);                // the mod's favourite waits
  CHECK(get32(back.data() + 0x10) == 200);
  std::uint16_t oldest, second;
  std::memcpy(&oldest, list(back, 0), 2);
  std::memcpy(&second, list(back, 0) + 4, 2);
  CHECK(oldest == kModKey && second == 301);  // the list was full: its oldest went

  // A place is free again: the favourite comes back.
  Blob freed = save(back, kCars, parked);
  put32(favourite(back, 29) + 0x30, kNone), put32(favourite(back, 29) + 0x34, kNone);
  freed = save(back, kCars, parked);
  back = load(freed, kCars, &parked);
  CHECK(parked.entries.empty());
  std::size_t mods = 0;
  for (std::size_t i = 0; i < kGarageFavourites; ++i) mods += get32(favourite(back, i) + 0x30) == kModKey;
  CHECK(mods == 1);

  // A build from before this saves and drops the appended part: the copy beside the save brings it back, but only
  // into a garage that still has every car of the game it was made with.
  Blob owner = live_with_mod(0);
  record(owner, 0)[0] = 7, record(owner, 0)[2] = 0x02;
  const Blob with = save(owner, kCars, {});
  const std::string copy = garage_copy(with);
  CHECK(!copy.empty() && garage_copy(load(with, {}, &parked)).empty());
  const Blob dropped(with.begin(), with.begin() + size_of(kVanilla));
  Blob restored;
  CHECK(garage_restore(dropped, copy, &restored) && restored == with);
  Blob other = dropped;
  record(other, 0)[2] = 0x01;
  CHECK(!garage_restore(other, copy, &restored));
  CHECK(!garage_restore(with, copy, &restored));  // nothing was dropped
  CHECK(!garage_restore(dropped, "zz", &restored) && !garage_restore(dropped, "ffffffff", &restored));

  // A damaged length of the appended part (12 bytes more wraps in 32 bits): what is whole is still read.
  Blob long_tail = saved;
  put32(long_tail.data() + size_of(kVanilla) + 8, 0xffffffffu);
  load(long_tail, {}, &parked);
  CHECK(parked.entries.size() == 5);

  // The same through the game's own calls: saved with the mod's car, loaded without it, saved, loaded with it.
  {
    const int collection = 0;
    const Blob vacant = parameter(kNone);
    const auto hook = [&](std::uint32_t op, const Blob& in) {
      const std::uint32_t size = garage_hook(op, &collection, in.data(), in.size(), vacant.data(), nullptr);
      if (size == 0) return in;
      Blob out(size);
      CHECK(garage_hook(op, &collection, in.data(), in.size(), vacant.data(), out.data()) == size);
      return out;
    };
    set_mod_cars(kCars);
    const Blob stored = hook(1, live);
    CHECK(stored == saved && hook(0, stored) == live);

    set_mod_cars({});
    const Blob without = hook(0, stored);
    CHECK(without.size() == size_of(kVanilla));
    CHECK(garage_hook(7, &collection, nullptr, 0, nullptr, nullptr) == 1);  // the car is aside of this collection
    CHECK(hook(1, without) == stored);

    // A car parameter outside the garage that names the missing car: read as no car, saved as it was.
    Blob named = parameter(kModKey);
    for (std::size_t block = 1; block < 3; ++block)  // the game's other two blocks, holding no car
      std::memset(named.data() + 0x30 + block * 0x180, 0xff, 8);
    Blob blank(kCarParameter);
    CHECK(garage_hook(3, &collection, named.data(), named.size(), nullptr, blank.data()) == kCarParameter);
    CHECK(get32(blank.data() + 0x30) == kNone && get32(blank.data() + 0x34) == kNone);
    Blob written(kCarParameter);
    CHECK(garage_hook(4, &collection, blank.data(), blank.size(), nullptr, written.data()) == kCarParameter);
    CHECK(written == named);
    CHECK(garage_hook(5, &collection, named.data(), named.size(), nullptr, nullptr) == 1);
    char name[0x100] = {};
    garage_hook(6, &collection, named.data() + 0x30, 8, nullptr, reinterpret_cast<std::uint8_t*>(name));
    CHECK(std::strcmp(name, "a car of a missing mod") == 0);

    set_mod_cars(kCars);
    CHECK(hook(0, stored) == live);
    CHECK(garage_hook(5, &collection, named.data(), named.size(), nullptr, nullptr) == 0);
    CHECK(garage_hook(3, &collection, named.data(), named.size(), nullptr, blank.data()) == 0);
    hook(2, live);  // a new collection: nothing of the old one is kept
    set_mod_cars({});
    CHECK(garage_hook(7, &collection, nullptr, 0, nullptr, nullptr) == 0);
  }

  // The mod's next version has one colour of this car: what was kept of another shows as of the first, in the garage,
  // the favourites, the lists and the car driven, and every number is saved as it was.
  {
    constexpr int kOwned = 3;
    std::vector<ModCar> all = kCars, one = kCars;
    one[0].colours = 1;
    Blob had = live_with_mod(2);
    record(had, 1)[2] = 0, record(had, 1)[2 + kOwned] = 0x02;
    favourite(had, 2)[0x30 + 0x10] = kOwned;
    list(had, 0)[4 + 2] = kOwned;
    put32(had.data() + 0x0c, kOwned);
    const Blob stored = save(had, all, {});

    ParkedCars aside;
    Blob shown = load(stored, one, &aside);
    CHECK(record(shown, 1)[2] == 0x02 && record(shown, 1)[2 + kOwned] == 0 && get32(shown.data() + 8) == get32(had.data() + 8));
    CHECK(favourite(shown, 2)[0x30 + 0x10] == 0 && list(shown, 0)[4 + 2] == 0 && get32(shown.data() + 0x0c) == 0);
    CHECK(save(shown, one, aside) == stored);
    ParkedCars back;
    CHECK(load(save(shown, one, aside), all, &back) == had);  // the colours come back

    // Meanwhile one is sold and one of the first colour bought: that many are of each.
    record(shown, 1)[2] = 0x03;
    Blob kept = load(save(shown, one, aside), all, &back);
    CHECK(record(kept, 1)[2] == 0x01 && record(kept, 1)[2 + kOwned] == 0x02);
    record(shown, 1)[2] = 0x01;
    kept = load(save(shown, one, aside), all, &back);
    CHECK(record(kept, 1)[2] == 0 && record(kept, 1)[2 + kOwned] == 0x01);

    // A car parameter outside the garage: the game reads it in the first colour, the kept number is saved.
    set_mod_cars(one);
    const int object = 0;
    Blob current = parameter(kModKey);
    current[0x30 + 0x10] = kOwned;
    Blob out(kCarParameter);
    CHECK(garage_hook(3, &object, current.data(), current.size(), nullptr, out.data()) == 0);
    Blob read = current;
    read[0x30 + 0x10] = 0;
    CHECK(garage_hook(4, &object, read.data(), read.size(), nullptr, out.data()) == kCarParameter && out == current);
    set_mod_cars({});
  }

  // Saved, the mod removed, played on, put back with another number (the launcher moved it: a newer car of another
  // mod had its own, or the numbers were made anew). The car is where it was, under the number it has now; a replay
  // driven with it is played only while that car is there.
  {
    constexpr std::uint32_t kMoved = 0x9999;
    const std::vector<ModCar> moved = {{"my_car", "my.mod", kMoved, 1}};
    ParkedCars aside;
    const Blob without = load(saved, {}, &aside);
    Blob again = load(save(without, {}, aside), moved, &aside);
    CHECK(aside.entries.empty() && record(again, 1)[0] == 0x99 && record(again, 1)[1] == 0x99 && record(again, 1)[2] == 1);
    CHECK(get32(favourite(again, 2) + 0x30) == kMoved && get32(again.data() + 0x10) == kMoved);
    for (std::size_t which = 0; which < 2; ++which) {
      std::uint16_t id;
      std::memcpy(&id, list(again, which) + 4, 2);
      CHECK(id == kMoved);
    }
    const Blob replay = parameter(kMoved);
    set_mod_cars(moved);
    CHECK(garage_hook(5, &aside, replay.data(), replay.size(), nullptr, nullptr) == 0);
    set_mod_cars({});
    CHECK(garage_hook(5, &aside, replay.data(), replay.size(), nullptr, nullptr) == 1);
  }

  // No mod, no trailer: the blob is the game's own.
  Blob plain = empty(kVanilla), out;
  CHECK(!garage_load(plain, {}, &parked, &out));
  CHECK(!garage_save(plain, {}, {}, parameter(kNone), &out));
  std::puts("garage_park_tests: OK");
  return 0;
}
