// The reader of gt.car.v1 with the files of the Rust writer (tests/data/box.*, from rust/gtcar/examples/box_car.rs).
//   gtcar_tests                    the test: known values, damaged files, two seconds of random ones
//   gtcar_tests fuzz SECONDS SEED  random files for longer; build with -fsanitize=address,undefined
//   gtcar_tests answer             for rust/gtcar/tests/reader.rs: files on stdin, each behind its length as u32;
//                                  a line for each: "no", or a sum over all that the reader gives
#include "mod/gtcar.hpp"

#include <bit>
#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <iterator>
#include <memory>
#include <random>
#include <string>
#include <vector>

#ifdef _WIN32
#include <fcntl.h>
#include <io.h>
#endif
#include <zlib.h>

namespace {

using Bytes = std::vector<std::uint8_t>;
int failures = 0;

void expect(bool good, const char* what) {
  if (!good) std::fprintf(stderr, "FAILED: %s\n", what), ++failures;
}

struct Sum {
  std::uint64_t value = 0xcbf29ce484222325u;
  void add(std::uint32_t word) { value = (value ^ word) * 0x100000001b3u; }
  void add(std::span<const float> numbers) {
    for (const float n : numbers) add(std::bit_cast<std::uint32_t>(n));
  }
  void add(const gt::car::Picture& p, std::span<const gt::car::Block> blocks) {
    add(static_cast<std::uint32_t>(p.format)), add(p.width), add(p.height);
    for (const auto& block : blocks.subspan(p.first_block, p.blocks))
      for (const std::uint8_t byte : block.bytes) add(byte);
  }
};

// Everything a renderer would touch, by the same way.
std::uint64_t sum_of(const gt::car::Car& car) {
  Sum sum;
  for (const auto& part : car.parts) {
    sum.add(static_cast<std::uint32_t>(part.kind)), sum.add(part.levels);
    sum.add(part.pivot), sum.add(part.axis), sum.add(part.angles), sum.add(part.values);
    for (std::uint32_t level = 0; level < part.levels; ++level)
      for (const auto& mesh : car.level(part, level)) {
        sum.add(car.materials[mesh.material].roughness == 0.0f ? 0u : 1u);
        sum.add(mesh.material), sum.add(mesh.vertices), sum.add(mesh.indices);
        const auto vertices = car.vertices.subspan(mesh.first_vertex, mesh.vertices);
        for (const std::uint32_t i : car.indices.subspan(mesh.first_index, mesh.indices)) sum.add(i), sum.add({&vertices[i].uv[0], 1});
        for (const auto& v : vertices) sum.add(v.position), sum.add(v.normal), sum.add(v.tangent), sum.add(v.uv);
      }
  }
  for (const auto& m : car.materials) {
    sum.add(static_cast<std::uint32_t>(m.kind)), sum.add(m.two_sided()), sum.add(m.cut_out()), sum.add(m.game_light());
    sum.add(m.colour), sum.add(m.glow), sum.add({&m.roughness, 1}), sum.add({&m.metal, 1});
    sum.add(m.colour_picture), sum.add(m.normal_picture), sum.add(m.surface_picture);
  }
  for (const auto& p : car.pictures) sum.add(p, car.blocks);
  for (const auto& c : car.colours) {
    for (const char letter : c.name()) sum.add(static_cast<unsigned char>(letter));
    sum.add(c.paint), sum.add({&c.metallic, 1}), sum.add(c.pearl), sum.add({&c.pearl_strength, 1}), sum.add(c.design);
  }
  for (const auto& eye : car.eye) sum.add(eye.position), sum.add(eye.direction);
  return sum.value;
}

std::uint64_t sum_of(const gt::car::Design& design) {
  Sum sum;
  for (std::size_t i = 0; i < design.materials.size(); ++i) sum.add(design.materials[i]), sum.add(design.pictures[design.picture(i)], design.blocks);
  return sum.value;
}

// The file in memory of exactly its size, so that a sanitizer sees one byte too much.
bool answer(const Bytes& file, std::uint64_t& sum) {
  const std::unique_ptr<std::uint8_t[]> exact(new std::uint8_t[file.size()]);
  std::copy(file.begin(), file.end(), exact.get());
  gt::car::Car car;
  gt::car::Design design;
  if (gt::car::read({exact.get(), file.size()}, car) == nullptr) return sum = sum_of(car), true;
  if (gt::car::read({exact.get(), file.size()}, design) == nullptr) return sum = sum_of(design), true;
  return false;
}

bool good(const Bytes& file) {
  std::uint64_t sum = 0;
  return answer(file, sum);
}

Bytes load(const char* name) {
  std::ifstream in(std::string(GT_REPO_ROOT "/runtime/mod/tests/data/") + name, std::ios::binary);
  return {std::istreambuf_iterator<char>(in), {}};
}

void put(Bytes& file, std::size_t at, std::uint32_t value) { std::memcpy(&file[at], &value, 4); }

void seal(Bytes& file) { put(file, 12, static_cast<std::uint32_t>(crc32(0, &file[16], static_cast<uInt>(file.size() - 16)))); }

// Damage that somebody meant: size and checksum are right again, so that the checks behind them are reached.
void damage(Bytes& file, std::mt19937& random) {
  const auto below = [&](std::size_t n) { return static_cast<std::size_t>(random() % n); };
  for (std::size_t n = 1 + below(3); n > 0 && file.size() > 40; --n) {
    // Mostly the records: they are few beside the vertices and pictures.
    const std::size_t at = below(4) != 0 ? below(std::min<std::size_t>(file.size() - 4, 5000)) : below(file.size() - 4);
    constexpr std::uint32_t kLikely[] = {0,          1,          2,          3,          16,         0xffffffff, 0x7fffffff,
                                         0x80000000, 0x7fc00000, 0x7f800000, 0xff800000, 0x3f800000, 0xbf800000, 0x10000};
    std::uint32_t old = 0;
    std::memcpy(&old, &file[at & ~std::size_t{3}], 4);
    switch (below(6)) {
      case 0: file[at] = static_cast<std::uint8_t>(random()); break;
      case 1: put(file, at & ~std::size_t{3}, kLikely[below(std::size(kLikely))]); break;
      case 2: put(file, at & ~std::size_t{3}, old + static_cast<std::uint32_t>(below(9)) - 4); break;
      case 3: file.resize(40 + below(file.size() - 39)); break;
      case 4: file.insert(file.end(), 1 + below(64), 0); break;
      default: {  // two records change places, or one is there twice
        const std::size_t from = below(file.size() - 4) & ~std::size_t{3}, to = at & ~std::size_t{3};
        std::memmove(&file[to], &file[from], std::min({4 * (1 + below(25)), file.size() - from, file.size() - to}));
      }
    }
  }
  if (random() % 8 != 0) put(file, 16, static_cast<std::uint32_t>(file.size())), put(file, 20, 0);
  seal(file);
}

void fuzz(double seconds, unsigned seed) {
  const Bytes files[] = {load("box.gtcar"), load("box.1.gtpaint")};
  std::mt19937 random(seed);
  const auto start = std::chrono::steady_clock::now();
  std::size_t tried = 0, accepted = 0;
  while (std::chrono::duration<double>(std::chrono::steady_clock::now() - start).count() < seconds) {
    Bytes file = files[tried % 4 == 0];
    damage(file, random);
    accepted += good(file);
    ++tried;
  }
  std::printf("%zu random files, %zu of them good\n", tried, accepted);
  expect(tried > 100 && accepted > 0 && accepted < tried, "random files are both good and bad");
}

int answers() {
#ifdef _WIN32
  _setmode(_fileno(stdin), _O_BINARY);
#endif
  std::uint32_t size = 0;
  while (std::fread(&size, 4, 1, stdin) == 1) {
    Bytes file(size);
    if (size != 0 && std::fread(file.data(), 1, size, stdin) != size) return 1;
    std::uint64_t sum = 0;
    if (answer(file, sum)) std::printf("%016llx\n", static_cast<unsigned long long>(sum));
    else std::puts("no");
  }
  return 0;
}

void known_values() {
  const Bytes file = load("box.gtcar"), paint = load("box.1.gtpaint");
  gt::car::Car car;
  const char* why = gt::car::read(file, car);
  if (why != nullptr) return expect(false, why);
  using gt::car::PartKind;
  expect(car.parts.size() == 21 && car.materials.size() == 5 && car.pictures.size() == 3, "all is there");
  expect(car.colours.size() == 2 && car.colours[1].name() == "Bleu m\xc3\xa9tallis\xc3\xa9" && car.colours[1].design == 1, "the colours");
  for (const auto& part : car.parts) {
    if (part.kind == PartKind::WheelFrontLeft)
      expect(part.pivot[0] == 0.75f && part.pivot[1] == 0.32f && part.pivot[2] == 1.25f && part.levels == 2 &&
                 car.level(part, 0)[0].indices == 32 * 12 && car.level(part, 1)[0].indices == 10 * 12 &&
                 car.level(part, 3).data() == car.level(part, 1).data(),
             "the wheel stands front left and has a simpler level for the distance");
    if (part.kind == PartKind::SpeedNeedle)
      expect(part.angle(-5) == 0.0f && part.angle(130) == 2.25f && part.angle(999) == 4.5f, "the needle follows the speed");
  }
  expect(car.eye.size() == 1 && car.eye[0].position[1] == 1.05f && car.eye[0].direction[2] == 1.0f, "the driver's eye");
  const auto& picture = car.pictures[0];
  expect(picture.width == 32 && picture.sizes == 6 && picture.blocks == 64 + 16 + 4 + 1 + 1 + 1, "the picture has all sizes");
  gt::car::Design design;
  expect(gt::car::read(paint, design) == nullptr && design.materials.size() == 1 && design.pictures[0].width == 64, "the design");
  // One vertex too far is the next mesh's: no sanitizer would see it.
  Bytes far = file;
  put(far, static_cast<std::size_t>(reinterpret_cast<const std::uint8_t*>(car.indices.data()) - file.data()), car.meshes[0].vertices);
  seal(far);
  expect(!good(far), "a triangle stays within its mesh");
  expect(gt::car::read(paint, car) != nullptr && car.parts.size() == 21, "a design is no car, and nothing is given then");
}

// Without its checksum put right, no damage at all is taken.
void broken_files() {
  std::mt19937 random(1);
  for (const char* name : {"box.gtcar", "box.1.gtpaint"}) {
    const Bytes whole = load(name);
    expect(good(whole), name);
    for (std::size_t from = 0; from < whole.size(); from += 64) {
      const std::size_t n = std::min<std::size_t>(64, whole.size() - from);
      Bytes cut(whole.begin(), whole.begin() + static_cast<std::ptrdiff_t>(from)), out = whole, changed = whole;
      out.erase(out.begin() + static_cast<std::ptrdiff_t>(from), out.begin() + static_cast<std::ptrdiff_t>(from + n));
      changed[from + random() % n] ^= static_cast<std::uint8_t>(1 + random() % 255);
      if (good(cut) || good(out) || good(changed)) return expect(false, "a damaged file is refused");
    }
  }
}

}  // namespace

int main(int argc, char** argv) {
  const std::string_view mode = argc > 1 ? argv[1] : "";
  if (mode == "answer") return answers();
  if (mode == "fuzz" && argc == 4) {
    fuzz(std::atof(argv[2]), static_cast<unsigned>(std::atoi(argv[3])));
  } else {
    known_values();
    broken_files();
    fuzz(2, 7);
  }
  if (failures == 0) std::puts("gtcar: ok");
  return failures == 0 ? 0 : 1;
}
