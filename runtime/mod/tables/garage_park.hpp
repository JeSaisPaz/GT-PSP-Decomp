// Cars of mods in the player's save (gtts:data addCar).
//
// The saved MCarCollection stays in the layout of a game without mods: records and lists of the game's own cars only.
// Everything about a car a mod added is appended behind it, named by the car's label and the mod that added it, never
// by its number. On load it is put back into the live collection when that mod's car is there, and kept aside and
// written back as it was when it is not: the game never sees such a car, so it cannot show, sell or overwrite it.
//
// Layout of the blob the game reads (rewrite/garage/car_collection_serialize_full.c): header 0x30, records 0x22 each
// (indexed by the car's position in GENERIC_CAR.idi), 100 recent and 100 newly gained cars of 4 bytes, 30 favourite
// car parameters of 0x4c0 bytes (the used ones first), then ours: "GTTC", u32 version, u32 bytes that follow,
// entries of {u8 kind, u32 bytes, label '\0', mod '\0', data}.
#pragma once

#include <cstddef>
#include <cstdint>
#include <span>
#include <string>
#include <vector>

namespace gt::mod {

struct ModCar {
  std::string label;      // the car's id
  std::string mod;        // the mod that added it
  std::uint32_t key = 0;  // its row in GENERIC_CAR, the number the game knows it by
  std::uint32_t index = 0;  // its position in GENERIC_CAR.idi
  std::uint32_t colours = 32;  // how many it has: what is kept of a colour past them shows as of the first
};

// Entries whose car is not there, as they were in the save.
struct ParkedCars {
  struct Entry {
    std::uint8_t kind = 0;
    std::vector<std::uint8_t> payload;
  };
  std::vector<Entry> entries;
  // What was shown as of a car's first colour because the car no longer has the one kept: saving writes that one back.
  struct Recoloured {
    std::uint32_t key = 0;
    std::uint8_t where = 0, colour = 0, count = 0, first = 0;  // count and first: of the two colour bytes of a record
  };
  std::vector<Recoloured> recoloured;
};

inline constexpr std::size_t kGarageHeader = 0x30, kGarageRecord = 0x22, kGarageList = 100, kGarageFavourites = 30,
                             kCarParameter = 0x4c0;

// The saved blob as the collection is to read it. False (and nothing written) when there is nothing to do: no car of
// a mod is there or saved. `parked` receives what stays aside.
bool garage_load(std::span<const std::uint8_t> saved, std::span<const ModCar> cars, ParkedCars* parked,
                 std::vector<std::uint8_t>* live);

// The serialized live collection as it is to be saved. `vacant` is an empty favourite as the game writes it.
// False when the blob is to be saved as it is.
bool garage_save(std::span<const std::uint8_t> live, std::span<const ModCar> cars, const ParkedCars& parked,
                 std::span<const std::uint8_t> vacant, std::vector<std::uint8_t>* saved);

// A copy of the appended part, to be kept beside the save: a build from before mods' cars drops it when it saves.
// It holds the game's own cars the garage had then. "" when there is nothing appended.
std::string garage_copy(std::span<const std::uint8_t> saved);
// `saved` with the copy appended, when `saved` has nothing appended and still has every car the copy was made with:
// the same career, saved since by such a build. Not another career, nor an older save put back.
bool garage_restore(std::span<const std::uint8_t> saved, const std::string& copy, std::vector<std::uint8_t>* out);

// The game's side (rewrite/garage/car_collection_read_binary.c, car_collection_serialize_to_binary.c): the cars of
// the mods of this run, and what is aside of each collection.
void set_mod_cars(std::vector<ModCar> cars);
// op 0: `in` is the saved blob. op 1: `in` is the serialized live collection. Returns the size of the blob to use
// instead, written to `out` when it is not null, or 0 to use `in` as it is. op 2: the collection is a new one.
// op 3 and 4: the same for one car parameter of kCarParameter bytes, on load and on save, `collection` being the
// object (rewrite/gen_sg2_b2/gen_sg2_b2_000544a0.c, gen_sg2_b2_00054298.c).
// op 5: non-zero when the car parameter drives a car of a mod that is not there (a replay's driver,
// rewrite/gen_front_08/gen_front_08_0008c2ec.c).
// op 6: `in` is a car code; a car of a mod that is not there is named in `out`, 0x100 bytes
// (rewrite/specdb/mspecdb_get_car_name.c, mspecdb_get_car_color_name.c, rewrite/adhoc/mspecdb_get_car_short_name.c).
// op 7: non-zero when op 1 may have something to add: a mod's car is in this run or aside of this collection.
std::uint32_t garage_hook(std::uint32_t op, const void* collection, const std::uint8_t* in, std::uint32_t in_size,
                          const std::uint8_t* vacant, std::uint8_t* out);

}  // namespace gt::mod
