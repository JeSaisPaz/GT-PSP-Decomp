#include "mod/gttrack.hpp"

#include <algorithm>
#include <bit>
#include <cmath>
#include <cstring>
#include <limits>
#include <numbers>

#include "mod/name_field.hpp"
#include "mod/sha256.hpp"

#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include <windows.h>
#else
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>
#endif

namespace gt::track {
namespace {

static_assert(std::endian::native == std::endian::little, "the records are used as they lie in the file");

constexpr std::size_t kHeader = 56, kSmall = static_cast<std::size_t>(Section::Flat), kPiece = 4u << 20;
constexpr char kMagic[9] = "gttrack\0";

struct Spec {
  char name[5];
  std::uint64_t stride, least, most;
};
constexpr std::array<Spec, kSections> kSpecs{{
    {"FACT", sizeof(Facts), 1, 1},
    {"NAME", sizeof(Name), 1, kMaxNames},
    {"PNTS", sizeof(Point), 3, kMaxRoad},
    {"TRIS", sizeof(Triangle), 1, kMaxRoad},
    {"WALL", sizeof(Wall), 1, kMaxWalls},
    {"WPTS", sizeof(Point), 2, kMaxWallPoints},
    {"STRT", sizeof(Start), 1, 1},
    {"PITL", sizeof(Point), 0, kMaxPitPoints},
    {"COUR", sizeof(Course), 1, 1},
    {"CRSS", sizeof(Cross), 3, kMaxAcross},
    {"LINE", sizeof(Line), 1, 2},
    {"FIXD", sizeof(Fixed), 0, 2 * kMaxFixedPoints},
    {"SOLV", sizeof(LinePoint), 2, 2 * kMaxLinePoints},
    {"CAMR", sizeof(Camera), 0, kMaxCameras},
    {"MODL", sizeof(Model), 0, kMaxModels},
    {"MESH", sizeof(Mesh), 0, kMaxMeshes},
    {"PLCD", sizeof(Placed), 0, kMaxPlaced},
    {"PICT", sizeof(Picture), 0, kMaxPictures},
    {"MATL", sizeof(Material), 0, kMaxMaterials},
    {"LAMP", sizeof(Lamp), 0, kMaxLamps},
    {"TIME", sizeof(Time), 1, kMaxTimes},
    {"SHOW", sizeof(Shown), 1, 1 + kMaxMenuPictures},
    {"FLAT", 4, 1, (1 + kMaxMenuPictures) * std::uint64_t{kMaxImageSide} * kMaxImageSide},
    {"VERT", sizeof(Vertex), 0, 3 * kMaxTriangles},
    {"INDX", 4, 0, 3 * kMaxTriangles},
    {"BLCK", 16, 0, kMaxCardBytes / 16},
    {"SKYB", 4, 1, kMaxTimes * 2 * std::uint64_t{kMaxSkyHeight} * kMaxSkyHeight},
}};

std::array<std::uint8_t, 32> sha256(const std::uint8_t* bytes, std::size_t size) {
  gt::mod::Sha256 hash;
  hash.update(bytes, size);
  return hash.digest();
}

template <class T>
std::span<const T> records(const std::vector<std::uint8_t>& bytes) noexcept {
  static_assert(alignof(T) <= alignof(std::max_align_t));  // the vector's memory begins at such a place
  return {reinterpret_cast<const T*>(bytes.data()), bytes.size() / sizeof(T)};
}

bool zero(const void* bytes, std::size_t size) noexcept {
  const auto* from = static_cast<const std::uint8_t*>(bytes);
  return std::all_of(from, from + size, [](std::uint8_t b) { return b == 0; });
}

// False for what is no number, too.
bool within(std::span<const float> values, float least, float most) noexcept {
  for (const float v : values)
    if (!(v >= least && v <= most)) return false;
  return true;
}
bool within(float value, float least, float most) noexcept { return value >= least && value <= most; }

bool point(const float (&at)[3]) noexcept { return within(at, -kMaxReach, kMaxReach); }
bool direction(const float (&v)[3]) noexcept {
  const float square = v[0] * v[0] + v[1] * v[1] + v[2] * v[2];
  return square >= 0.9801f && square <= 1.0201f;
}
bool gate(const Gate& g) noexcept {
  return point(g.left) && point(g.right) && !(g.left[0] == g.right[0] && g.left[1] == g.right[1] && g.left[2] == g.right[2]);
}
bool pose(const Pose& p) noexcept { return point(p.at) && direction(p.ahead); }

std::uint32_t sizes(std::uint32_t width, std::uint32_t height) noexcept {
  return static_cast<std::uint32_t>(std::bit_width(std::max(width, height)));
}
std::uint64_t block_bytes(std::uint32_t width, std::uint32_t height) noexcept {
  std::uint64_t all = 0;
  for (std::uint32_t n = 0; n < sizes(width, height); ++n)
    all += std::uint64_t{(std::max(width >> n, 1u) + 3) / 4} * ((std::max(height >> n, 1u) + 3) / 4) * 16;
  return all;
}
// With all the smaller sizes the renderer makes: what a sky takes on the graphics card.
std::uint64_t sky_on_card(std::uint32_t width, std::uint32_t height) noexcept {
  std::uint64_t all = 0;
  for (std::uint32_t n = 0; n < sizes(width, height); ++n)
    all += std::uint64_t{std::max(width >> n, 1u)} * std::max(height >> n, 1u);
  return all;
}

// Of the 3x3 part of a placed model's matrix. In double, the same as `determinant` in rust/gttrack.
double determinant(const float (&m)[3][4]) noexcept {
  const auto at = [&](int row, int column) { return static_cast<double>(m[row][column]); };
  const auto minor = [&](int a, int b) { return at(1, a) * at(2, b) - at(1, b) * at(2, a); };
  return at(0, 0) * minor(1, 2) - at(0, 1) * minor(0, 2) + at(0, 2) * minor(0, 1);
}

// Whether a lamp lights a point. In double, the same as `reaches` in rust/gttrack.
bool reaches(const Lamp& lamp, const Point& p) noexcept {
  double way[3], square = 0, along = 0;
  for (int i = 0; i < 3; ++i) way[i] = static_cast<double>(p.at[i]) - static_cast<double>(lamp.at[i]);
  square = way[0] * way[0] + way[1] * way[1] + way[2] * way[2];
  for (int i = 0; i < 3; ++i) along += way[i] * static_cast<double>(lamp.direction[i]);
  const double reach = static_cast<double>(lamp.reach);
  return square <= reach * reach && along >= static_cast<double>(lamp.cone[1]) * std::sqrt(square);
}

// Every rule of the sections that are read whole; the counts are within their limits.
const char* check_road(const Table& t) noexcept {
  const Facts& facts = *t.facts;
  const auto capital = [](char c) { return c >= 'A' && c <= 'Z'; };
  if (!(zero(facts.country, 4) || (capital(facts.country[0]) && capital(facts.country[1]) && zero(facts.country + 2, 2))))
    return "the country is two capital letters or nothing";
  if (facts.ground != Ground::Tarmac && facts.ground != Ground::Dirt && facts.ground != Ground::Snow)
    return "the ground is tarmac, dirt or snow";
  if (facts.reverse > 1) return "it has something this program does not know";

  const auto small = [](char c) { return c >= 'a' && c <= 'z'; };
  std::uint64_t english = 0;
  const Name* before = nullptr;
  for (const Name& name : t.names) {
    if (name.owner > t.times.size()) return "a name belongs to nothing";
    if (!small(name.language[0]) || !small(name.language[1]) || !zero(name.language + 2, 2))
      return "a language is two small letters";
    if (before != nullptr &&
        !(before->owner < name.owner || (before->owner == name.owner && std::memcmp(before->language, name.language, 4) < 0)))
      return "the names are not in their order";
    before = &name;
    english += std::memcmp(name.language, "en", 2) == 0;
    if (!gt::mod::name_ok(name.text)) return "a name is not usable";
  }
  if (english != 1 + t.times.size()) return "the track and each time of day need a name in English";

  for (const Point& p : t.points)
    if (!point(p.at)) return "a point is no number or too far away";
  for (const Triangle& triangle : t.triangles) {
    for (const std::uint32_t corner : triangle.corners)
      if (corner >= t.points.size()) return "a triangle of the road has a corner that is not there";
    const auto surface = static_cast<std::uint32_t>(triangle.surface);
    if (surface > 3 && surface != 5) return "a triangle of the road has an unknown surface";
  }
  std::uint64_t wall_points = 0;
  for (const Wall& wall : t.walls) {
    if (wall.closed > 1 || wall.points < 2 + wall.closed) return "a wall needs two points, a closed one three";
    wall_points += wall.points;
  }
  if (wall_points != t.wall_points.size()) return "the walls and their points do not match";
  for (const Point& p : t.wall_points)
    if (!point(p.at)) return "a point is no number or too far away";

  const std::uint32_t open = t.course->open;
  const float length = t.course->length;
  if (open > 1) return "it has something this program does not know";
  if (!within(length, kMinLength, kMaxLength)) return "the course is shorter or longer than allowed";
  const Start& start = *t.start;
  if (!gate(start.line)) return "the start line is not usable";
  if (start.has_finish != open) return "a track from A to B has a finish line, a circuit none";
  if (open == 1 ? !gate(start.finish) : !zero(&start.finish, sizeof start.finish)) return "the finish line is not usable";
  for (const Pose& place : start.grid)
    if (!pose(place)) return "a place of the grid is not usable";
  if (t.pit.size() == 1) return "a pit lane needs two points";
  for (const Point& p : t.pit)
    if (!point(p.at)) return "a point is no number or too far away";

  const Cross* last_cross = nullptr;
  for (const Cross& cross : t.across) {
    if (!point(cross.left) || !point(cross.middle) || !point(cross.right)) return "a point is no number or too far away";
    if (!within(cross.at, -kMaxLength, 2.0f * kMaxLength) || (last_cross != nullptr && !(cross.at > last_cross->at)))
      return "the places along the course do not rise";
    last_cross = &cross;
  }
  const float first = t.across.front().at, last = t.across.back().at;
  if (open == 0 ? !(first == 0.0f && last < length) : !(first <= 0.0f && last >= length))
    return "the places along the course do not fit its length";
  const float end = open == 0 ? length : last;

  if (t.lines.size() > 1 + facts.reverse) return "there is a racing line backwards, but the track is not driven backwards";
  std::size_t fixed = 0, solved = 0;
  for (const Line& line : t.lines) {
    if (line.fixed > kMaxFixedPoints || line.fixed > t.fixed.size() - fixed) return "a racing line has too many fixed points";
    if (line.solved < 2 || line.solved > kMaxLinePoints || line.solved > t.solved.size() - solved)
      return "a racing line has too few or too many points";
    float at = 0;
    for (std::size_t i = 0; i < line.fixed; ++i, ++fixed) {
      const Fixed& p = t.fixed[fixed];
      if (!within(p.at, first, end) || (i > 0 && !(p.at > at))) return "a racing line does not go forward along the course";
      at = p.at;
      if (!within(p.side, 0.0f, 1.0f)) return "a fixed point of the racing line is off the road";
    }
    for (std::size_t i = 0; i < line.solved; ++i, ++solved) {
      const LinePoint& p = t.solved[solved];
      if (!within(p.at, first, end) || (i > 0 && !(p.at > at))) return "a racing line does not go forward along the course";
      at = p.at;
      if (!point(p.place) || std::isnan(p.radius) || (std::isinf(p.radius) && p.radius < 0) || !within(p.speed, 0.0f, 200.0f))
        return "a point of the racing line has a place, radius or speed that cannot be";
    }
  }
  if (fixed != t.fixed.size() || solved != t.solved.size()) return "there are points that belong to no racing line";

  for (const Camera& camera : t.cameras) {
    if (!point(camera.at)) return "a point is no number or too far away";
    if (camera.along > 1) return "it has something this program does not know";
    if (camera.along == 0 ? !point(camera.target) : !zero(camera.target, sizeof camera.target))
      return "a camera has no usable target";
    if (!within(camera.fov, 1.0f, 150.0f)) return "a camera's field of view goes from 1 to 150 degrees";
    if (!within(camera.from, first, end) || !within(camera.to, first, end) || camera.from == camera.to ||
        (open == 1 && !(camera.from < camera.to)))
      return "a camera's stretch of road is not on the course";
  }
  return nullptr;
}

const char* check_scenery(const Table& t, std::span<const Entry> entries) noexcept {
  const auto count = [&](Section s) { return std::uint64_t{entries[static_cast<std::size_t>(s)].count}; };
  std::uint64_t meshes = 0;
  for (const Model& model : t.models) {
    if (model.levels < 1 || model.levels > kMaxLevels) return "a model has no version or more than 4";
    float last = 0;
    for (std::uint32_t level = 0; level < kMaxLevels; ++level) {
      const float until = model.until[level];
      if (level < model.levels) {
        if (model.meshes[level] == 0 || model.meshes[level] > t.meshes.size() - meshes)
          return "a version of a model has a wrong number of meshes";
        if (!(until > last && until <= 1e9f)) return "the distances of a model's versions do not rise";
        meshes += model.meshes[level];
        last = until;
      } else if (model.meshes[level] != 0 || !zero(&model.until[level], 4)) {
        return "a model has something in a version it does not have";
      }
    }
    if (!point(model.low) || !point(model.high) || !(model.low[0] <= model.high[0] && model.low[1] <= model.high[1] &&
                                                     model.low[2] <= model.high[2]))
      return "the box of a model cannot be";
  }
  if (meshes != t.meshes.size()) return "there are meshes that belong to no model";

  std::uint64_t vertices = 0, indices = 0;
  for (const Mesh& mesh : t.meshes) {
    if (mesh.material >= t.materials.size()) return "a mesh has a material that is not there";
    if (mesh.vertices == 0 || mesh.vertices > count(Section::Vertices) - vertices)
      return "a mesh has a wrong number of vertices";
    if (mesh.indices == 0 || mesh.indices % 3 != 0 || mesh.indices > count(Section::Indices) - indices)
      return "a mesh has a wrong number of corners";
    vertices += mesh.vertices;
    indices += mesh.indices;
  }
  if (vertices != count(Section::Vertices) || indices != count(Section::Indices))
    return "there are vertices or triangles that belong to no mesh";

  for (const Placed& placed : t.placed) {
    if (placed.model >= t.models.size()) return "a model that is not there is placed";
    for (const auto& row : placed.matrix)
      if (!within({row, 3}, -1000.0f, 1000.0f) || !within(row[3], -kMaxReach, kMaxReach))
        return "a placed model has a matrix that cannot be";
    if (!(determinant(placed.matrix) > 1e-9)) return "a placed model is mirrored or flat";
    if (!within(placed.tint, 0.0f, 4.0f)) return "the tint of a placed model goes from 0 to 4";
  }

  std::uint64_t blocks = 0;
  for (const Picture& p : t.pictures) {
    if (p.format > PictureFormat::Pair) return "a picture is of a format this program does not know";
    if (p.width < 1 || p.width > kMaxPictureSide || p.height < 1 || p.height > kMaxPictureSide)
      return "a picture is too large";
    blocks += block_bytes(p.width, p.height) / 16;
  }
  if (blocks != count(Section::Blocks)) return "the pictures and their data do not match";

  const auto picture = [&](std::uint32_t n, PictureFormat format) {
    return n == kNone || (n < t.pictures.size() && t.pictures[n].format == format);
  };
  for (const Material& m : t.materials) {
    if (!within(m.tint, 0.0f, 4.0f) || !within(m.roughness, 0.0f, 2.0f) || !within(m.metal, 0.0f, 1.0f) ||
        !within(m.bump, 0.0f, 4.0f) || !within(m.glow, 0.0f, 100.0f) || !within(m.specular, 0.0f, 1.0f) || m.flags > 15)
      return "a material has numbers that cannot be";
    if (!picture(m.colour_picture, PictureFormat::Colour) || !picture(m.normal_picture, PictureFormat::Pair) ||
        !picture(m.surface_picture, PictureFormat::Pair) || !picture(m.glow_picture, PictureFormat::Colour))
      return "a material has a picture that is not there or not of the right format";
  }

  for (const Lamp& lamp : t.lamps)
    if (!point(lamp.at) || !direction(lamp.direction) || !within(lamp.colour, 0.0f, 1.0f) ||
        !(lamp.strength > 0.0f && lamp.strength <= 1e6f) ||
        !(-1.0f <= lamp.cone[1] && lamp.cone[1] < lamp.cone[0] && lamp.cone[0] <= 1.0f) ||
        !(lamp.reach > 0.0f && lamp.reach <= 500.0f))
      return "a lamp has numbers that cannot be";

  std::uint64_t pixels = 0, largest = 0;
  for (const Time& time : t.times) {
    if (time.height < 1 || time.height > kMaxSkyHeight || time.width != 2 * std::uint64_t{time.height})
      return "a sky is not twice as wide as high, or too large";
    if (!(time.turn >= 0.0f && time.turn < 2 * std::numbers::pi_v<float>)) return "the turn of a sky goes from 0 to 2 pi";
    if (!(time.exposure > 0.0f && time.exposure <= 1000.0f)) return "the exposure goes from above 0 to 1000";
    if (time.lamps_on > 1) return "it has something this program does not know";
    pixels += std::uint64_t{time.width} * time.height;
    largest = std::max(largest, sky_on_card(time.width, time.height));
  }
  if (pixels != count(Section::Skies)) return "the skies and their data do not match";

  std::uint64_t shown = 0;
  for (const Shown& s : t.shown) {
    if (s.width < 1 || s.width > kMaxImageSide || s.height < 1 || s.height > kMaxImageSide)
      return "the map or a menu picture is too large";
    shown += std::uint64_t{s.width} * s.height;
  }
  if (shown != count(Section::Flat)) return "the map and menu pictures and their data do not match";
  if (count(Section::Blocks) * 16 + largest * 4 > kMaxCardBytes) return "the pictures take too much of the graphics card";

  for (const Point& p : t.points) {
    std::uint64_t here = 0;
    for (const Lamp& lamp : t.lamps) here += reaches(lamp, p);
    if (here > kMaxLampsAtOnce) return "too many lamps reach one place of the road";
  }
  return nullptr;
}

}  // namespace

std::unique_ptr<File> File::open(const std::filesystem::path& path, std::string& why) {
  std::unique_ptr<File> file(new File);
  if (const char* refused = file->load(path)) {
    why = refused;
    return nullptr;
  }
  return file;
}

File::~File() {
#ifdef _WIN32
  if (handle_ != nullptr) CloseHandle(handle_);
#else
  if (descriptor_ >= 0) ::close(descriptor_);
#endif
}

bool File::read_at(std::uint64_t offset, std::uint8_t* out, std::size_t bytes) const noexcept {
  while (bytes > 0) {
#ifdef _WIN32
    OVERLAPPED at{};
    at.Offset = static_cast<DWORD>(offset);
    at.OffsetHigh = static_cast<DWORD>(offset >> 32);
    DWORD done = 0;
    if (!ReadFile(handle_, out, static_cast<DWORD>(std::min<std::size_t>(bytes, 1u << 30)), &done, &at) || done == 0)
      return false;
#else
    const ssize_t done = ::pread(descriptor_, out, bytes, static_cast<off_t>(offset));
    if (done <= 0) return false;
#endif
    out += done;
    offset += static_cast<std::uint64_t>(done);
    bytes -= static_cast<std::size_t>(done);
  }
  return true;
}

const char* File::load(const std::filesystem::path& path) {
  std::uint64_t length = 0;
#ifdef _WIN32
  const HANDLE handle = CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ, nullptr, OPEN_EXISTING,
                                    FILE_ATTRIBUTE_NORMAL, nullptr);
  if (handle == INVALID_HANDLE_VALUE) return "the file cannot be opened";
  handle_ = handle;
  LARGE_INTEGER size;
  if (!GetFileSizeEx(handle_, &size)) return "the file cannot be read";
  length = static_cast<std::uint64_t>(size.QuadPart);
#else
  descriptor_ = ::open(path.c_str(), O_RDONLY | O_CLOEXEC);
  if (descriptor_ < 0) return "the file cannot be opened";
  struct stat status{};
  if (fstat(descriptor_, &status) != 0 || !S_ISREG(status.st_mode)) return "the file cannot be read";
  length = static_cast<std::uint64_t>(status.st_size);
#endif

