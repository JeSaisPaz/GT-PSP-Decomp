#include "mod/script_values.hpp"

#include <algorithm>
#include <bit>
#include <vector>

namespace gt::pc {
namespace {

using gt::mod::Value;

constexpr std::uint32_t kFloatVtbl = at(0x004b7f20u), kBoolVtbl = at(0x004b8c00u), kUIntVtbl = at(0x004b9fd0u),
                        kLongVtbl = at(0x004b4688u), kArrayVtbl = at(0x004b3108u), kMapVtbl = at(0x004b4798u),
                        kDoubleVtbl = at(0x004cf300u);
constexpr std::uint32_t kNewInt = at(0x00281b1cu), kNewBool = at(0x00293a6cu), kStdString = at(0x00381eb8u),
                        kNewString = at(0x002692d4u), kNewArray = at(0x00294a70u), kNewMap = at(0x0027d3f4u),
                        kAssign = at(0x00257ad8u), kRelease = at(0x002579ecu), kAtomicAdd = at(0x0035c804u),
                        kFreeString = at(0x0038142cu), kAlloc = at(0x00257c20u), kFree = at(0x00257c54u);
constexpr std::uint32_t kRunningThread = at(0x00258b28u);  // answers where the script thread that runs is kept
constexpr std::uint32_t kCallVtbl = at(0x004cf6c0u);       // of the calls on a script thread's control stack
constexpr std::uint32_t kEmptyString = at(0x00570fd0u);  // the static block of every empty std::string
constexpr std::size_t kArraySet = 0x88, kMapInsert = 0xa0;  // vtable entries: (array, index, holder), (map, key, value holders)

constexpr int kMaxDepth = 32;
constexpr std::uint32_t kMaxValues = 20000, kMaxText = 1u << 20;  // of one call, all texts together

constexpr std::size_t kMaxArgs = 32;

struct Reader {
  Engine& e;
  std::uint32_t values = 0, text = 0;

  bool read(std::uint32_t object, Value& out, int depth) {
    if (object == 0) return true;
    if (++values > kMaxValues || depth > kMaxDepth) return false;
    const std::uint32_t kind = e.load32(object);
    if (kind == kStringVtbl) {
      auto s = string_arg(e, object, kMaxText - text);
      if (!s) return false;
      text += static_cast<std::uint32_t>(s->size());
      out = std::move(*s);
    } else if (kind == kIntVtbl) {
      out = static_cast<std::int32_t>(e.load32(object + 0x14));
    } else if (kind == kFloatVtbl) {
      out = std::bit_cast<float>(e.load32(object + 0x14));
    } else if (kind == kDoubleVtbl) {  // a number with a point in a mod's own script
      const std::uint64_t bits = e.load32(object + 0x18) | static_cast<std::uint64_t>(e.load32(object + 0x1c)) << 32;
      out = static_cast<float>(std::bit_cast<double>(bits));
    } else if (kind == kBoolVtbl) {
      out = (e.load32(object + 0x14) & 0xffu) != 0;
    } else if (kind == kUIntVtbl) {
      const std::uint32_t value = e.load32(object + 0x14);
      if (value > 0x7fffffffu) return false;
      out = static_cast<std::int32_t>(value);
    } else if (kind == kLongVtbl) {
      const auto low = static_cast<std::int32_t>(e.load32(object + 0x18));
      if (static_cast<std::int32_t>(e.load32(object + 0x1c)) != low >> 31) return false;
      out = low;
    } else if (kind == kArrayVtbl) {
      Value::List list;
      const std::uint32_t begin = e.load32(object + 0x14), end = e.load32(object + 0x18);
      for (std::uint32_t p = begin; p != end; p += 4) {
        Value item;
        if (++values > kMaxValues || !read(e.load32(p), item, depth + 1)) return false;
        list.push_back(std::move(item));
      }
      out = std::move(list);
    } else if (kind == kMapVtbl) {
      return map(object, out, depth);
    } else {
      out = gt::mod::GameObject{object};
    }
    return true;
  }

