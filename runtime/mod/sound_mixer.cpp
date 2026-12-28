#include "mod/sound_mixer.hpp"

#include <algorithm>
#include <cmath>
#include <cstring>
#include <limits>
#include <map>
#include <memory>
#include <string>
#include <vector>
#include <cerrno>

#include <filesystem>

#ifndef _WIN32
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>
#else
#ifndef NOMINMAX
#define NOMINMAX
#endif
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#endif

extern "C" {
#include <libavcodec/avcodec.h>
#include <libavformat/avformat.h>
#include <libavutil/error.h>
#include <libavutil/mem.h>
}

namespace gt::sound {

#ifdef _WIN32
DiskFile::~DiskFile() {
  if (handle_) ::CloseHandle(handle_);
}

bool DiskFile::open(const std::filesystem::path& path) {
  // Sharing delete too: the player can delete or rename the file while it plays.
  const HANDLE h = ::CreateFileW(path.c_str(), GENERIC_READ, FILE_SHARE_READ | FILE_SHARE_WRITE | FILE_SHARE_DELETE, nullptr,
                                 OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL, nullptr);
  if (h == INVALID_HANDLE_VALUE) return false;
  LARGE_INTEGER size{};
  if (::GetFileType(h) != FILE_TYPE_DISK || !::GetFileSizeEx(h, &size) || size.QuadPart < 0) {
    ::CloseHandle(h);
    return false;
  }
  handle_ = h;
  size_ = size.QuadPart;
  return true;
}

std::int64_t DiskFile::read(std::int64_t at, void* out, std::size_t n) {
  OVERLAPPED where{};
  where.Offset = static_cast<DWORD>(at);
  where.OffsetHigh = static_cast<DWORD>(at >> 32);
  DWORD got = 0;
  if (!::ReadFile(handle_, out, static_cast<DWORD>(std::min<std::size_t>(n, 1u << 30)), &got, &where))
    return ::GetLastError() == ERROR_HANDLE_EOF ? 0 : -1;
  return got;
}
#else
DiskFile::~DiskFile() {
  if (fd_ >= 0) ::close(fd_);
}

bool DiskFile::open(const std::filesystem::path& path) {
  // O_NONBLOCK: opening a FIFO does not wait for its writer. A regular file is read as without it.
  do {
    fd_ = ::open(path.c_str(), O_RDONLY | O_CLOEXEC | O_NONBLOCK);
  } while (fd_ < 0 && errno == EINTR);
  if (fd_ < 0) return false;
  struct stat st {};
  if (::fstat(fd_, &st) != 0 || !S_ISREG(st.st_mode) || st.st_size < 0) {
    ::close(fd_);
    fd_ = -1;
    return false;
  }
  size_ = st.st_size;
  return true;
}

std::int64_t DiskFile::read(std::int64_t at, void* out, std::size_t n) {
  ssize_t got;
  do {
    got = ::pread(fd_, out, n, static_cast<off_t>(at));
  } while (got < 0 && errno == EINTR);
  return got;
}
#endif

namespace {

constexpr std::int64_t kMaxTagBytes = 8ll << 20;  // a tag or metadata block bigger than this is not read
constexpr int kMaxStreams = 16;                   // of a chained Ogg or a file with pictures
constexpr int kMaxOggPages = 65536;
constexpr std::int64_t kProbeBytes = 1ll << 20;
constexpr std::int64_t kAnalyzeUs = 1'000'000;
constexpr int kProbePackets = 128;

bool add_checked(std::int64_t a, std::int64_t b, std::int64_t& out) {
  if ((b > 0 && a > std::numeric_limits<std::int64_t>::max() - b) ||
      (b < 0 && a < std::numeric_limits<std::int64_t>::min() - b))
    return false;
  out = a + b;
  return true;
}

struct Source {
  virtual ~Source() = default;
  virtual int read(std::uint8_t* out, int size) = 0;
  virtual std::int64_t seek(std::int64_t offset, int whence) = 0;
  virtual std::int64_t size() const = 0;
};

struct MemorySource final : Source {
  File file;
  std::size_t at = 0;
  explicit MemorySource(File bytes) : file(std::move(bytes)) {}