  std::array<std::uint8_t, kHeader + kSections * sizeof(Entry)> head{};
  const auto known = static_cast<std::size_t>(std::min<std::uint64_t>(head.size(), length));
  if (!read_at(0, head.data(), known)) return "the file cannot be read";
  const auto u32 = [&](std::size_t at) {
    std::uint32_t value;
    std::memcpy(&value, head.data() + at, 4);
    return value;
  };
  if (known < 8 || std::memcmp(head.data(), kMagic, 8) != 0) return "this is no track file";
  if (known != head.size()) return "the file is cut short";
  if (u32(8) != 1) return "this version of its format is not known; is GT Beyond up to date?";
  if (length > kMaxFileBytes) return "the file is too large";
  std::uint64_t said = 0;
  std::memcpy(&said, head.data() + 16, 8);
  if (said != length) return "the file is cut short or has something added";
  // 24: 1 for a track converted from a disc image.
  if (u32(12) != kSections || u32(24) > 1 || !zero(head.data() + 28, kHeader - 28)) return "it has something this program does not know";

  std::memcpy(entries_.data(), head.data() + kHeader, sizeof entries_);
  std::uint64_t end = head.size();
  for (std::size_t i = 0; i < kSections; ++i) {
    const Entry& entry = entries_[i];
    const Spec& spec = kSpecs[i];
    if (std::memcmp(entry.name, spec.name, 4) != 0) return "a section is not where it belongs";
    if (entry.count < spec.least || entry.count > spec.most) return "a section has too few or too many entries";
    end = ((end + 15) & ~std::uint64_t{15}) + entry.count * spec.stride;  // cannot overflow: the count was bounded
  }
  if (end > kMaxFileBytes) return "the file is too large";
  if (end != length) return "the sections do not fill the file";
  end = head.size();
  for (std::size_t i = 0; i < kSections; ++i) {
    const Entry& entry = entries_[i];
    const std::uint64_t from = (end + 15) & ~std::uint64_t{15}, size = entry.count * kSpecs[i].stride;
    if (entry.offset != from || entry.bytes != size) return "a section is not where it belongs";
    std::uint8_t padding[16] = {};
    if (!read_at(end, padding, static_cast<std::size_t>(from - end))) return "the file cannot be read";
    if (!zero(padding, sizeof padding)) return "there is something between the sections";
    end = from + size;
  }