  // A std::map: the node at +0x18 is its end; nodes hold parent, left, right at 4, 8, 12, key and value at 16, 20.
  bool map(std::uint32_t object, Value& out, int depth) {
    Value::Map map;
    const std::uint32_t end = object + 0x18;
    std::uint32_t node = e.load32(end + 8);
    for (std::uint32_t left = e.load32(end + 16); left > 0 && node != end; --left) {
      Value key, value;
      if (!read(e.load32(node + 16), key, depth + 1) || !read(e.load32(node + 20), value, depth + 1)) return false;
      if (const std::int32_t* number = key.integer()) key = std::to_string(*number);
      if (key.text() == nullptr) return false;
      map.emplace_back(*key.text(), std::move(value));
      if (std::uint32_t next = e.load32(node + 12); next != 0) {
        while (const std::uint32_t further = e.load32(next + 8)) next = further;
        node = next;
      } else {
        std::uint32_t above = e.load32(node + 4);
        while (node == e.load32(above + 12)) {
          node = above;
          above = e.load32(node + 4);
        }
        if (e.load32(node + 12) != above) node = above;  // the last node of a map whose root is it
      }
    }
    out = std::move(map);
    return true;
  }
};

struct Writer {
  Engine& e;
  std::uint32_t text = e.scratch(4), tmp = e.scratch(16);
  std::uint32_t buffer = 0;
  static constexpr std::size_t kBuffer = 512;
  std::vector<std::uint32_t> holders{};  // two by depth: scratch memory is not given back before the native ends

  std::uint32_t holder(std::size_t i) {
    while (holders.size() <= i) holders.push_back(e.scratch(4));
    const std::uint32_t none = 0;
    e.write(holders[i], &none, 4);
    return holders[i];
  }

  // Makes the object of `value` in the empty holder `slot`.
  void make(std::uint32_t slot, const Value& value, std::size_t depth) {
    if (const bool* b = value.boolean()) {
      e.call(kNewBool, slot, *b);
    } else if (const std::int32_t* i = value.integer()) {
      e.call(kNewInt, slot, static_cast<std::uint32_t>(*i));
    } else if (const float* f = std::get_if<float>(&value.v)) {
      // The game's own constructor takes the number in a float register; its object is an int's with another vtable.
      e.call(kNewInt, slot, std::bit_cast<std::uint32_t>(*f));
      if (const std::uint32_t object = e.load32(slot)) e.write(object, &kFloatVtbl, 4);
    } else if (const std::string* s = value.text()) {
      make_text(slot, *s);
    } else if (const Value::List* list = value.list()) {
      e.call(kNewArray, slot);
      const std::uint32_t array = e.load32(slot);
      if (array == 0) return;
      const std::uint32_t set = e.load32(e.load32(array) + kArraySet);
      for (std::uint32_t i = 0; i < list->size(); ++i) {
        const std::uint32_t item = holder(2 * depth);
        make(item, (*list)[i], depth + 1);
        e.call(set, array, i, item);
        e.call(kRelease, item);
      }
      // set() grows the array to a power of two: cut the empty places after the last entry.
      const std::uint32_t end = e.load32(array + 0x14) + 4 * static_cast<std::uint32_t>(list->size());
      for (std::uint32_t p = end; p < e.load32(array + 0x18); p += 4) e.call(kRelease, p);
      e.write(array + 0x18, &end, 4);
    } else if (const Value::Map* map = value.map()) {
      e.call(kNewMap, slot);
      const std::uint32_t object = e.load32(slot);
      if (object == 0) return;
      const std::uint32_t insert = e.load32(e.load32(object) + kMapInsert);
      for (const auto& [name, field] : *map) {
        const std::uint32_t key = holder(2 * depth), item = holder(2 * depth + 1);
        make_text(key, name);
        make(item, field, depth + 1);
        e.call(insert, object, key, item);
        e.call(kRelease, item);
        e.call(kRelease, key);
      }
    } else if (const gt::mod::GameObject* object = value.object()) {
      e.call(kAssign, slot, object->address);
    }
  }

