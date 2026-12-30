// gt.track.v1 (the file of a mod's race track), as docs/gttrack-v1.md describes it. The files come from strangers:
// `File::open` checks the table and every section that is read whole, `File::check` the large ones, piece by piece.
// Together they refuse exactly what `Reader::open` and `Reader::check` in rust/gttrack refuse.
//
// Metres, +Y up, right-handed.
#pragma once

#include <array>
#include <cstddef>
#include <cstdint>
#include <filesystem>
#include <memory>
#include <span>
#include <string>
#include <vector>

namespace gt::track {

// The same limits as in rust/gttrack/src/limits.rs. Up to kMax... is allowed, above kAdvised... the Studio warns.
inline constexpr std::uint64_t kMaxFileBytes = 2ull << 30, kAdvisedFileBytes = 600ull << 20;
inline constexpr std::uint64_t kMaxModBytes = 5ull << 30;
inline constexpr std::uint64_t kMaxCardBytes = 1536ull << 20, kAdvisedCardBytes = 600ull << 20;
inline constexpr std::uint64_t kMaxTriangles = 5'000'000, kAdvisedTriangles = 2'000'000;
inline constexpr std::uint64_t kMaxViewTriangles = 1'500'000, kAdvisedViewTriangles = 700'000;
inline constexpr std::uint64_t kMaxRoad = 65'535;
inline constexpr std::uint64_t kMaxLamps = 512, kAdvisedLamps = 120;
inline constexpr std::uint64_t kMaxLampsAtOnce = 8, kAdvisedLampsAtOnce = 4;
inline constexpr float kMinLength = 500.0f, kMaxLength = 30'000.0f;
inline constexpr std::uint64_t kMaxNames = 144, kMaxNameBytes = 63;
inline constexpr std::uint64_t kMaxWalls = 4096, kMaxWallPoints = 65'535, kMaxPitPoints = 4096, kMaxAcross = 65'535;
inline constexpr std::uint64_t kMaxFixedPoints = 2048, kMaxLinePoints = 65'535, kMaxCameras = 512;
inline constexpr std::uint64_t kMaxModels = 16'384, kMaxLevels = 4, kMaxMeshes = 65'536, kMaxPlaced = 65'536;
inline constexpr std::uint64_t kMaxMaterials = 1024, kMaxPictures = 1024, kMaxTimes = 8, kMaxMenuPictures = 4;
inline constexpr std::uint32_t kMaxPictureSide = 4096, kMaxSkyHeight = 2048, kMaxImageSide = 1024;
inline constexpr float kMaxReach = 50'000.0f;
inline constexpr std::uint32_t kNone = 0xffffffffu;

enum class Section : std::uint32_t {
  Facts, Names, Points, Triangles, Walls, WallPoints, Start, Pit, Course, Across, Lines, Fixed, Solved, Cameras,
  Models, Meshes, Placed, Pictures, Materials, Lamps, Times, Shown,
  // From here on large, read in pieces.
  Flat, Vertices, Indices, Blocks, Skies,
};
inline constexpr std::size_t kSections = 27;

enum class Ground : std::uint32_t { Tarmac = 0, Dirt = 2, Snow = 3 };
enum class Surface : std::uint32_t { Tarmac = 0, Kerb = 1, Grass = 2, Gravel = 3, Dirt = 5 };
enum class PictureFormat : std::uint32_t { Colour /* BC7 sRGB */, Pair /* BC5 */ };

// The records as they lie in the file.
struct Entry {
  char name[4];
  std::uint32_t count;
  std::uint64_t offset, bytes;
  std::uint8_t sha256[32];
};
struct Facts {
  char country[4];  // two capital letters and zeros, or all zero
  Ground ground;
  std::uint32_t reverse;
};
struct Name {
  std::uint32_t owner;  // 0 the track, 1 + n the time of day n
  char language[4];     // two letters and zeros
  char text[64];        // ends within the field
};
struct Point {
  float at[3];
};
struct Triangle {
  std::uint32_t corners[3];
  Surface surface;
};
struct Wall {
  std::uint32_t closed, points;  // its points follow those of the walls before
};
struct Pose {
  float at[3], ahead[3];
};
struct Gate {
  float left[3], right[3];
};
struct Start {
  Gate line;
  std::uint32_t has_finish;  // a track from A to B
  Gate finish;
  Pose grid[4];
};
struct Course {
  std::uint32_t open;
  float length;
};
struct Cross {
  float at, left[3], middle[3], right[3];
};
struct Line {
  std::uint32_t fixed, solved;  // forward, then backwards
};
struct Fixed {
  float at, side;
};
struct LinePoint {
  float at, place[3], radius, speed;
};
struct Camera {
  float at[3];
  std::uint32_t along;  // 1: follows the car along the track, target is zero
  float target[3], fov /* degrees across, left to right */, from, to;
};
struct Model {
  std::uint32_t levels, meshes[kMaxLevels];  // its meshes follow those of the models before
  // `until`: metres from the camera to the middle of the box where the model stands, divided by the matrix's scale,
  // up to which each version is drawn. (Not `far`: windows.h defines that.)
  float until[kMaxLevels], low[3], high[3];
};
struct Mesh {
  std::uint32_t material, vertices, indices;  // indices count from the mesh's first vertex
};
struct Placed {
  std::uint32_t model;
  float matrix[3][4];  // rows; the determinant of its 3x3 part is above 0
  float tint[3];
};
struct Picture {
  PictureFormat format;
  std::uint32_t width, height;
};
struct Material {
  float tint[3], roughness, metal, bump, glow, specular;
  std::uint32_t flags, colour_picture, normal_picture, surface_picture, glow_picture;  // pictures or kNone