  int read(std::uint8_t* out, int size) override {
    const std::size_t have = file ? file->size() : 0;
    if (at >= have || size <= 0) return AVERROR_EOF;
    const std::size_t n = std::min(static_cast<std::size_t>(size), have - at);
    std::memcpy(out, file->data() + at, n);
    at += n;
    return static_cast<int>(n);
  }
  std::int64_t seek(std::int64_t offset, int whence) override {
    const std::int64_t n = static_cast<std::int64_t>(file ? file->size() : 0);
    if (whence & AVSEEK_SIZE) return n;
    whence &= ~AVSEEK_FORCE;
    if (whence != SEEK_SET && whence != SEEK_CUR && whence != SEEK_END) return AVERROR(EINVAL);
    const std::int64_t base = whence == SEEK_CUR ? static_cast<std::int64_t>(at) : whence == SEEK_END ? n : 0;
    std::int64_t to = 0;
    if (!add_checked(base, offset, to) || to < 0 || to > n) return AVERROR(EINVAL);
    at = static_cast<std::size_t>(to);
    return to;
  }
  std::int64_t size() const override { return static_cast<std::int64_t>(file ? file->size() : 0); }
};

struct PathSource final : Source {
  DiskFile file;
  std::int64_t limit = 0, at = 0;

  static std::unique_ptr<PathSource> make(const std::filesystem::path& p, std::uintmax_t max_bytes, std::string* why) {
    auto s = std::make_unique<PathSource>();
    if (!s->file.open(p)) {
      if (why) *why = "cannot be opened";
      return nullptr;
    }
    if (static_cast<std::uintmax_t>(s->file.size()) > max_bytes) {
      if (why) *why = "the file is too large";
      return nullptr;
    }
    s->limit = s->file.size();
    return s;
  }
  int read(std::uint8_t* out, int size) override {
    if (size <= 0 || at >= limit) return AVERROR_EOF;
    const auto n = file.read(at, out, static_cast<std::size_t>(std::min<std::int64_t>(size, limit - at)));
    if (n < 0) return AVERROR(EIO);
    if (n == 0) {  // it was cut short while it played
      limit = at;
      return AVERROR_EOF;
    }
    at += n;
    return static_cast<int>(n);
  }
  std::int64_t seek(std::int64_t offset, int whence) override {
    if (whence & AVSEEK_SIZE) return limit;
    whence &= ~AVSEEK_FORCE;
    if (whence != SEEK_SET && whence != SEEK_CUR && whence != SEEK_END) return AVERROR(EINVAL);
    const std::int64_t base = whence == SEEK_CUR ? at : whence == SEEK_END ? limit : 0;
    std::int64_t to = 0;
    if (!add_checked(base, offset, to) || to < 0 || to > limit) return AVERROR(EINVAL);
    at = to;
    return to;
  }
  std::int64_t size() const override { return limit; }
};

bool read_at(Source& src, std::int64_t at, std::uint8_t* out, int n) {
  if (at < 0 || n < 0 || at > src.size() || src.size() - at < n) return false;
  if (src.seek(at, SEEK_SET) != at) return false;
  int got = 0;
  while (got < n) {
    const int r = src.read(out + got, n - got);
    if (r <= 0) return false;
    got += r;
  }
  return true;
}

std::uint32_t le32(const std::uint8_t* p) {
  return static_cast<std::uint32_t>(p[0]) | static_cast<std::uint32_t>(p[1]) << 8 | static_cast<std::uint32_t>(p[2]) << 16 |
         static_cast<std::uint32_t>(p[3]) << 24;
}

bool id3_len(const std::uint8_t* h, std::int64_t& len, std::int64_t& total) {
  if (std::memcmp(h, "ID3", 3) != 0 || h[3] < 2 || h[3] > 4 || ((h[6] | h[7] | h[8] | h[9]) & 0x80) != 0) return false;
  len = static_cast<std::int64_t>(h[6]) << 21 | static_cast<std::int64_t>(h[7]) << 14 | static_cast<std::int64_t>(h[8]) << 7 | h[9];
  total = 10 + len + ((h[3] == 4 && (h[5] & 0x10) != 0) ? 10 : 0);
  return true;
}

// FFmpeg reads an ID3v2 tag or a whole metadata block before our decoder sees it; a claimed size must not become
// an allocation. These checks look only at header sizes and skip the payloads.
const char* scan_wav(Source& src, std::int64_t at) {
  std::uint8_t h[12];
  if (!read_at(src, at, h, 12) || std::memcmp(h + 8, "WAVE", 4) != 0) return nullptr;
  const bool big = std::memcmp(h, "RIFX", 4) == 0;
  if (!big && std::memcmp(h, "RIFF", 4) != 0 && std::memcmp(h, "RF64", 4) != 0 && std::memcmp(h, "BW64", 4) != 0)
    return nullptr;
  std::int64_t pos = at + 12, total_tags = 0;
  for (int n = 0;; ++n) {
    std::uint8_t c[8];
    if (!read_at(src, pos, c, 8)) break;
    if (n >= 4096) return "it has too many chunks";
    const std::uint32_t size = big ? (static_cast<std::uint32_t>(c[4]) << 24 | static_cast<std::uint32_t>(c[5]) << 16 |
                                      static_cast<std::uint32_t>(c[6]) << 8 | c[7])
                                   : le32(c + 4);
    const bool id3 = std::memcmp(c, "ID3 ", 4) == 0 || std::memcmp(c, "id3 ", 4) == 0;
    const bool tags = id3 || std::memcmp(c, "LIST", 4) == 0 || std::memcmp(c, "list", 4) == 0 || std::memcmp(c, "bext", 4) == 0;
    if (tags) {
      total_tags += size;
      if (size > kMaxTagBytes || total_tags > kMaxTagBytes) return "its tags are too large";
    }
    if (std::memcmp(c, "fmt ", 4) == 0 && size > (64u << 10)) return "its format header is too large";
    if (id3) {
      std::uint8_t ih[10];
      std::int64_t len = 0, total = 0;
      if (read_at(src, pos + 8, ih, 10) && id3_len(ih, len, total) && len > kMaxTagBytes) return "its tags are too large";
    }
    std::int64_t next = 0;
    if (!add_checked(pos + 8, static_cast<std::int64_t>(size) + (size & 1), next) || next <= pos || next > src.size()) break;
    pos = next;
  }
  return nullptr;
}

const char* scan_flac(Source& src, std::int64_t at) {
  std::int64_t pos = at + 4, total = 0;
  for (int n = 0;; ++n) {
    std::uint8_t h[4];
    if (!read_at(src, pos, h, 4)) break;
    if (n >= 512) return "it has too many metadata blocks";
    const int type = h[0] & 0x7f;
    const std::int64_t size = static_cast<std::int64_t>(h[1]) << 16 | static_cast<std::int64_t>(h[2]) << 8 | h[3];
    total += 4 + size;
    if (total > kMaxTagBytes) return "its tags are too large";
    std::int64_t next = 0;
    if (!add_checked(pos + 4, size, next) || next > src.size()) break;
    pos = next;
    if (type == 0 && n == 0 && size != 34) return nullptr;  // malformed streaminfo; FFmpeg rejects
    if (h[0] & 0x80) break;
  }
  return nullptr;
}

const char* scan_ogg(Source& src, std::int64_t at) {
  struct Stream {
    int packet = 0;
    std::int64_t length = 0;
  };
  std::map<std::uint32_t, Stream> streams;
  std::int64_t pos = at;
  for (int pages = 0;; ++pages) {
    std::uint8_t h[27];
    if (!read_at(src, pos, h, 27)) break;
    if (std::memcmp(h, "OggS", 4) != 0 || h[4] != 0) break;
    if (pages >= kMaxOggPages) return "it has too many pages";
    const int nsegs = h[26];
    std::uint8_t segs[255];
    if (nsegs > 0 && !read_at(src, pos + 27, segs, nsegs)) break;
    std::int64_t body = 0;
    for (int i = 0; i < nsegs; ++i) body += segs[i];
    const std::uint32_t serial = le32(h + 14);
    auto it = streams.find(serial);
    if (it == streams.end()) {
      if (static_cast<int>(streams.size()) >= kMaxStreams) return "it has too many streams";
      it = streams.emplace(serial, Stream{}).first;
    }
    for (int i = 0; i < nsegs; ++i) {
      Stream& s = it->second;
      s.length += segs[i];
      if (s.packet < 3 && s.length > kMaxTagBytes) return "its tags are too large";
      if (segs[i] < 255) {
        ++s.packet;
        s.length = 0;
      }
    }
    std::int64_t next = 0;
    if (!add_checked(pos + 27 + nsegs, body, next) || next <= pos || next > src.size()) break;
    pos = next;
  }
  return nullptr;
}

const char* prescan(Source& src) {
  std::int64_t pos = 0, total = 0;
  for (int tags = 0; tags < 8; ++tags) {
    std::uint8_t h[10];
    if (!read_at(src, pos, h, 10)) break;
    std::int64_t len = 0, size = 0;
    if (!id3_len(h, len, size)) break;
    total += size;
    if (len > kMaxTagBytes || total > kMaxTagBytes) return "its tags are too large";
    if (!add_checked(pos, size, pos) || pos > src.size()) break;
  }
  std::uint8_t magic[4];
  if (!read_at(src, pos, magic, 4)) return nullptr;
  if (std::memcmp(magic, "RIFF", 4) == 0 || std::memcmp(magic, "RIFX", 4) == 0 || std::memcmp(magic, "RF64", 4) == 0 ||
      std::memcmp(magic, "BW64", 4) == 0)
    return scan_wav(src, pos);
  if (std::memcmp(magic, "fLaC", 4) == 0) return scan_flac(src, pos);
  if (std::memcmp(magic, "OggS", 4) == 0) return scan_ogg(src, pos);
  return nullptr;
}

}  // namespace

struct Stream::State {
  File file;  // kept so rewind opens it again
  std::filesystem::path path;
  std::uintmax_t max_bytes = 0;
  bool from_path = false;
  std::unique_ptr<Source> src;
  AVIOContext* io = nullptr;
  AVFormatContext* format = nullptr;
  AVCodecContext* codec = nullptr;
  AVPacket* packet = nullptr;
  AVFrame* frame = nullptr;
  int stream = -1;
  bool drained = false;

