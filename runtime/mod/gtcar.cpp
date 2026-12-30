#include "mod/gtcar.hpp"

#include <array>
#include <bit>
#include <cmath>
#include <cstring>

#include <zlib.h>

namespace gt::car {
namespace {

static_assert(std::endian::native == std::endian::little, "the records are used as they lie in the file");

constexpr std::size_t kHeader = 32, kEntry = 24;
constexpr char kCarMagic[9] = "gtcar\0\0\0", kDesignMagic[9] = "gtpaint\0";

struct Section {
  char name[5];
  std::size_t size, least, most;
};
constexpr std::array<Section, 9> kCarSections{{{"PART", sizeof(Part), 5, kMaxParts},
                                               {"MESH", sizeof(Mesh), 5, kMaxMeshes},
                                               {"MATL", sizeof(Material), 1, kMaxMaterials},
                                               {"PICT", sizeof(Picture), 0, kMaxPictures},
                                               {"COLR", sizeof(Colour), 1, kMaxColours},
                                               {"EYE ", sizeof(Eye), 0, 1},
                                               {"VERT", sizeof(Vertex), 1, kMaxVertices},
                                               {"INDX", 4, 3, kMaxTriangles * 3},
                                               {"BLCK", sizeof(Block), 0, kMaxFileBytes / sizeof(Block)}}};
constexpr std::array<Section, 3> kDesignSections{{{"DSGN", 4, 1, kMaxMaterials},
                                                  {"PICT", sizeof(Picture), 1, kMaxPictures},
                                                  {"BLCK", sizeof(Block), 1, kMaxFileBytes / sizeof(Block)}}};

template <class T>
T number(std::span<const std::uint8_t> file, std::size_t at) noexcept {
  T value;
  std::memcpy(&value, file.data() + at, sizeof(T));
  return value;
}

bool zero(std::span<const std::uint8_t> bytes) noexcept {
  return std::all_of(bytes.begin(), bytes.end(), [](std::uint8_t b) { return b == 0; });
}

// The bytes of each section, once the header and the table are right.
template <std::size_t N>
const char* sections(std::span<const std::uint8_t> file, const char (&magic)[9], const std::array<Section, N>& wanted,
                     std::array<std::span<const std::uint8_t>, N>& found) noexcept {
  constexpr std::size_t kStart = kHeader + N * kEntry;
  if (reinterpret_cast<std::uintptr_t>(file.data()) % 4 != 0) return "the file does not lie at a multiple of 4 in memory";
  if (file.size() < 8 || std::memcmp(file.data(), magic, 8) != 0) return "this is no file of that kind";
  if (file.size() < kStart) return "the file is cut short";
  if (number<std::uint32_t>(file, 8) != 1) return "this version of its format is not known; is GT Beyond up to date?";
  if (file.size() > kMaxFileBytes) return "the file is too large";
  if (number<std::uint64_t>(file, 16) != file.size()) return "the file is cut short or has something added";
  if (number<std::uint32_t>(file, 12) != crc32(0, file.data() + 16, static_cast<uInt>(file.size() - 16)))
    return "the file is damaged: its checksum is wrong";
  if (number<std::uint32_t>(file, 24) != N || number<std::uint32_t>(file, 28) != 0) return "it has unknown sections";
  std::size_t end = kStart;
  for (std::size_t i = 0; i < N; ++i) {
    const Section& section = wanted[i];
    const std::size_t entry = kHeader + i * kEntry, count = number<std::uint32_t>(file, entry + 4);
    if (std::memcmp(file.data() + entry, section.name, 4) != 0) return "a section is not where it belongs";
    if (count < section.least || count > section.most) return "a section has too few or too many entries";
    const std::size_t before = end, from = (end + 15) & ~std::size_t{15}, size = count * section.size;
    if (number<std::uint64_t>(file, entry + 8) != from || number<std::uint64_t>(file, entry + 16) != size)
      return "a section is not where it belongs";
    end = from + size;  // cannot overflow: `count` was bounded, and `from` lies at most 15 behind the file's end
    if (end > file.size()) return "a section is longer than the file";
    if (!zero(file.subspan(before, from - before))) return "there is something between the sections";
    found[i] = file.subspan(from, size);
  }
  return end == file.size() ? nullptr : "there is something behind the last section";
}

template <class T>
std::span<const T> records(std::span<const std::uint8_t> bytes) noexcept {
  static_assert(alignof(T) <= 4);  // sections begin at multiples of 16, the file at one of 4
  return {reinterpret_cast<const T*>(bytes.data()), bytes.size() / sizeof(T)};
}

// False for what is no number, too.
bool within(std::span<const float> values, float least, float most) noexcept {
  for (const float v : values)
    if (!(v >= least && v <= most)) return false;
  return true;
}

bool unit(const float* v) noexcept {
  const float square = v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
  return square >= 0.9801f && square <= 1.0201f;
}

// 1 to 63 bytes of UTF-8 without control characters, then zeros.
bool name_ok(const char (&field)[64]) noexcept {
  const auto at = [&](std::size_t i) { return i < 64 ? static_cast<unsigned char>(field[i]) : 0u; };
  std::size_t i = 0;
  while (i < 64 && at(i) != 0) {
    const unsigned c = at(i);
    const std::size_t more = c < 0x80 ? 0 : c >= 0xc2 && c < 0xe0 ? 1 : c >= 0xe0 && c < 0xf0 ? 2 : c >= 0xf0 && c < 0xf5 ? 3 : 4;
    if (more == 4 || c < 0x20 || c == 0x7f) return false;
    for (std::size_t k = 1; k <= more; ++k)
      if ((at(i + k) & 0xc0u) != 0x80u) return false;
    const unsigned second = at(i + 1);
    if ((c == 0xc2 && second < 0xa0) || (c == 0xe0 && second < 0xa0) || (c == 0xed && second > 0x9f) ||
        (c == 0xf0 && second < 0x90) || (c == 0xf4 && second > 0x8f))
      return false;
    i += more + 1;
  }
  return i > 0 && i < 64 && std::all_of(field + i, field + 64, [](char c) { return c == 0; });
}

const char* check_pictures(std::span<const Picture> pictures, std::size_t blocks) noexcept {
  std::size_t next = 0;
  for (const Picture& p : pictures) {
    if (p.format > PictureFormat::Pair) return "a picture has an unknown format";
    if (p.width < 1 || p.width > kMaxPictureSide || p.height < 1 || p.height > kMaxPictureSide)
      return "a picture is too large";
    std::uint32_t sizes = 0, count = 0;
    for (std::uint32_t side = std::max(p.width, p.height); side >> sizes != 0; ++sizes)
      count += (std::max(p.width >> sizes, 1u) + 3) / 4 * ((std::max(p.height >> sizes, 1u) + 3) / 4);
    if (p.sizes != sizes || p.blocks != count) return "a picture does not have all its smaller sizes";
    if (p.first_block != next || count > blocks - next) return "a picture does not begin where the one before ends";
    next += count;
  }
  return next == blocks ? nullptr : "there is picture data that belongs to no picture";
}

const char* check_parts(const Car& car) noexcept {
  std::uint32_t kinds[16] = {};
  std::size_t next = 0;
  for (const Part& part : car.parts) {
    if (part.kind > PartKind::EngineSpeedNeedle) return "a part is of an unknown kind";
    ++kinds[static_cast<std::uint32_t>(part.kind)];
    if (part.levels < 1 || part.levels > (part.kind >= PartKind::Interior ? 1 : kMaxLevels))
      return "a part has the wrong number of levels of detail";
    if (part.first_mesh != next) return "a part does not begin where the one before ends";
    for (std::uint32_t level = 0; level < kMaxLevels; ++level) {
      const std::size_t count = part.meshes[level];
      if ((count > 0) != (level < part.levels) || count > car.meshes.size() - next)
        return "a level of detail has a wrong number of meshes";
      next += count;
    }
    if (!within(part.pivot, -kMaxReach, kMaxReach)) return "a pivot is no number or too far away";
    if (part.kind >= PartKind::SteeringWheel) {
      if (!unit(part.axis) || !within(part.angles, -100.0f, 100.0f) || !within(part.values, -100'000.0f, 100'000.0f) ||
          !(part.values[0] < part.values[1]))
        return "the steering wheel or a needle has no usable axis, angles or values";
    } else if (!zero({reinterpret_cast<const std::uint8_t*>(part.axis), sizeof(Part) - offsetof(Part, axis)})) {
      return "a part turns that is no steering wheel and no needle";
    }
  }
  if (next != car.meshes.size()) return "there are meshes that belong to no part";
  if (kinds[0] == 0) return "the car has no body";
  if (kinds[1] != 1 || kinds[2] != 1 || kinds[3] != 1 || kinds[4] != 1) return "the car needs one of each of the four wheels";
  return kinds[13] <= 1 && kinds[14] <= 1 && kinds[15] <= 1 ? nullptr : "the car has more than one steering wheel or needle of one kind";
}

const char* check_meshes(const Car& car) noexcept {
  std::size_t vertex = 0, index = 0;
  for (const Mesh& mesh : car.meshes) {
    if (mesh.material >= car.materials.size()) return "a mesh has a material that is not there";
    if (mesh.first_vertex != vertex || mesh.first_index != index) return "a mesh does not begin where the one before ends";
    if (mesh.vertices == 0 || mesh.vertices > car.vertices.size() - vertex) return "a mesh has a wrong number of vertices";
    if (mesh.indices == 0 || mesh.indices % 3 != 0 || mesh.indices > car.indices.size() - index)
      return "a mesh has a wrong number of corners";
    std::uint32_t largest = 0;
    for (const std::uint32_t i : car.indices.subspan(index, mesh.indices)) largest = std::max(largest, i);
    if (largest >= mesh.vertices) return "a triangle has a vertex that is not there";
    vertex += mesh.vertices;
    index += mesh.indices;
  }
  if (vertex != car.vertices.size() || index != car.indices.size()) return "there are vertices or triangles that belong to no mesh";
  for (const Vertex& v : car.vertices)
    if (!within(v.position, -kMaxReach, kMaxReach) || !unit(v.normal) || !unit(v.tangent) ||
        !(std::fabs(v.tangent[3]) == 1.0f) || !within(v.uv, -10'000.0f, 10'000.0f))
      return "a vertex has numbers that cannot be";
  return nullptr;
}

const char* check_materials(const Car& car) noexcept {
  const auto picture = [&](std::uint32_t n, PictureFormat format) {
    return n == kNone || (n < car.pictures.size() && car.pictures[n].format == format);
  };
  for (const Material& m : car.materials) {
    if (m.kind > MaterialKind::Light || m.flags > 7) return "a material is of an unknown kind";
    if (m.cut_out() && m.kind == MaterialKind::Glass) return "glass cannot be cut out";
    if (!within(m.colour, 0.0f, 1.0f) || !within(m.glow, 0.0f, 100.0f) || !within({&m.roughness, 1}, 0.0f, 1.0f) ||
        !within({&m.metal, 1}, 0.0f, 1.0f))
      return "a material has numbers that cannot be";
    if (!picture(m.colour_picture, PictureFormat::Colour) || !picture(m.normal_picture, PictureFormat::Pair) ||
        !picture(m.surface_picture, PictureFormat::Pair))
      return "a material has a picture that is not there or not of the right format";
  }
  for (const Colour& c : car.colours) {
    if (!name_ok(c.name_field)) return "a colour has no usable name";
    if (!within(c.paint, 0.0f, 1.0f) || !within({&c.metallic, 1}, 0.0f, 1.0f) || !within(c.pearl, 0.0f, 1.0f) ||
        !within({&c.pearl_strength, 1}, 0.0f, 1.0f) || c.design > 1)
      return "a colour has numbers that cannot be";
  }
  for (const Eye& eye : car.eye)
    if (!within(eye.position, -kMaxReach, kMaxReach) || !unit(eye.direction) || !within({&eye.direction[1], 1}, -0.99f, 0.99f))
      return "the driver's eye has no usable place or direction";
  return nullptr;
}

}  // namespace

const char* read(std::span<const std::uint8_t> file, Car& out) noexcept {
  std::array<std::span<const std::uint8_t>, 9> found;
  if (const char* why = sections(file, kCarMagic, kCarSections, found)) return why;
  const Car car{records<Part>(found[0]),   records<Mesh>(found[1]),   records<Material>(found[2]),
                records<Picture>(found[3]), records<Colour>(found[4]), records<Eye>(found[5]),
                records<Vertex>(found[6]), records<std::uint32_t>(found[7]), records<Block>(found[8])};
  if (const char* why = check_parts(car)) return why;
  if (const char* why = check_meshes(car)) return why;
  if (const char* why = check_materials(car)) return why;
  if (const char* why = check_pictures(car.pictures, car.blocks.size())) return why;
  out = car;
  return nullptr;
}

const char* read(std::span<const std::uint8_t> file, Design& out) noexcept {
  std::array<std::span<const std::uint8_t>, 3> found;
  if (const char* why = sections(file, kDesignMagic, kDesignSections, found)) return why;
  const Design design{records<std::uint32_t>(found[0]), records<Picture>(found[1]), records<Block>(found[2])};
  if (design.materials.size() != design.pictures.size() && design.pictures.size() != 1) return "each of its materials needs one picture, or all together one";
  for (std::size_t i = 0; i < design.materials.size(); ++i)
    if (design.materials[i] >= kMaxMaterials || (i > 0 && design.materials[i] <= design.materials[i - 1]))
      return "its materials are not in rising order";
  for (const Picture& picture : design.pictures)
    if (picture.format != PictureFormat::Colour) return "one of its pictures is no colour picture";
  if (const char* why = check_pictures(design.pictures, design.blocks.size())) return why;
  out = design;
  return nullptr;
}

}  // namespace gt::car