  bool cut_out() const noexcept { return (flags & 1u) != 0; }
  bool two_sided() const noexcept { return (flags & 2u) != 0; }
  bool leaf() const noexcept { return (flags & 4u) != 0; }
  bool glow_by_colour() const noexcept { return (flags & 8u) != 0; }
};
struct Lamp {
  float at[3], direction[3], colour[3], strength, cone[2] /* cosines: inner, outer */, reach;
};
struct Time {
  std::uint32_t width, height;  // of its sky, E5B9G9R9, the largest size only
  float turn, exposure;
  std::uint32_t lamps_on;
};
struct Shown {
  std::uint32_t width, height;  // RGBA8: the map, then the menu pictures
};
struct Vertex {
  float position[3];
  std::int16_t normal[4];
  std::int8_t tangent[4];
  float uv[2];
  std::uint8_t colour[4];
};
static_assert(sizeof(Entry) == 56 && sizeof(Facts) == 12 && sizeof(Name) == 72 && sizeof(Point) == 12 &&
              sizeof(Triangle) == 16 && sizeof(Wall) == 8 && sizeof(Start) == 148 && sizeof(Course) == 8 &&
              sizeof(Cross) == 40 && sizeof(Line) == 8 && sizeof(Fixed) == 8 && sizeof(LinePoint) == 24 &&
              sizeof(Camera) == 40 && sizeof(Model) == 60 && sizeof(Mesh) == 12 && sizeof(Placed) == 64 &&
              sizeof(Picture) == 12 && sizeof(Material) == 52 && sizeof(Lamp) == 52 && sizeof(Time) == 20 &&
              sizeof(Shown) == 8 && sizeof(Vertex) == 36);

// Every section that is read whole. The spans point into the File's memory.
struct Table {
  std::span<const Entry> sections;  // kSections of them
  const Facts* facts = nullptr;
  std::span<const Name> names;
  std::span<const Point> points;
  std::span<const Triangle> triangles;
  std::span<const Wall> walls;
  std::span<const Point> wall_points;
  const Start* start = nullptr;
  std::span<const Point> pit;
  const Course* course = nullptr;
  std::span<const Cross> across;
  std::span<const Line> lines;
  std::span<const Fixed> fixed;
  std::span<const LinePoint> solved;
  std::span<const Camera> cameras;
  std::span<const Model> models;
  std::span<const Mesh> meshes;
  std::span<const Placed> placed;
  std::span<const Picture> pictures;
  std::span<const Material> materials;
  std::span<const Lamp> lamps;
  std::span<const Time> times;
  std::span<const Shown> shown;
};

// Where the data of a mesh, a picture, a sky or a shown picture lies: from this byte of its section.
struct Data {
  std::uint64_t offset, bytes;
};

class File {
 public:
  // Null with `why` set when the file cannot be read or breaks a rule of the sections that are read whole.
  static std::unique_ptr<File> open(const std::filesystem::path& path, std::string& why);
  ~File();
  File(const File&) = delete;
  File& operator=(const File&) = delete;

  const Table& table() const noexcept { return table_; }

  // Fills `bytes` from a section; false when that goes past its end or cannot be read. From any thread.
  bool read(Section section, std::uint64_t offset, std::span<std::uint8_t> bytes) const noexcept;

  // Reads every large section in pieces and checks its hash, the vertices, the indices and the models' boxes.
  // False with `why` set. From any thread.
  bool check(std::string& why) const;

  Data vertices(std::size_t mesh) const noexcept { return vertices_[mesh]; }  // in Section::Vertices
  Data indices(std::size_t mesh) const noexcept { return indices_[mesh]; }    // in Section::Indices
  Data picture(std::size_t n) const noexcept { return blocks_[n]; }           // in Section::Blocks
  Data sky(std::size_t time) const noexcept { return skies_[time]; }          // in Section::Skies
  Data shown(std::size_t n) const noexcept { return flat_[n]; }               // in Section::Flat

  // The hash of the table, which has the hash of every section.
  std::array<std::uint8_t, 32> key() const;
  // The hash of the road, the walls and the start alone: lap times belong to it.
  std::array<std::uint8_t, 32> road_key() const;

 private:
  File() = default;
  const char* load(const std::filesystem::path& path);
  bool read_at(std::uint64_t offset, std::uint8_t* out, std::size_t bytes) const noexcept;

#ifdef _WIN32
  void* handle_ = nullptr;
#else
  int descriptor_ = -1;
#endif
  std::array<Entry, kSections> entries_{};
  std::array<std::vector<std::uint8_t>, static_cast<std::size_t>(Section::Flat)> small_;
  Table table_;
  std::vector<Data> vertices_, indices_, blocks_, skies_, flat_;
};

}  // namespace gt::track