  ~State() {
    av_frame_free(&frame);
    av_packet_free(&packet);
    avcodec_free_context(&codec);
    avformat_close_input(&format);
    if (io) av_freep(&io->buffer);
    avio_context_free(&io);
  }

  static int read_cb(void* self, std::uint8_t* out, int size) {
    auto& s = *static_cast<State*>(self);
    return s.src ? s.src->read(out, size) : AVERROR_EOF;
  }

  static std::int64_t seek_cb(void* self, std::int64_t offset, int whence) {
    auto& s = *static_cast<State*>(self);
    return s.src ? s.src->seek(offset, whence) : AVERROR(EINVAL);
  }

  const char* open_source(std::unique_ptr<Source> source) {
    src = std::move(source);
    if (!src || src->size() == 0) return "the file is empty";
    static const bool quiet = (av_log_set_level(AV_LOG_QUIET), true);  // a bad file is told in the mod's result
    (void)quiet;
    if (const char* why = prescan(*src)) return why;
    if (src->seek(0, SEEK_SET) != 0) return "it cannot be read";
    auto* buffer = static_cast<unsigned char*>(av_malloc(4096));
    io = buffer ? avio_alloc_context(buffer, 4096, 0, this, &read_cb, nullptr, &seek_cb) : nullptr;
    if (!io) {
      av_free(buffer);
      return "out of memory";
    }
    format = avformat_alloc_context();
    if (!format) return "out of memory";
    format->pb = io;
    format->max_streams = kMaxStreams;
    format->probesize = kProbeBytes;
    format->max_analyze_duration = kAnalyzeUs;
    format->max_probe_packets = kProbePackets;
    format->format_probesize = 1 << 16;
    // On failure avformat_open_input frees the context and nulls the pointer.
    constexpr const char* kNoSound = "it holds no sound GT Beyond can play (WAV PCM, Ogg Vorbis or FLAC)";
    if (avformat_open_input(&format, nullptr, nullptr, nullptr) < 0) return "it is not a WAV, Ogg Vorbis or FLAC file";
    // Before FFmpeg reads on to find out: of a WAV of no known format it keeps packets of a few bytes, hundreds of MB.
    if (std::all_of(format->streams, format->streams + format->nb_streams,
                    [](const AVStream* s) { return s->codecpar->codec_id == AV_CODEC_ID_NONE; }))
      return kNoSound;
    if (avformat_find_stream_info(format, nullptr) < 0) return "it is not a WAV, Ogg Vorbis or FLAC file";
    const AVCodec* decoder = nullptr;
    stream = av_find_best_stream(format, AVMEDIA_TYPE_AUDIO, -1, -1, &decoder, 0);
    if (stream < 0 || !decoder) return kNoSound;
    codec = avcodec_alloc_context3(decoder);
    packet = av_packet_alloc();
    frame = av_frame_alloc();
    if (!codec || !packet || !frame) return "out of memory";
    if (avcodec_parameters_to_context(codec, format->streams[stream]->codecpar) < 0) return "the file is damaged";
    if (codec->ch_layout.nb_channels < 1 || codec->ch_layout.nb_channels > 2) return "it must be mono or stereo";
    if (codec->sample_rate < 8000 || codec->sample_rate > 96000) return "its sample rate must be 8000 to 96000 Hz";
    if (avcodec_open2(codec, decoder, nullptr) < 0) return "the file is damaged";
    return nullptr;
  }

