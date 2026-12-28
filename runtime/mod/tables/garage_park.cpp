#include "mod/tables/garage_park.hpp"

#include <algorithm>
#include <cstdio>
#include <cstring>
#include <map>

namespace gt::mod {
namespace {

enum Kind : std::uint8_t { Record = 1, Recent = 2, Newly = 3, Favourite = 4, Riding = 5 };

constexpr std::size_t kList = kGarageList * 4;
constexpr std::size_t kRiding = 0x0c, kRidingSize = 12;
constexpr std::uint32_t kNoCode = 0xffffffffu;
constexpr char kMagic[4] = {'G', 'T', 'T', 'C'};

std::uint32_t get32(const std::uint8_t* p) {
  std::uint32_t v;
  std::memcpy(&v, p, 4);
  return v;
}
void put32(std::uint8_t* p, std::uint32_t v) { std::memcpy(p, &v, 4); }
std::uint16_t get16(const std::uint8_t* p) {
  std::uint16_t v;
  std::memcpy(&v, p, 2);
  return v;
}

std::size_t body_size(std::size_t records) {
  return kGarageHeader + records * kGarageRecord + 2 * kList + kGarageFavourites * kCarParameter;
}

// The code of the block a car parameter drives: low word, high word (the table, 0 for GENERIC_CAR).
const std::uint8_t* code_of(const std::uint8_t* parameter) {
  const std::size_t block = parameter[4] < 3 ? parameter[4] : 0;
  return parameter + 0x30 + block * 0x180;
}
bool vacant_code(const std::uint8_t* code) { return get32(code) == kNoCode && get32(code + 4) == kNoCode; }

bool owns(const std::uint8_t* record) {
  for (std::size_t i = 2; i < kGarageRecord; ++i)
    if (record[i] != 0) return true;
  return false;
}
std::uint32_t copies(const std::uint8_t* record) {
  std::uint32_t n = 0;
  for (std::size_t i = 2; i < kGarageRecord; ++i) n += record[i] & 0x0f;
  return n;
}

const ModCar* by_key(std::span<const ModCar> cars, std::uint32_t key) {
  for (const auto& car : cars)
    if (car.key == key) return &car;
  return nullptr;
}

// Positions of the mods' cars in a collection of `count` records, or false when they do not fit it.
bool mod_positions(std::span<const ModCar> cars, std::size_t count, std::vector<char>* taken) {
  taken->assign(count, 0);
  for (const auto& car : cars) {
    if (car.index >= count || (*taken)[car.index]) return false;
    (*taken)[car.index] = 1;
  }
  return true;
}

struct Parsed {
  std::uint8_t kind;
  std::string label, mod;
  std::span<const std::uint8_t> data, payload;
};

// Entries of the trailer; whatever does not parse ends it.
std::vector<Parsed> parse_trailer(std::span<const std::uint8_t> tail) {
  std::vector<Parsed> out;
  if (tail.size() < 12 || std::memcmp(tail.data(), kMagic, 4) != 0 || get32(tail.data() + 4) != 1) return out;
  std::size_t at = 12;
  const std::size_t end = std::min<std::size_t>(tail.size(), std::size_t{12} + get32(tail.data() + 8));
  while (at + 5 <= end) {
    Parsed e;
    e.kind = tail[at];
    const std::size_t bytes = get32(tail.data() + at + 1);
    at += 5;
    if (bytes > end - at) break;
    e.payload = tail.subspan(at, bytes);
    at += bytes;
    const auto* begin = e.payload.data();
    const auto* stop = begin + e.payload.size();
    const auto* label_end = std::find(begin, stop, 0);
    if (label_end == stop) continue;
    const auto* mod_end = std::find(label_end + 1, stop, 0);
    if (mod_end == stop) continue;
    e.label.assign(begin, label_end);
    e.mod.assign(label_end + 1, mod_end);
    e.data = e.payload.subspan(static_cast<std::size_t>(mod_end + 1 - begin));
    out.push_back(std::move(e));
  }
  return out;
}

std::size_t data_size(std::uint8_t kind) {
  switch (kind) {
    case Record: return kGarageRecord;
    case Recent:
    case Newly: return 4 + 4;
    case Favourite: return 4 + kCarParameter;
    case Riding: return kRidingSize;
    default: return 0;
  }
}

ParkedCars::Entry entry(std::uint8_t kind, const ModCar& car, std::span<const std::uint8_t> head,
                        std::span<const std::uint8_t> data) {
  ParkedCars::Entry e;
  e.kind = kind;
  e.payload.reserve(car.label.size() + car.mod.size() + 2 + head.size() + data.size());
  e.payload.insert(e.payload.end(), car.label.begin(), car.label.end());
  e.payload.push_back(0);
  e.payload.insert(e.payload.end(), car.mod.begin(), car.mod.end());
  e.payload.push_back(0);
  e.payload.insert(e.payload.end(), head.begin(), head.end());
  e.payload.insert(e.payload.end(), data.begin(), data.end());
  return e;
}

std::uint32_t list_length(const std::uint8_t* list) {
  std::uint32_t n = 0;
  while (n < kGarageList && get16(list + n * 4) != 0) ++n;
  return n;
}

// Where a colour is kept: the car's record, a favourite, the two lists, the car being driven.
enum Place : std::uint8_t { InRecord, InFavourite, InRecent, InNewly, InRiding };

constexpr std::size_t kBlocks = 0x30, kBlock = 0x180, kColour = 0x10;  // of a car parameter: its three cars

int colour_of(const std::uint8_t* parameter) { return static_cast<std::int8_t>(code_of(parameter)[kColour]); }
void set_colour(std::uint8_t* parameter, std::uint32_t key, std::uint8_t colour) {
  for (std::size_t block = 0; block < 3; ++block) {
    std::uint8_t* car = parameter + kBlocks + block * kBlock;
    if (get32(car) == key && get32(car + 4) == 0) car[kColour] = colour;
  }
}
bool names(const std::uint8_t* code, std::uint32_t key) { return get32(code) == key && get32(code + 4) == 0; }

std::uint8_t* favourite_in(std::uint8_t* favourites, std::uint32_t key, int colour) {
  for (std::size_t i = 0; i < kGarageFavourites; ++i) {
    std::uint8_t* slot = favourites + i * kCarParameter;
    if (names(code_of(slot), key) && colour_of(slot) == colour) return slot;
  }
  return nullptr;
}
std::uint8_t* item_in(std::uint8_t* list, std::uint32_t key, int colour) {
  for (std::uint32_t i = 0, n = list_length(list); i < n; ++i)
    if (get16(list + i * 4) == key && list[i * 4 + 2] == colour) return list + i * 4;
  return nullptr;
}

// A later version of a mod may give a car fewer colours than a save knows. What is of a colour past them counts as of
// the first, where the first has nothing of its own there already: the game shows no car in a colour it does not have.
void first_colour(std::uint8_t* live, std::size_t records, const ModCar& car,
                  std::vector<ParkedCars::Recoloured>& done) {
  std::uint8_t* record = live + kGarageHeader + car.index * kGarageRecord;
  const std::uint8_t first = record[2];
  for (std::size_t c = std::max<std::uint32_t>(car.colours, 1); c + 2 < kGarageRecord; ++c) {
    const std::uint8_t byte = record[2 + c];
    const int owned = byte & 0x0f, had = record[2] & 0x0f;
    if (owned == 0 || had + owned > 0x0f) continue;
    record[2] = had == 0 ? byte : static_cast<std::uint8_t>(record[2] + owned);
    record[2 + c] = 0;
    done.push_back({car.key, InRecord, static_cast<std::uint8_t>(c), byte, first});
  }
  std::uint8_t* lists = live + kGarageHeader + records * kGarageRecord;
  std::uint8_t* favourites = lists + 2 * kList;
  for (std::size_t i = 0; i < kGarageFavourites; ++i) {
    std::uint8_t* slot = favourites + i * kCarParameter;
    const int colour = colour_of(slot);
    if (!names(code_of(slot), car.key) || colour < static_cast<int>(car.colours) || favourite_in(favourites, car.key, 0))
      continue;
    set_colour(slot, car.key, 0);
    done.push_back({car.key, InFavourite, static_cast<std::uint8_t>(colour)});
  }
  for (std::uint8_t which = 0; which < 2; ++which) {
    std::uint8_t* list = lists + which * kList;
    for (std::uint32_t i = 0, n = list_length(list); i < n; ++i) {
      std::uint8_t* item = list + i * 4;
      if (get16(item) != car.key || item[2] < car.colours || item_in(list, car.key, 0)) continue;
      done.push_back({car.key, static_cast<std::uint8_t>(InRecent + which), item[2]});
      item[2] = 0;
    }
  }
  if (names(live + kRiding + 4, car.key) && get32(live + kRiding) >= car.colours && get32(live + kRiding) < 32) {
    done.push_back({car.key, InRiding, live[kRiding]});
    put32(live + kRiding, 0);
  }
}

// The kept numbers back, into a copy of the live collection that is to be saved.
void own_colours(std::uint8_t* live, std::size_t records, std::span<const ModCar> cars,
                 const std::vector<ParkedCars::Recoloured>& done) {
  std::uint8_t* lists = live + kGarageHeader + records * kGarageRecord;
  for (const auto& was : done) {
    const ModCar* car = by_key(cars, was.key);
    if (car == nullptr) continue;
    std::uint8_t* at = nullptr;
    switch (was.where) {
      case InRecord: {
        std::uint8_t* record = live + kGarageHeader + car->index * kGarageRecord;
        // What the player still has of them: what was sold while they showed as the first is gone.
        const int now = record[2] & 0x0f, take = std::min(now, was.count & 0x0f);
        if (take == 0) break;
        const std::uint8_t flags = (was.first & 0x0f) != 0 ? was.count : record[2];
        record[2 + was.colour] = static_cast<std::uint8_t>((flags & 0xf0) | take);
        record[2] = now > take ? static_cast<std::uint8_t>((record[2] & 0xf0) | (now - take)) : was.first;
        break;
      }
      case InFavourite:
        if ((at = favourite_in(lists + 2 * kList, was.key, 0)) != nullptr) set_colour(at, was.key, was.colour);
        break;
      case InRecent:
      case InNewly:
        if ((at = item_in(lists + (was.where - InRecent) * kList, was.key, 0)) != nullptr) at[2] = was.colour;
        break;
      case InRiding:
        if (names(live + kRiding + 4, was.key) && get32(live + kRiding) == 0) put32(live + kRiding, was.colour);
        break;
    }
  }
}

}  // namespace

bool garage_load(std::span<const std::uint8_t> saved, std::span<const ModCar> cars, ParkedCars* parked,
                 std::vector<std::uint8_t>* live) {
  parked->entries.clear();
  parked->recoloured.clear();
  if (saved.size() < kGarageHeader) return false;
  const std::size_t count = get32(saved.data());
  if (count > 0xffff || saved.size() < body_size(count)) return false;
  const std::vector<Parsed> trailer = parse_trailer(saved.subspan(body_size(count)));
  if (trailer.empty() && cars.empty()) return false;

  const std::size_t live_count = count + cars.size();
  std::vector<char> taken;
  if (!mod_positions(cars, live_count, &taken)) {
    // The car table is not the one the mods' cars were placed in: nothing of theirs is let in, and nothing is lost.
    cars = {};
    taken.assign(count, 0);
  }
  const std::size_t records = taken.size();
  live->assign(body_size(records), 0);
  std::uint8_t* out = live->data();
  std::memcpy(out, saved.data(), kGarageHeader);
  put32(out, static_cast<std::uint32_t>(records));
  std::uint32_t types = get32(out + 4), total = get32(out + 8);
  std::uint8_t* out_records = out + kGarageHeader;
  const std::uint8_t* in_records = saved.data() + kGarageHeader;
  for (std::size_t i = 0, from = 0; i < records; ++i)
    if (!taken[i]) std::memcpy(out_records + i * kGarageRecord, in_records + from++ * kGarageRecord, kGarageRecord);

  const std::uint8_t* in_lists = in_records + count * kGarageRecord;
  std::uint8_t* out_lists = out_records + records * kGarageRecord;
  std::memcpy(out_lists, in_lists, 2 * kList + kGarageFavourites * kCarParameter);
  std::uint8_t* favourites = out_lists + 2 * kList;
  std::size_t used = 0;
  while (used < kGarageFavourites && !vacant_code(code_of(favourites + used * kCarParameter))) ++used;

  for (const Parsed& e : trailer) {
    const ModCar* car = nullptr;
    for (const auto& c : cars)
      if (c.label == e.label && c.mod == e.mod) car = &c;
    const bool whole = e.data.size() == data_size(e.kind) && data_size(e.kind) != 0;
    const auto park = [&] { parked->entries.push_back({e.kind, {e.payload.begin(), e.payload.end()}}); };
    if (car == nullptr || !whole) {
      park();
      continue;
    }
    switch (e.kind) {
      case Record: {
        std::uint8_t* record = out_records + car->index * kGarageRecord;
        std::memcpy(record, e.data.data(), kGarageRecord);
        const std::uint16_t id = static_cast<std::uint16_t>(car->key);
        std::memcpy(record, &id, 2);
        if (copies(record) != 0) {
          ++types;
          total += copies(record);
        }
        break;
      }
      case Recent:
      case Newly: {
        std::uint8_t* list = out_lists + (e.kind == Newly ? kList : 0);
        std::uint32_t n = list_length(list);
        const std::uint32_t at = std::min<std::uint32_t>(get32(e.data.data()), n);
        std::uint8_t item[4];
        std::memcpy(item, e.data.data() + 4, 4);
        const std::uint16_t id = static_cast<std::uint16_t>(car->key);
        std::memcpy(item, &id, 2);
        if (n == kGarageList) {  // full: the oldest goes, as when the game adds one
          if (at == 0) break;
          std::memmove(list, list + 4, (at - 1) * 4);
          std::memcpy(list + (at - 1) * 4, item, 4);
        } else {
          std::memmove(list + (at + 1) * 4, list + at * 4, (n - at) * 4);
          std::memcpy(list + at * 4, item, 4);
        }
        break;
      }
      case Favourite: {
        if (used == kGarageFavourites) {  // the player filled the list meanwhile: it waits for a place
          park();
          break;
        }
        const std::size_t at = std::min<std::size_t>(get32(e.data.data()), used);
        std::uint8_t* slot = favourites + at * kCarParameter;
        std::memmove(slot + kCarParameter, slot, (used - at) * kCarParameter);
        std::memcpy(slot, e.data.data() + 4, kCarParameter);
        put32(const_cast<std::uint8_t*>(code_of(slot)), car->key);
        ++used;
        break;
      }
      case Riding:
        // A car the player took since is the one being driven.
        if (vacant_code(out + kRiding + 4)) {
          std::memcpy(out + kRiding, e.data.data(), kRidingSize);
          put32(out + kRiding + 4, car->key);
        }
        break;
      default: park();
    }
  }
  put32(out + 4, types);
  put32(out + 8, total);
  for (const auto& car : cars)
    if (car.colours < 32) first_colour(out, records, car, parked->recoloured);
  return true;
}

bool garage_save(std::span<const std::uint8_t> live, std::span<const ModCar> cars, const ParkedCars& parked,
                 std::span<const std::uint8_t> vacant, std::vector<std::uint8_t>* saved) {
  if (cars.empty() && parked.entries.empty()) return false;
  if (live.size() < kGarageHeader || vacant.size() != kCarParameter) return false;
  const std::size_t records = get32(live.data());
  if (records > 0xffff || live.size() < body_size(records)) return false;
  std::vector<char> taken;
  if (!mod_positions(cars, records, &taken)) {
    cars = {};
    taken.assign(records, 0);
  }
  const std::size_t count = records - cars.size();

  std::vector<std::uint8_t> kept_colours;
  if (!parked.recoloured.empty()) {
    kept_colours.assign(live.begin(), live.end());
    own_colours(kept_colours.data(), records, cars, parked.recoloured);
    live = kept_colours;
  }

  std::vector<ParkedCars::Entry> entries;
  saved->assign(body_size(count), 0);
  std::uint8_t* out = saved->data();
  std::memcpy(out, live.data(), kGarageHeader);
  put32(out, static_cast<std::uint32_t>(count));
  std::uint32_t types = get32(out + 4), total = get32(out + 8);

  const std::uint8_t* in_records = live.data() + kGarageHeader;
  for (std::size_t i = 0, to = 0; i < records; ++i)
    if (!taken[i]) std::memcpy(out + kGarageHeader + to++ * kGarageRecord, in_records + i * kGarageRecord, kGarageRecord);
  for (const auto& car : cars) {
    const std::uint8_t* record = in_records + car.index * kGarageRecord;
    if (!owns(record)) continue;
    entries.push_back(entry(Record, car, {}, {record, kGarageRecord}));
    if (copies(record) != 0) {
      --types;
      total -= copies(record);
    }
  }
  put32(out + 4, types);
  put32(out + 8, total);

  const std::uint8_t* in_lists = in_records + records * kGarageRecord;
  std::uint8_t* out_lists = out + kGarageHeader + count * kGarageRecord;
  for (std::size_t which = 0; which < 2; ++which) {
    const std::uint8_t* list = in_lists + which * kList;
    std::uint8_t* to = out_lists + which * kList;
    const std::uint32_t n = list_length(list);
    bool any = false;
    for (std::uint32_t i = 0; i < n; ++i) any = any || by_key(cars, get16(list + i * 4)) != nullptr;
    if (!any) {
      std::memcpy(to, list, kList);
      continue;
    }
    for (std::uint32_t i = 0, kept = 0; i < n; ++i) {
      const ModCar* car = by_key(cars, get16(list + i * 4));
      if (car == nullptr) {
        std::memcpy(to + kept++ * 4, list + i * 4, 4);
        continue;
      }
      std::uint8_t at[4];
      put32(at, i);
      entries.push_back(entry(which == 1 ? Newly : Recent, *car, at, {list + i * 4, 4}));
    }
  }

  const std::uint8_t* favourites = in_lists + 2 * kList;
  std::uint8_t* out_favourites = out_lists + 2 * kList;
  std::size_t kept = 0;
  for (std::size_t i = 0; i < kGarageFavourites; ++i) {
    const std::uint8_t* slot = favourites + i * kCarParameter;
    const std::uint8_t* code = code_of(slot);
    const ModCar* car = get32(code + 4) == 0 ? by_key(cars, get32(code)) : nullptr;
    if (car != nullptr) {
      std::uint8_t at[4];
      put32(at, static_cast<std::uint32_t>(i));
      entries.push_back(entry(Favourite, *car, at, {slot, kCarParameter}));
    } else if (!vacant_code(code)) {
      std::memcpy(out_favourites + kept++ * kCarParameter, slot, kCarParameter);
    }
  }
  // Without a mod's favourite the list is as it was, byte for byte.
  const bool moved = std::any_of(entries.begin(), entries.end(), [](const auto& e) { return e.kind == Favourite; });
  for (std::size_t i = kept; i < kGarageFavourites; ++i)
    std::memcpy(out_favourites + i * kCarParameter, moved ? vacant.data() : favourites + i * kCarParameter,
                kCarParameter);

  const bool riding = !vacant_code(live.data() + kRiding + 4);
  if (riding && get32(live.data() + kRiding + 8) == 0) {
    if (const ModCar* car = by_key(cars, get32(live.data() + kRiding + 4))) {
      entries.push_back(entry(Riding, *car, {}, {live.data() + kRiding, kRidingSize}));
      put32(out + kRiding, 0);
      put32(out + kRiding + 4, kNoCode);
      put32(out + kRiding + 8, kNoCode);
    }
  }
  for (const auto& e : parked.entries)
    if (e.kind != Riding || !riding) entries.push_back(e);

  if (entries.empty()) return true;
  std::size_t bytes = 0;
  for (const auto& e : entries) bytes += 5 + e.payload.size();
  const std::size_t at = saved->size();
  saved->resize(at + 12 + bytes);
  std::uint8_t* p = saved->data() + at;
  std::memcpy(p, kMagic, 4);
  put32(p + 4, 1);
  put32(p + 8, static_cast<std::uint32_t>(bytes));
  p += 12;
  for (const auto& e : entries) {
    *p++ = e.kind;
    put32(p, static_cast<std::uint32_t>(e.payload.size()));
    p += 4;
    std::memcpy(p, e.payload.data(), e.payload.size());
    p += e.payload.size();
  }
  return true;
}

namespace {

// How many of each of the game's own cars the records hold.
std::map<std::uint16_t, std::uint16_t> owned_cars(std::span<const std::uint8_t> saved, std::size_t count) {
  std::map<std::uint16_t, std::uint16_t> out;
  for (std::size_t i = 0; i < count; ++i) {
    const std::uint8_t* record = saved.data() + kGarageHeader + i * kGarageRecord;
    if (const auto n = copies(record)) out[get16(record)] += static_cast<std::uint16_t>(n);
  }
  return out;
}

// The size of the game's own part of `saved`, or 0 when it is not a whole collection.
std::size_t game_part(std::span<const std::uint8_t> saved) {
  if (saved.size() < kGarageHeader) return 0;
  const std::size_t count = get32(saved.data());
  return count <= 0xffff && saved.size() >= body_size(count) ? body_size(count) : 0;
}

}  // namespace

std::string garage_copy(std::span<const std::uint8_t> saved) {
  const std::size_t body = game_part(saved);
  if (body == 0 || parse_trailer(saved.subspan(body)).empty()) return {};
  const auto owned = owned_cars(saved, get32(saved.data()));
  std::vector<std::uint8_t> bytes(4 + owned.size() * 4);
  put32(bytes.data(), static_cast<std::uint32_t>(owned.size()));
  std::size_t at = 4;
  for (const auto& [id, n] : owned) {
    std::memcpy(bytes.data() + at, &id, 2);
    std::memcpy(bytes.data() + at + 2, &n, 2);
    at += 4;
  }
  bytes.insert(bytes.end(), saved.begin() + static_cast<std::ptrdiff_t>(body), saved.end());
  std::string hex;
  hex.reserve(bytes.size() * 2);
  for (const std::uint8_t b : bytes) {
    hex += "0123456789abcdef"[b >> 4];
    hex += "0123456789abcdef"[b & 15];
  }
  return hex;
}

bool garage_restore(std::span<const std::uint8_t> saved, const std::string& copy, std::vector<std::uint8_t>* out) {
  const std::size_t body = game_part(saved);
  if (body == 0 || !parse_trailer(saved.subspan(body)).empty() || copy.size() % 2 != 0) return false;
  std::vector<std::uint8_t> bytes(copy.size() / 2);
  for (std::size_t i = 0; i < copy.size(); ++i) {
    const char c = copy[i];
    const int v = c >= '0' && c <= '9' ? c - '0' : c >= 'a' && c <= 'f' ? c - 'a' + 10 : -1;
    if (v < 0) return false;
    bytes[i / 2] = static_cast<std::uint8_t>(bytes[i / 2] << 4 | v);
  }
  if (bytes.size() < 4 || get32(bytes.data()) > (bytes.size() - 4) / 4) return false;
  const std::size_t cars = get32(bytes.data());
  const auto owned = owned_cars(saved, get32(saved.data()));
  for (std::size_t i = 0; i < cars; ++i) {
    const auto have = owned.find(get16(bytes.data() + 4 + i * 4));
    if (have == owned.end() || have->second < get16(bytes.data() + 6 + i * 4)) return false;
  }
  out->assign(saved.begin(), saved.begin() + static_cast<std::ptrdiff_t>(body));
  out->insert(out->end(), bytes.begin() + static_cast<std::ptrdiff_t>(4 + cars * 4), bytes.end());
  return true;
}

namespace {

std::vector<ModCar> g_cars;
std::map<const void*, ParkedCars> g_parked;

// What a car parameter read as no car was read from, and what one was read from that names a colour its car has not.
std::map<const void*, std::vector<std::uint8_t>> g_blanked, g_recoloured;

bool lost_colour(const std::uint8_t* car) {
  const ModCar* mod = get32(car + 4) == 0 ? by_key(g_cars, get32(car)) : nullptr;
  return mod != nullptr && static_cast<std::int8_t>(car[kColour]) >= static_cast<std::int64_t>(mod->colours);
}

// A car code of a mod that is not there. The game's own numbers end far below 0x4000, where the mods' numbers start
// (content.hpp).
bool missing_car(const std::uint8_t* code) {
  const std::uint32_t key = get32(code);
  return get32(code + 4) == 0 && key >= 0x4000u && key < 0xff00u && by_key(g_cars, key) == nullptr;
}

// op 3: a car parameter outside the garage (the current car of the menus) that names a mod's car which is not there
// is read as no car. op 4: while it names none, it is saved as it was, so the car is current again with its mod. The
// game wipes the whole block of no car as it reads it, so only the three codes are asked.
std::uint32_t parameter_hook(std::uint32_t op, const void* object, const std::uint8_t* in, std::uint8_t* out) {
  if (op == 5) {
    const std::uint8_t* code = code_of(in);
    if (!missing_car(code)) return 0;
    std::fprintf(stderr, "[mods] replay: a driver's car is of a mod that is not there, the replay is not loaded\n");
    return 1;
  }
  if (op == 4) {
    const auto found = g_blanked.find(object);
    if (found == g_blanked.end()) {
      // The game reads such a car in its first colour (rewrite/r2_tail_ops/r2_tail_000a2de4_op.c): the kept one is
      // written while it is still that.
      const auto was = g_recoloured.find(object);
      if (was == g_recoloured.end()) return 0;
      std::vector<std::uint8_t> copy(in, in + kCarParameter);
      for (std::size_t block = 0; block < 3; ++block) {
        const std::size_t at = kBlocks + block * kBlock;
        if (lost_colour(was->second.data() + at) && std::memcmp(copy.data() + at, was->second.data() + at, 8) == 0 &&
            copy[at + kColour] == 0)
          copy[at + kColour] = was->second[at + kColour];
      }
      std::memcpy(out, copy.data(), kCarParameter);
      return kCarParameter;
    }
    for (std::size_t block = 0; block < 3; ++block)
      if (!vacant_code(in + kBlocks + block * kBlock)) return 0;
    std::memcpy(out, found->second.data(), kCarParameter);
    return kCarParameter;
  }
  std::vector<std::uint8_t> copy(in, in + kCarParameter);
  bool changed = false;
  g_recoloured.erase(object);
  for (std::size_t block = 0; block < 3; ++block)
    if (lost_colour(in + kBlocks + block * kBlock)) g_recoloured[object] = copy;
  for (std::size_t block = 0; block < 3; ++block) {
    std::uint8_t* code = copy.data() + kBlocks + block * kBlock;
    if (!missing_car(code)) continue;
    put32(code, kNoCode);
    put32(code + 4, kNoCode);
    changed = true;
  }
  if (!changed) {
    g_blanked.erase(object);
    return 0;
  }
  g_blanked[object] = {in, in + kCarParameter};
  std::memcpy(out, copy.data(), kCarParameter);
  return kCarParameter;
}
}  // namespace

void set_mod_cars(std::vector<ModCar> cars) { g_cars = std::move(cars); }

std::uint32_t garage_hook(std::uint32_t op, const void* collection, const std::uint8_t* in, std::uint32_t in_size,
                          const std::uint8_t* vacant, std::uint8_t* out) {
  if (op == 6) {
    if (in_size == 8 && missing_car(in)) std::snprintf(reinterpret_cast<char*>(out), 0x100, "a car of a missing mod");
    return 0;
  }
  if (op == 7) {
    const auto parked = g_parked.find(collection);
    return !g_cars.empty() || (parked != g_parked.end() && !parked->second.entries.empty());
  }
  if (op >= 3) return in_size == kCarParameter ? parameter_hook(op, collection, in, out) : 0;
  std::vector<std::uint8_t> blob;
  bool changed = false;
  if (op == 0) {
    ParkedCars& parked = g_parked[collection];
    changed = garage_load({in, in_size}, g_cars, &parked, &blob);
    // The game reads the blob twice, once for its size: said the second time.
    if (out != nullptr && !parked.entries.empty())
      std::fprintf(stderr, "[mods] garage: %zu saved entries of cars whose mod is not there are kept aside\n",
                   parked.entries.size());
  } else if (op == 1) {
    changed = garage_save({in, in_size}, g_cars, g_parked[collection], {vacant, kCarParameter}, &blob);
  } else {
    g_parked.erase(collection);
  }
  if (!changed) return 0;
  if (out != nullptr) std::memcpy(out, blob.data(), blob.size());
  return static_cast<std::uint32_t>(blob.size());
}

}  // namespace gt::mod