  for (std::size_t i = 0; i < kSmall; ++i) {
    small_[i].resize(static_cast<std::size_t>(entries_[i].bytes));
    if (!read_at(entries_[i].offset, small_[i].data(), small_[i].size())) return "the file cannot be read";
    if (std::memcmp(sha256(small_[i].data(), small_[i].size()).data(), entries_[i].sha256, 32) != 0)
      return "the file is damaged: a section is not what was written";
  }
  const auto of = [&](Section s) -> const std::vector<std::uint8_t>& { return small_[static_cast<std::size_t>(s)]; };
  Table& t = table_;
  t.sections = entries_;
  t.facts = records<Facts>(of(Section::Facts)).data();
  t.names = records<Name>(of(Section::Names));
  t.points = records<Point>(of(Section::Points));
  t.triangles = records<Triangle>(of(Section::Triangles));
  t.walls = records<Wall>(of(Section::Walls));
  t.wall_points = records<Point>(of(Section::WallPoints));
  t.start = records<Start>(of(Section::Start)).data();
  t.pit = records<Point>(of(Section::Pit));
  t.course = records<Course>(of(Section::Course)).data();
  t.across = records<Cross>(of(Section::Across));
  t.lines = records<Line>(of(Section::Lines));
  t.fixed = records<Fixed>(of(Section::Fixed));
  t.solved = records<LinePoint>(of(Section::Solved));
  t.cameras = records<Camera>(of(Section::Cameras));
  t.models = records<Model>(of(Section::Models));
  t.meshes = records<Mesh>(of(Section::Meshes));
  t.placed = records<Placed>(of(Section::Placed));
  t.pictures = records<Picture>(of(Section::Pictures));
  t.materials = records<Material>(of(Section::Materials));
  t.lamps = records<Lamp>(of(Section::Lamps));
  t.times = records<Time>(of(Section::Times));
  t.shown = records<Shown>(of(Section::Shown));
  if (const char* why = check_road(t)) return why;
  if (const char* why = check_scenery(t, entries_)) return why;