  static std::int16_t clip(float v) { return static_cast<std::int16_t>(std::clamp(v * 32767.0f, -32768.0f, 32767.0f)); }

  void append(std::vector<std::int16_t>& out) const {
    const auto fmt = static_cast<AVSampleFormat>(frame->format);
    const int channels = frame->ch_layout.nb_channels, bytes = av_get_bytes_per_sample(fmt);
    if (channels < 1 || channels > 2 || bytes <= 0 || frame->nb_samples < 0) return;
    const bool planar = av_sample_fmt_is_planar(fmt) != 0;
    const std::size_t base = out.size();
    out.resize(base + 2u * static_cast<std::size_t>(frame->nb_samples));
    for (int ch = 0; ch < 2; ++ch) {
      const int from = std::min(ch, channels - 1);
      const std::uint8_t* p = planar ? frame->extended_data[from] : frame->extended_data[0] + from * bytes;
      const int stride = planar ? bytes : bytes * channels;
      std::int16_t* to = out.data() + base + ch;
      for (int i = 0; i < frame->nb_samples; ++i, p += stride, to += 2) {
        switch (av_get_packed_sample_fmt(fmt)) {
          case AV_SAMPLE_FMT_U8: *to = static_cast<std::int16_t>((*p - 128) * 256); break;
          case AV_SAMPLE_FMT_S16: std::memcpy(to, p, 2); break;
          case AV_SAMPLE_FMT_S32: {
            std::int32_t v;
            std::memcpy(&v, p, 4);
            *to = static_cast<std::int16_t>(v >> 16);
            break;
          }
          case AV_SAMPLE_FMT_FLT: {
            float v;
            std::memcpy(&v, p, 4);
            *to = clip(v);
            break;
          }
          default: *to = 0;
        }
      }
    }
  }