  void make_text(std::uint32_t slot, const std::string& s) {
    const auto size = static_cast<std::uint32_t>(s.size()) + 1;
    std::uint32_t from = 0;
    if (size > kBuffer) {
      from = e.call(kAlloc, size, 4);
    } else {
      if (buffer == 0) buffer = e.scratch(kBuffer);
      from = buffer;
    }
    e.write(from, s.c_str(), size);
    e.call(kStdString, text, from, tmp);
    if (size > kBuffer) e.call(kFree, from, size, 4);
    e.call(kNewString, slot, text);
    // Drop the temporary std::string as the game does (ELF 0x223860): the count sits before the
    // text, and the last owner frees the block.
    const std::uint32_t data = e.load32(text);
    if (data - 12 != kEmptyString && static_cast<std::int32_t>(e.call(kAtomicAdd, data - 4, 0xffffffffu)) <= 0)
      e.call(kFreeString, data - 12, tmp);
  }
};

// Writes a value into the objects of an earlier one like it.
struct Rewriter {
  Engine& e;
  Writer writer{e};

  // False when `object` cannot take `value`: it is of another shape, or a script holds it.
  bool fits(std::uint32_t object, Value& value, std::size_t depth) {
    if (object == 0) return value.nil();
    const std::uint32_t kind = e.load32(object);
    const bool ours = e.load32(object + 4) == 1;  // its count of holders
    const auto word = [&](std::uint32_t type, std::uint32_t bits) {
      if (kind != type) return false;
      if (e.load32(object + 0x14) == bits) return true;
      if (ours) e.write(object + 0x14, &bits, 4);
      return ours;
    };
    if (const float* f = std::get_if<float>(&value.v)) return word(kFloatVtbl, std::bit_cast<std::uint32_t>(*f));
    if (const std::int32_t* i = value.integer()) return word(kIntVtbl, static_cast<std::uint32_t>(*i));
    if (const bool* b = value.boolean()) return kind == kBoolVtbl && ((e.load32(object + 0x14) & 0xffu) != 0) == *b;
    if (const std::string* s = value.text()) return is(object, *s);
    if (!ours) return false;
    if (auto* list = std::get_if<Value::List>(&value.v)) {
      const std::uint32_t begin = e.load32(object + 0x14);
      if (kind != kArrayVtbl || e.load32(object + 0x18) - begin != 4 * list->size()) return false;
      for (std::uint32_t i = 0; i < list->size(); ++i) put(begin + 4 * i, (*list)[i], depth);
      return true;
    }
    auto* map = std::get_if<Value::Map>(&value.v);
    if (map == nullptr || kind != kMapVtbl || e.load32(object + 0x28) != map->size()) return false;
    std::sort(map->begin(), map->end(), [](const auto& a, const auto& b) { return a.first < b.first; });
    const std::uint32_t end = object + 0x18;  // as Reader::map goes through one
    std::uint32_t node = e.load32(end + 8);
    for (auto& [name, field] : *map) {
      if (node == end || !is(e.load32(node + 16), name)) return false;
      put(node + 20, field, depth);
      if (std::uint32_t next = e.load32(node + 12); next != 0) {
        while (const std::uint32_t further = e.load32(next + 8)) next = further;
        node = next;
      } else {
        std::uint32_t above = e.load32(node + 4);
        while (node == e.load32(above + 12)) {
          node = above;
          above = e.load32(node + 4);
        }
        if (e.load32(node + 12) != above) node = above;
      }
    }
    return true;
  }

  void put(std::uint32_t slot, Value& value, std::size_t depth) {
    if (fits(e.load32(slot), value, depth + 1)) return;
    const std::uint32_t made = writer.holder(2 * depth);
    writer.make(made, value, depth + 1);
    e.call(kAssign, slot, e.load32(made));
    e.call(kRelease, made);
  }