  // Where the data of each thing lies, one after the other.
  std::uint64_t vertex = 0, index = 0, block = 0, sky = 0, flat = 0;
  const auto next = [](std::uint64_t& at, std::uint64_t bytes) {
    const Data data{at, bytes};
    at += bytes;
    return data;
  };
  for (const Mesh& mesh : t.meshes) {
    vertices_.push_back(next(vertex, std::uint64_t{mesh.vertices} * sizeof(Vertex)));
    indices_.push_back(next(index, std::uint64_t{mesh.indices} * 4));
  }
  for (const Picture& p : t.pictures) blocks_.push_back(next(block, block_bytes(p.width, p.height)));
  for (const Time& time : t.times) skies_.push_back(next(sky, std::uint64_t{time.width} * time.height * 4));
  for (const Shown& s : t.shown) flat_.push_back(next(flat, std::uint64_t{s.width} * s.height * 4));
  return nullptr;
}

bool File::read(Section section, std::uint64_t offset, std::span<std::uint8_t> bytes) const noexcept {
  const Entry& entry = entries_[static_cast<std::size_t>(section)];
  if (offset > entry.bytes || bytes.size() > entry.bytes - offset) return false;
  return read_at(entry.offset + offset, bytes.data(), bytes.size());
}

bool File::check(std::string& why) const {
  const auto refuse = [&](const char* reason) {
    why = reason;
    return false;
  };
  const Table& t = table_;
  // The model of each mesh, and the box of each model as its vertices make it.
  std::vector<std::uint32_t> model_of;
  model_of.reserve(t.meshes.size());
  for (std::size_t m = 0; m < t.models.size(); ++m)
    for (std::uint32_t level = 0; level < t.models[m].levels; ++level)
      model_of.insert(model_of.end(), t.models[m].meshes[level], static_cast<std::uint32_t>(m));
  constexpr float kNever = std::numeric_limits<float>::infinity();
  struct Box {
    float low[3], high[3];
  };
  std::vector<Box> boxes(t.models.size(), {{kNever, kNever, kNever}, {-kNever, -kNever, -kNever}});

  std::vector<std::uint8_t> piece;
  for (std::size_t i = kSmall; i < kSections; ++i) {
    const Entry& entry = entries_[i];
    const std::uint64_t most = kPiece / kSpecs[i].stride * kSpecs[i].stride;
    gt::mod::Sha256 hash;
    std::size_t mesh = 0;
    std::uint32_t left = 0;
    for (std::uint64_t done = 0; done < entry.bytes;) {
      piece.resize(static_cast<std::size_t>(std::min(most, entry.bytes - done)));
      if (!read_at(entry.offset + done, piece.data(), piece.size())) return refuse("the file cannot be read");
      done += piece.size();
      hash.update(piece.data(), piece.size());
      if (i == static_cast<std::size_t>(Section::Vertices)) {
        for (std::size_t at = 0; at < piece.size(); at += sizeof(Vertex)) {
          while (left == 0) left = t.meshes[mesh++].vertices;
          --left;
          Vertex v;
          std::memcpy(&v, piece.data() + at, sizeof v);
          if (!within(v.position, -kMaxReach, kMaxReach)) return refuse("a vertex is no number or too far away");
          std::int64_t normal = 0, tangent = 0;
          for (int k = 0; k < 3; ++k) {
            normal += std::int64_t{v.normal[k]} * v.normal[k];
            tangent += std::int64_t{v.tangent[k]} * v.tangent[k];
          }
          constexpr std::int64_t kNormal = 32767LL * 32767, kTangent = 127 * 127;
          if (v.normal[3] != 0 || normal * 50 < kNormal * 49 || normal * 50 > kNormal * 51)
            return refuse("a vertex has a normal that is not of length 1");
          if ((v.tangent[3] != 127 && v.tangent[3] != -127) || tangent * 25 < kTangent * 24 || tangent * 25 > kTangent * 26)
            return refuse("a vertex has a tangent that is not of length 1");
          if (!within(v.uv, -10'000.0f, 10'000.0f)) return refuse("a vertex has u or v too large");
          Box& box = boxes[model_of[mesh - 1]];
          for (int k = 0; k < 3; ++k) {
            box.low[k] = std::min(box.low[k], v.position[k]) + 0.0f;
            box.high[k] = std::max(box.high[k], v.position[k]) + 0.0f;
          }
        }
      } else if (i == static_cast<std::size_t>(Section::Indices)) {
        std::uint32_t vertices = mesh > 0 ? t.meshes[mesh - 1].vertices : 0;
        for (std::size_t at = 0; at < piece.size(); at += 4) {
          while (left == 0) {
            vertices = t.meshes[mesh].vertices;
            left = t.meshes[mesh++].indices;
          }
          --left;
          std::uint32_t index;
          std::memcpy(&index, piece.data() + at, 4);
          if (index >= vertices) return refuse("a triangle has a vertex that is not there");
        }
      }
    }
    if (std::memcmp(hash.digest().data(), entry.sha256, 32) != 0)
      return refuse("the file is damaged: a section is not what was written");
  }
  for (std::size_t m = 0; m < t.models.size(); ++m)
    for (int k = 0; k < 3; ++k)
      if (boxes[m].low[k] != t.models[m].low[k] || boxes[m].high[k] != t.models[m].high[k])
        return refuse("the box of a model is not that of its vertices");
  return true;
}

std::array<std::uint8_t, 32> File::key() const {
  return sha256(reinterpret_cast<const std::uint8_t*>(entries_.data()), sizeof entries_);
}

std::array<std::uint8_t, 32> File::road_key() const {
  gt::mod::Sha256 hash;
  for (const Section s : {Section::Points, Section::Triangles, Section::Walls, Section::WallPoints, Section::Start, Section::Pit}) {
    const Entry& entry = entries_[static_cast<std::size_t>(s)];
    hash.update(reinterpret_cast<const std::uint8_t*>(entry.name), 4);
    hash.update(entry.sha256, 32);
  }
  return hash.digest();
}

}  // namespace gt::track