  bool decode(std::vector<std::int16_t>& out) {
    for (;;) {
      const int got = avcodec_receive_frame(codec, frame);
      if (got == 0) {
        const std::size_t before = out.size();
        append(out);
        av_frame_unref(frame);
        if (out.size() != before) return true;
        continue;
      }
      if (got != AVERROR(EAGAIN) || drained) return false;
      if (av_read_frame(format, packet) < 0) {
        drained = true;
        avcodec_send_packet(codec, nullptr);
        continue;
      }
      if (packet->stream_index == stream) avcodec_send_packet(codec, packet);  // a bad packet is skipped
      av_packet_unref(packet);
    }
  }
};

Stream::Stream(std::unique_ptr<State> state) : s_(std::move(state)) {}
Stream::~Stream() = default;

std::unique_ptr<Stream> Stream::open(File file, std::string* why) {
  auto state = std::make_unique<State>();
  state->file = std::move(file);
  state->from_path = false;
  auto source = std::make_unique<MemorySource>(state->file);
  if (const char* error = state->open_source(std::move(source))) {
    if (why) *why = error;
    return nullptr;
  }
  return std::unique_ptr<Stream>(new Stream(std::move(state)));
}

std::unique_ptr<Stream> Stream::open(const std::filesystem::path& path, std::uintmax_t max_bytes, std::string* why) {
  auto source = PathSource::make(path, max_bytes, why);
  if (!source) return nullptr;
  if (source->size() == 0) {
    if (why) *why = "the file is empty";
    return nullptr;
  }
  auto state = std::make_unique<State>();
  state->path = path;
  state->max_bytes = max_bytes;
  state->from_path = true;
  if (const char* error = state->open_source(std::move(source))) {
    if (why) *why = error;
    return nullptr;
  }
  return std::unique_ptr<Stream>(new Stream(std::move(state)));
}

int Stream::rate() const { return s_->codec->sample_rate; }
double Stream::seconds() const {
  return s_->format->duration > 0 ? static_cast<double>(s_->format->duration) / AV_TIME_BASE : 0.0;
}
std::string Stream::tag(const char* name) const {
  // A WAV or FLAC keeps them for the file, an Ogg for its stream.
  const AVDictionaryEntry* e = av_dict_get(s_->format->metadata, name, nullptr, 0);
  if (!e) e = av_dict_get(s_->format->streams[s_->stream]->metadata, name, nullptr, 0);
  return e ? e->value : "";
}
bool Stream::read(std::vector<std::int16_t>& out) { return s_->decode(out); }

// In place: a file of the disk need not be there under its name any more, and is not scanned again.
bool Stream::rewind() {
  if (av_seek_frame(s_->format, s_->stream, 0, AVSEEK_FLAG_BACKWARD) < 0) return reopen();
  avcodec_flush_buffers(s_->codec);
  s_->drained = false;
  return true;
}

bool Stream::reopen() {
  auto next = std::make_unique<State>();
  next->file = s_->file;
  next->path = s_->path;
  next->max_bytes = s_->max_bytes;
  next->from_path = s_->from_path;
  std::unique_ptr<Source> source;
  if (next->from_path) {
    source = PathSource::make(next->path, next->max_bytes, nullptr);
    if (!source) return false;
  } else {
    source = std::make_unique<MemorySource>(next->file);
  }
  if (next->open_source(std::move(source))) return false;
  s_ = std::move(next);
  return true;
}

bool Stream::seek(double seconds) {
  if (!std::isfinite(seconds) || seconds < 0.0) return false;
  const AVStream* st = s_->format->streams[s_->stream];
  const double time_base = av_q2d(st->time_base);
  if (!(time_base > 0.0) || !std::isfinite(time_base)) return false;
  const double ticks = seconds / time_base;
  if (!std::isfinite(ticks) || ticks < -9.2e18 || ticks > 9.2e18) return false;
  const auto to = static_cast<std::int64_t>(ticks);
  if (av_seek_frame(s_->format, s_->stream, to, AVSEEK_FLAG_BACKWARD) < 0) {
    // A failed seek can leave FFmpeg's demuxer at the end; open again so the sound still plays.
    reopen();
    return false;
  }
  avcodec_flush_buffers(s_->codec);
  s_->drained = false;
  return true;
}

std::shared_ptr<const Clip> decode(File file, std::string* why) {
  auto stream = Stream::open(std::move(file), why);
  if (!stream) return nullptr;
  auto clip = std::make_shared<Clip>();
  clip->rate = stream->rate();
  const std::size_t most = 2u * static_cast<std::size_t>(clip->rate) * kMaxSoundSeconds;
  while (stream->read(clip->pcm)) {
    if (clip->pcm.size() > most) {
      if (why) *why = "a sound may be 60 seconds long; play longer ones as music";
      return nullptr;
    }
  }
  if (clip->pcm.empty()) {
    if (why) *why = "it holds no sound";
    return nullptr;
  }
  return clip;
}

void Mixer::free(Voice& v) {
  if (v.id == 0) return;
  v = Voice{};
  --busy_;
}

Mixer::Voice& Mixer::take() {
  Voice* oldest = nullptr;
  for (Voice& v : voices_) {
    if (v.id == 0) {
      ++busy_;
      return v;
    }
    if (!v.is_music && (!oldest || v.id < oldest->id)) oldest = &v;
  }
  Voice& v = oldest ? *oldest : voices_[0];
  v = Voice{};
  return v;
}

int Mixer::play(std::shared_ptr<const Clip> clip, float volume, int owner) {
  Voice& v = take();
  v.id = ++next_id_;
  v.owner = owner;
  v.volume = std::clamp(volume, 0.0f, 1.0f);
  v.step = static_cast<double>(clip->rate) / kRate;
  v.clip = std::move(clip);
  return v.id;
}

void Mixer::fade_out(Voice& v, int fade_ms) {
  v.stopping = true;
  v.fade_step = fade_ms > 0 ? -v.fade / (static_cast<float>(fade_ms) * kRate / 1000.0f) : -1.0f;
}

int Mixer::music(std::unique_ptr<Stream> stream, bool loop, int fade_ms, float volume, int owner) {
  stop_music(fade_ms);
  Voice& v = take();
  v.id = ++next_id_;
  v.owner = owner;
  v.is_music = true;
  v.loop = loop;
  v.volume = std::clamp(volume, 0.0f, 1.0f);
  v.step = static_cast<double>(stream->rate()) / kRate;
  v.stream = std::move(stream);
  paused_ = false;
  if (fade_ms > 0) {
    v.fade = 0.0f;
    v.fade_step = 1.0f / (static_cast<float>(fade_ms) * kRate / 1000.0f);
  }
  return v.id;
}

bool Mixer::stop(int id) {
  for (Voice& v : voices_) {
    if (id > 0 && v.id == id && !v.is_music) {
      free(v);
      return true;
    }
  }
  return false;
}

void Mixer::stop_music(int fade_ms) {
  for (Voice& v : voices_) {
    if (v.id == 0 || !v.is_music) continue;
    if (fade_ms <= 0) free(v);
    else fade_out(v, fade_ms);
  }
}

void Mixer::seek_music(double seconds) {
  if (!std::isfinite(seconds) || seconds < 0.0) return;
  for (Voice& v : voices_) {
    if (v.id == 0 || !v.is_music || v.stopping) continue;
    if (!v.stream->seek(seconds)) return;
    v.window.clear();
    v.pos = 0.0;
    v.played = static_cast<std::size_t>(std::min(seconds, 1e9) * kRate);
  }
}

double Mixer::music_position() const {
  for (const Voice& v : voices_)
    if (v.id != 0 && v.is_music && !v.stopping) return static_cast<double>(v.played) / kRate;
  return 0.0;
}

double Mixer::music_seconds() const {
  for (const Voice& v : voices_)
    if (v.id != 0 && v.is_music && !v.stopping) return v.stream->seconds();
  return 0.0;
}

void Mixer::stop_owner(int owner) {
  for (Voice& v : voices_)
    if (v.id != 0 && v.owner == owner) free(v);
}

void Mixer::stop_all() {
  for (Voice& v : voices_) free(v);
}

void Mixer::set_gains(float sounds, float music) {
  sound_gain_ = std::clamp(sounds, 0.0f, 1.0f);
  music_gain_ = std::clamp(music, 0.0f, 1.5f);  // the output saturates
}

bool Mixer::music_playing() const {
  return std::any_of(voices_.begin(), voices_.end(), [](const Voice& v) {
    return v.id != 0 && v.is_music && !v.stopping;
  });
}

int Mixer::music_owner() const {
  for (const Voice& v : voices_)
    if (v.id != 0 && v.is_music && !v.stopping) return v.owner;
  return -1;
}

void Mixer::mix(std::int16_t* out, std::size_t frames) {
  if (busy_ == 0) return;
  for (Voice& v : voices_) {
    if (v.id == 0 || (v.is_music && paused_)) continue;
    const float gain = v.volume * (v.is_music ? music_gain_ : sound_gain_);
    bool ended = false, rewound = false;
    for (std::size_t i = 0; i < frames; ++i) {
      const std::vector<std::int16_t>& pcm = v.stream ? v.window : v.clip->pcm;
      auto at = static_cast<std::size_t>(v.pos);
      if (at + 1 >= pcm.size() / 2) {
        if (v.stream) {
          if (at > 0) {  // drop what has been played
            const std::size_t drop = std::min(at, v.window.size() / 2);
            v.window.erase(v.window.begin(), v.window.begin() + static_cast<std::ptrdiff_t>(2 * drop));
            v.pos -= static_cast<double>(drop);
            at -= drop;
          }
          while (at + 1 >= v.window.size() / 2) {
            if (v.stream->read(v.window)) {
              rewound = false;
              continue;
            }
            // Its end: from the start again, once per block without sound in between.
            if (!v.loop || rewound || !v.stream->rewind()) break;
            rewound = true;
            v.played = 0;
          }
        }
        if (at >= pcm.size() / 2) {
          if (v.clip && v.loop) {
            v.pos = 0.0;
            at = 0;
          } else {
            ended = true;
            break;
          }
        }
      }
      const std::size_t next = at + 1 < pcm.size() / 2 ? at + 1 : at;
      const float part = static_cast<float>(v.pos - static_cast<double>(at));
      const float g = gain * v.fade;
      for (int ch = 0; ch < 2; ++ch) {
        const float a = pcm[2 * at + ch], b = pcm[2 * next + ch];
        const int sum = out[2 * i + ch] + static_cast<int>(std::lrint((a + (b - a) * part) * g));
        out[2 * i + ch] = static_cast<std::int16_t>(std::clamp(sum, -32768, 32767));
      }
      v.pos += v.step;
      ++v.played;
      if (v.fade_step != 0.0f) {
        v.fade += v.fade_step;
        if (v.fade >= 1.0f) {
          v.fade = 1.0f;
          v.fade_step = 0.0f;
        } else if (v.fade <= 0.0f) {
          ended = true;
          break;
        }
      }
    }
    if (ended) free(v);
  }
}

}  // namespace gt::sound
