// The reader of gt.track.v1 with the files of the Rust writer (tests/data/ring.gttrack, from
// rust/gttrack/examples/ring.rs).
//   gttrack_tests                    the test: known values, damaged files, 2,000 damaged with their hashes put right
//   gttrack_tests fuzz COUNT SEED    more of those; build with -fsanitize=address,undefined
//   gttrack_tests answer             for rust/gttrack/tests/reader.rs: paths on stdin; a line for each: "no", or a sum
//                                    over all that the reader gives
//   gttrack_tests check PATH         one file: "ok" and the most memory the program held, in KiB (Linux)
//   gttrack_tests limits             the limits, for the same test
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <iterator>
#include <random>
#include <string>
#include <string_view>
#include <vector>

#include "mod/gttrack.hpp"
#include "mod/sha256.hpp"

#ifdef _WIN32
#include <process.h>
#else
#include <unistd.h>
#endif

namespace {

using Bytes = std::vector<std::uint8_t>;
using namespace gt::track;

int failures = 0;

void expect(bool holds, std::string_view what) {
  if (!holds) std::fprintf(stderr, "FAILED: %.*s\n", static_cast<int>(what.size()), what.data()), ++failures;
}

struct Sum {
  std::uint64_t value = 0xcbf29ce484222325u;
  void add(std::uint32_t word) { value = (value ^ word) * 0x100000001b3u; }
  void add(float f) {
    std::uint32_t word;
    std::memcpy(&word, &f, 4);
    add(word);
  }
  template <std::size_t N>
  void add(const float (&values)[N]) {
    for (const float f : values) add(f);
  }
};

std::uint64_t sum_of(const File& file) {
  const Table& t = file.table();
  Sum sum;
  const auto n = [&](std::size_t count) { sum.add(static_cast<std::uint32_t>(count)); };
  const auto first = [&](Section section, Data data) {
    std::uint8_t bytes[4] = {};
    expect(file.read(section, data.offset, bytes), "the data is in its section");
    std::uint32_t word;
    std::memcpy(&word, bytes, 4);
    sum.add(word);
  };
  const std::size_t country = t.facts->country[0] != 0 ? 2 : 0;
  n(country);
  for (std::size_t i = 0; i < country; ++i) n(static_cast<unsigned char>(t.facts->country[i]));
  n(static_cast<std::size_t>(t.facts->ground)), sum.add(t.facts->reverse);
  for (const Name& name : t.names) {
    sum.add(name.owner), n(static_cast<unsigned char>(name.language[0])), n(static_cast<unsigned char>(name.language[1]));
    for (const char* c = name.text; *c != 0; ++c) n(static_cast<unsigned char>(*c));
  }
  for (const Point& p : t.points) sum.add(p.at);
  for (const Triangle& triangle : t.triangles) {
    for (const std::uint32_t corner : triangle.corners) sum.add(corner);
    n(static_cast<std::size_t>(triangle.surface));
  }
  std::size_t wall_point = 0;
  for (const Wall& wall : t.walls) {
    sum.add(wall.closed), sum.add(wall.points);
    for (std::uint32_t i = 0; i < wall.points; ++i) sum.add(t.wall_points[wall_point++].at);
  }
  const Start& start = *t.start;
  sum.add(start.line.left), sum.add(start.line.right), sum.add(start.has_finish);
  if (start.has_finish != 0) sum.add(start.finish.left), sum.add(start.finish.right);
  for (const Pose& place : start.grid) sum.add(place.at), sum.add(place.ahead);
  for (const Point& p : t.pit) sum.add(p.at);
  sum.add(t.course->open), sum.add(t.course->length);
  for (const Cross& c : t.across) sum.add(c.at), sum.add(c.left), sum.add(c.middle), sum.add(c.right);
  std::size_t fixed = 0, solved = 0;
  for (const Line& line : t.lines) {
    sum.add(line.fixed);
    for (std::uint32_t i = 0; i < line.fixed; ++i, ++fixed) sum.add(t.fixed[fixed].at), sum.add(t.fixed[fixed].side);
    sum.add(line.solved);
    for (std::uint32_t i = 0; i < line.solved; ++i, ++solved) {
      const LinePoint& p = t.solved[solved];
      sum.add(p.at), sum.add(p.place), sum.add(p.radius), sum.add(p.speed);
    }
  }
  for (const Camera& c : t.cameras)
    sum.add(c.at), sum.add(c.along), sum.add(c.target), sum.add(c.fov), sum.add(c.from), sum.add(c.to);
  std::size_t mesh = 0;
  for (const Model& model : t.models) {
    sum.add(model.levels);
    for (std::uint32_t level = 0; level < model.levels; ++level) {
      sum.add(model.until[level]), sum.add(model.meshes[level]);
      for (std::uint32_t i = 0; i < model.meshes[level]; ++i, ++mesh) {
        const Mesh& m = t.meshes[mesh];
        sum.add(m.material), sum.add(m.vertices), sum.add(m.indices);
        first(Section::Vertices, file.vertices(mesh));
        first(Section::Indices, file.indices(mesh));
      }
    }
  }
  for (const Placed& p : t.placed) {
    sum.add(p.model);
    for (const auto& row : p.matrix) sum.add(row);
    sum.add(p.tint);
  }
  for (std::size_t i = 0; i < t.pictures.size(); ++i) {
    n(static_cast<std::size_t>(t.pictures[i].format)), sum.add(t.pictures[i].width), sum.add(t.pictures[i].height);
    first(Section::Blocks, file.picture(i));
  }
  for (const Material& m : t.materials) {
    sum.add(m.tint), sum.add(m.roughness), sum.add(m.metal), sum.add(m.bump), sum.add(m.glow), sum.add(m.specular);
    n(m.cut_out() + 2 * m.two_sided() + 4 * m.leaf() + 8 * m.glow_by_colour());
    sum.add(m.colour_picture), sum.add(m.normal_picture), sum.add(m.surface_picture), sum.add(m.glow_picture);
  }
  for (const Lamp& l : t.lamps)
    sum.add(l.at), sum.add(l.direction), sum.add(l.colour), sum.add(l.strength), sum.add(l.cone), sum.add(l.reach);
  for (std::size_t i = 0; i < t.times.size(); ++i) {
    const Time& time = t.times[i];
    sum.add(time.width), sum.add(time.height), sum.add(time.turn), sum.add(time.exposure), sum.add(time.lamps_on);
    first(Section::Skies, file.sky(i));
  }
  for (std::size_t i = 0; i < t.shown.size(); ++i) {
    sum.add(t.shown[i].width), sum.add(t.shown[i].height);
    first(Section::Flat, file.shown(i));
  }
  for (const auto& key : {file.road_key(), file.key()})
    for (const std::uint8_t byte : key) n(byte);
  return sum.value;
}

bool answer(const std::filesystem::path& path, std::uint64_t& sum) {
  std::string why;
  const auto file = File::open(path, why);
  if (file == nullptr || !file->check(why)) return false;
  sum = sum_of(*file);
  return true;
}

Bytes load(const std::filesystem::path& path) {
  std::ifstream in(path, std::ios::binary);
  return {std::istreambuf_iterator<char>(in), {}};
}

// One file of our own for the damaged ones.
struct Scratch {
  std::filesystem::path path;
  Scratch() {
#ifdef _WIN32
    const int process = _getpid();
#else
    const int process = getpid();
#endif
    path = std::filesystem::temp_directory_path() / ("gttrack_tests." + std::to_string(process));
  }
  ~Scratch() {
    std::error_code ignored;
    std::filesystem::remove(path, ignored);
  }
  bool good(const Bytes& file) const {
    std::ofstream(path, std::ios::binary).write(reinterpret_cast<const char*>(file.data()), static_cast<std::streamsize>(file.size()));
    std::uint64_t sum = 0;
    return answer(path, sum);
  }
};

constexpr std::size_t kTable = 56, kBody = 56 + kSections * sizeof(Entry);

std::uint64_t u64(const Bytes& file, std::size_t at) {
  std::uint64_t value;
  std::memcpy(&value, &file[at], 8);
  return value;
}

// Puts the file's size and every section's hash right, so that the rules behind them are reached.
void seal(Bytes& file) {
  if (file.size() < kBody) return;
  const std::uint64_t size = file.size();
  std::memcpy(&file[16], &size, 8);
  for (std::size_t i = 0; i < kSections; ++i) {
    const std::size_t at = kTable + i * sizeof(Entry);
    const std::uint64_t offset = u64(file, at + 8), bytes = u64(file, at + 16);
    if (offset > size || bytes > size - offset) continue;
    gt::mod::Sha256 hash;
    hash.update(file.data() + offset, static_cast<std::size_t>(bytes));
    const auto digest = hash.digest();
    std::memcpy(&file[at + 24], digest.data(), digest.size());
  }
}

// Damage that somebody meant: mostly in the records, sometimes in the table, the header or the large sections.
void damage(Bytes& file, std::mt19937& random) {
  const auto below = [&](std::size_t n) { return static_cast<std::size_t>(random() % n); };
  const std::size_t flat = static_cast<std::size_t>(u64(file, kTable + static_cast<std::size_t>(Section::Flat) * sizeof(Entry) + 8));
  constexpr std::uint32_t kLikely[] = {0,          1,          2,          3,          5,          16,         0xffffffff,
                                       0x7fffffff, 0x80000000, 0x7fc00000, 0x7f800000, 0xff800000, 0x3f800000, 0xbf800000,
                                       0x43fa0000, 0x49742400};
  for (std::size_t n = 1 + below(2); n > 0 && file.size() > kBody + 4; --n) {
    const std::size_t where = below(16);
    std::size_t from = kBody, to = std::min(flat, file.size());
    if (where == 0) from = 0, to = kTable;
    else if (where == 1) from = kTable, to = kBody;
    else if (where < 5 && flat < file.size()) from = flat, to = file.size();
    if (to <= from + 4) from = kBody, to = file.size();
    const std::size_t at = (from + below(to - from - 3)) & ~std::size_t{3};
    std::uint32_t old = 0, value = 0;
    std::memcpy(&old, &file[at], 4);
    switch (below(6)) {
      case 0: value = kLikely[below(std::size(kLikely))]; break;
      case 1: value = old + static_cast<std::uint32_t>(below(9)) - 4; break;
      case 2: value = old ^ 1u << below(32); break;
      case 3: std::memcpy(&value, &file[below(file.size() - 3) & ~std::size_t{3}], 4); break;
      case 4: value = old ^ static_cast<std::uint32_t>(random()) << 24; break;
      default:
        value = old;
        if (below(2) == 0) file.resize(std::max(at + 4, kBody + below(file.size() - kBody)));
        else file.insert(file.end(), 1 + below(64), 0);
    }
    std::memcpy(&file[at], &value, 4);
  }
  seal(file);
}

void fuzz(std::size_t count, unsigned seed) {
  const Bytes whole = load(GT_REPO_ROOT "/runtime/mod/tests/data/ring.gttrack");
  const Scratch scratch;
  std::mt19937 random(seed);
  std::size_t accepted = 0;
  for (std::size_t i = 0; i < count; ++i) {
    Bytes file = whole;
    damage(file, random);
    accepted += scratch.good(file);
  }
  std::printf("%zu damaged files, %zu of them good\n", count, accepted);
  expect(accepted > 0 && accepted < count, "damaged files are both good and bad");
}

void known_values() {
  std::string why;
  const auto file = File::open(GT_REPO_ROOT "/runtime/mod/tests/data/ring.gttrack", why);
  if (file == nullptr) return expect(false, why);
  expect(file->check(why), why);
  const Table& t = file->table();
  expect(t.facts->ground == Ground::Tarmac && t.facts->reverse == 1 && std::string_view(t.facts->country, 2) == "CH", "the facts");
  expect(t.names.size() == 6 && std::string_view(t.names[1].text) == "Anneau d'essai" && t.names[2].owner == 1, "the names");
  expect(t.points.size() == 128 && t.triangles.size() == 192 && t.triangles[5].surface == Surface::Grass, "the road");
  expect(t.walls.size() == 2 && t.walls[1].closed == 1 && t.wall_points.size() == 64 && t.wall_points[32].at[0] == 66.0f, "the walls");
  expect(t.start->line.left[0] == 88.0f && t.start->has_finish == 0 && t.pit.size() == 3, "the start");
  expect(t.course->open == 0 && std::fabs(t.course->length - 502.65f) < 0.01f && t.across.size() == 50, "the course");
  expect(t.lines.size() == 2 && t.fixed.size() == 4 && t.solved.size() == 100 && t.solved[0].radius == -80.0f &&
             std::isinf(t.solved[50].radius),
         "the racing lines");
  expect(t.cameras.size() == 3 && t.cameras[1].along == 1, "the cameras");
  expect(t.models.size() == 2 && t.models[0].levels == 2 && t.meshes.size() == 4 && t.models[0].low[0] == -5.0f &&
             t.models[0].high[1] == 3.0f,
         "the models");
  expect(t.pictures.size() == 2 && t.materials.size() == 2 && t.materials[1].cut_out() && t.materials[1].leaf() &&
             t.materials[0].normal_picture == 1 && t.materials[0].surface_picture == kNone,
         "the materials");
  expect(t.placed.size() == 3 && t.lamps.size() == 3 && t.lamps[0].at[1] == 10.0f, "placed and lamps");
  expect(t.times.size() == 2 && t.times[1].lamps_on == 1 && t.times[1].exposure == 4.0f, "the times of day");
  expect(t.shown.size() == 2 && t.shown[0].width == 16 && file->shown(1).offset == 1024 && file->shown(1).bytes == 256, "the pictures shown");

  expect(file->vertices(3).offset == 3 * 4 * sizeof(Vertex) && file->indices(1).offset == 24, "where the meshes lie");
  Vertex v;
  expect(file->read(Section::Vertices, 0, {reinterpret_cast<std::uint8_t*>(&v), sizeof v}) && v.position[0] == -5.0f &&
             v.position[1] == 2.0f && v.normal[1] == 32767,
         "the first vertex");
  std::uint8_t two[2];
  const std::uint64_t end = 16 * sizeof(Vertex);
  expect(file->read(Section::Vertices, end - 2, two) && !file->read(Section::Vertices, end - 1, two) &&
             !file->read(Section::Vertices, ~std::uint64_t{0}, two),
         "no byte past a section");
  expect(file->key() != file->road_key(), "two keys");
}

// Without its hashes put right, no damage at all is taken.
void broken_files() {
  std::mt19937 random(1);
  const Bytes whole = load(GT_REPO_ROOT "/runtime/mod/tests/data/ring.gttrack");
  const Scratch scratch;
  expect(scratch.good(whole), "the file is good");
  for (std::size_t from = 0; from < whole.size(); from += 64) {
    const std::size_t n = std::min<std::size_t>(64, whole.size() - from);
    Bytes cut(whole.begin(), whole.begin() + static_cast<std::ptrdiff_t>(from)), out = whole, changed = whole;
    out.erase(out.begin() + static_cast<std::ptrdiff_t>(from), out.begin() + static_cast<std::ptrdiff_t>(from + n));
    changed[from + random() % n] ^= static_cast<std::uint8_t>(1 + random() % 255);
    if (scratch.good(cut) || scratch.good(out) || scratch.good(changed)) return expect(false, "a damaged file is refused");
  }
  std::string why;
  expect(File::open(scratch.path.string() + ".none", why) == nullptr && !why.empty(), "a file that is not there");
}

int answers() {
  std::string line;
  while (std::getline(std::cin, line)) {
    std::uint64_t sum = 0;
    if (answer(line, sum)) std::printf("%016llx\n", static_cast<unsigned long long>(sum));
    else std::puts("no");
    std::fflush(stdout);
  }
  return 0;
}

int check_one(const char* path) {
  std::string why;
  const auto file = File::open(path, why);
  if (file == nullptr || !file->check(why)) return std::printf("no: %s\n", why.c_str()), 1;
  std::ifstream status("/proc/self/status");
  std::string word;
  long most = 0;
  while (status >> word)
    if (word == "VmHWM:") status >> most;
  std::printf("ok %ld\n", most);
  return 0;
}

void limits() {
  const std::uint64_t all[] = {
      kMaxFileBytes,      kAdvisedFileBytes,   kMaxModBytes,      kMaxCardBytes,  kAdvisedCardBytes, kMaxTriangles,
      kAdvisedTriangles,  kMaxViewTriangles,   kAdvisedViewTriangles, kMaxRoad,   kMaxLamps,         kAdvisedLamps,
      kMaxLampsAtOnce,    kAdvisedLampsAtOnce, static_cast<std::uint64_t>(kMinLength), static_cast<std::uint64_t>(kMaxLength),
      kMaxNames,          kMaxNameBytes,       kMaxWalls,         kMaxWallPoints, kMaxPitPoints,     kMaxAcross,
      kMaxFixedPoints,    kMaxLinePoints,      kMaxCameras,       kMaxModels,     kMaxLevels,        kMaxMeshes,
      kMaxPlaced,         kMaxMaterials,       kMaxPictures,      kMaxPictureSide, kMaxSkyHeight,    kMaxTimes,
      kMaxMenuPictures,   kMaxImageSide,       static_cast<std::uint64_t>(kMaxReach)};
  for (const std::uint64_t limit : all) std::printf("%llu\n", static_cast<unsigned long long>(limit));
}

}  // namespace

int main(int argc, char** argv) {
  const std::string_view mode = argc > 1 ? argv[1] : "";
  if (mode == "answer") return answers();
  if (mode == "check" && argc == 3) return check_one(argv[2]);
  if (mode == "limits") return limits(), 0;
  if (mode == "fuzz" && argc == 4) {
    fuzz(std::strtoull(argv[2], nullptr, 10), static_cast<unsigned>(std::atoi(argv[3])));
  } else {
    known_values();
    broken_files();
    fuzz(2000, 7);
  }
  if (failures == 0) std::puts("gttrack: ok");
  return failures == 0 ? 0 : 1;
}