  bool is(std::uint32_t object, const std::string& text) {
    if (object == 0 || e.load32(object) != kStringVtbl) return false;
    const std::uint32_t data = e.load32(object + 0x14);
    if (data == 0 || e.load32(data - 12) != text.size()) return false;
    char have[64];
    if (text.size() > sizeof have) return false;
    e.read(data, have, text.size());
    return text.compare(0, text.size(), have, text.size()) == 0;
  }
};

}  // namespace

std::optional<std::string> string_arg(Engine& e, std::uint32_t object, std::uint32_t max) {
  if (!object || e.load32(object) != kStringVtbl) return std::nullopt;
  const std::uint32_t data = e.load32(object + 0x14);
  if (!data) return std::nullopt;
  const std::uint32_t length = e.load32(data - 12);  // std::string's header
  if (length > max) return std::nullopt;
  std::string s(length, '\0');
  e.read(data, s.data(), length);
  return s;
}

int running_mod(Engine& e) {
  const std::uint32_t kept = e.call(kRunningThread, 0);
  // A thread that waits for this one started it (+0x1c).
  for (std::uint32_t thread = kept != 0 ? e.load32(kept) : 0; thread != 0; thread = e.load32(thread + 0x1c)) {
    const std::uint32_t first = e.load32(thread + 0x24);
    std::uint32_t code = e.load32(thread + 0x34);  // of the function that runs; each call keeps its caller's
    for (std::uint32_t entry = e.load32(thread + 0x28);;) {
      const std::uint32_t inst = code != 0 ? e.load32(code + 0x30) : 0;
      if (const std::uint32_t source = inst != 0 ? e.load32(inst + 0x28) : 0; source != 0) {
        char mark[2] = {};
        e.read(source, mark, 1);
        if (mark[0] == 1) {
          e.read(source + 1, mark + 1, 1);
          const int mod = mark[1] - gt::mod::kFirstMark;
          return mod >= 0 && mod < gt::mod::kMaxMods ? mod : -1;
        }
      }
      for (code = 0; code == 0 && entry != first;) {
        entry -= 4;
        const std::uint32_t call = e.load32(entry);
        if (e.load32(call) == kCallVtbl) code = e.load32(call + 8);
      }
      if (code == 0) break;
    }
  }
  return -1;
}

Value::List read_args(Engine& e, std::uint32_t array) {
  Value::List out;
  if (array == 0 || e.load32(array) != kArrayVtbl) return out;
  const std::uint32_t begin = e.load32(array + 0x14), end = e.load32(array + 0x18);
  for (std::uint32_t p = begin; p != end && out.size() < kMaxArgs; p += 4) {
    const std::uint32_t object = e.load32(p);
    if (!Reader{e}.read(object, out.emplace_back(), 0)) out.back() = gt::mod::GameObject{object};
  }
  return out;
}

void give_value(Engine& e, std::uint32_t out, const Value& value) {
  if (value.nil()) return;
  Writer writer{e};
  const std::uint32_t slot = e.scratch(4), none = 0;
  e.write(slot, &none, 4);
  writer.make(slot, value, 0);
  e.call(kAssign, out, e.load32(slot));
  e.call(kRelease, slot);
}

void give_again(Engine& e, std::uint32_t out, Value value, gt::mod::KeptAnswer& kept) {
  Rewriter rewriter{e};
  for (const std::uint32_t object : kept.objects)
    if (object != 0 && rewriter.fits(object, value, 0)) return void(e.call(kAssign, out, object));
  give_value(e, out, value);
  std::uint32_t& last = kept.objects[kept.next++ % std::size(kept.objects)];
  const std::uint32_t slot = e.scratch(4);
  e.write(slot, &last, 4);
  last = e.load32(out);
  e.call(kAssign, slot, last);  // counts us among its holders, and drops the one before
}

}  // namespace gt::pc
