#include "mod/sound_mixer.hpp"

#include <algorithm>
#include <cmath>
#include <cstring>

extern "C" {
#include <libavcodec/avcodec.h>
#include <libavformat/avformat.h>
#include <libavutil/mem.h>
}

namespace gt::sound {

struct Stream::State {
  File file;
  std::size_t at = 0;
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

  static int read(void* self, std::uint8_t* out, int size) {
    auto& s = *static_cast<State*>(self);
    const std::size_t n = std::min(static_cast<std::size_t>(size), s.file->size() - s.at);
    if (n == 0) return AVERROR_EOF;
    std::memcpy(out, s.file->data() + s.at, n);
    s.at += n;
    return static_cast<int>(n);
  }

  static std::int64_t seek(void* self, std::int64_t offset, int whence) {
    auto& s = *static_cast<State*>(self);
    const auto size = static_cast<std::int64_t>(s.file->size());
    if (whence & AVSEEK_SIZE) return size;
    whence &= ~AVSEEK_FORCE;
    const std::int64_t to = offset + (whence == SEEK_CUR ? static_cast<std::int64_t>(s.at) : whence == SEEK_END ? size : 0);
    if (to < 0 || to > size) return AVERROR(EINVAL);
    s.at = static_cast<std::size_t>(to);
    return to;
  }

  const char* open(File bytes) {
    static const bool quiet = (av_log_set_level(AV_LOG_QUIET), true);  // a bad file is told in the mod's result
    (void)quiet;
    file = std::move(bytes);
    if (!file || file->empty()) return "the file is empty";
    auto* buffer = static_cast<unsigned char*>(av_malloc(4096));
    io = buffer ? avio_alloc_context(buffer, 4096, 0, this, &read, nullptr, &seek) : nullptr;
    if (!io) {
      av_free(buffer);
      return "out of memory";
    }
    format = avformat_alloc_context();
    if (!format) return "out of memory";
    format->pb = io;
    // On failure avformat_open_input frees the context and nulls the pointer.
    if (avformat_open_input(&format, nullptr, nullptr, nullptr) < 0 || avformat_find_stream_info(format, nullptr) < 0)
      return "it is not a WAV or Ogg Vorbis file";
    const AVCodec* decoder = nullptr;
    stream = av_find_best_stream(format, AVMEDIA_TYPE_AUDIO, -1, -1, &decoder, 0);
    if (stream < 0 || !decoder) return "it holds no sound GT Beyond can play (WAV PCM or Ogg Vorbis)";
    codec = avcodec_alloc_context3(decoder);
    packet = av_packet_alloc();
    frame = av_frame_alloc();
    if (!codec || !packet || !frame) return "out of memory";
    if (avcodec_parameters_to_context(codec, format->streams[stream]->codecpar) < 0 || avcodec_open2(codec, decoder, nullptr) < 0)
      return "the file is damaged";
    if (codec->ch_layout.nb_channels < 1 || codec->ch_layout.nb_channels > 2) return "it must be mono or stereo";
    if (codec->sample_rate < 8000 || codec->sample_rate > 96000) return "its sample rate must be 8000 to 96000 Hz";
    return nullptr;
  }

  static std::int16_t clip(float v) { return static_cast<std::int16_t>(std::clamp(v * 32767.0f, -32768.0f, 32767.0f)); }

  void append(std::vector<std::int16_t>& out) const {
    const auto fmt = static_cast<AVSampleFormat>(frame->format);
    const int channels = frame->ch_layout.nb_channels, bytes = av_get_bytes_per_sample(fmt);
    if (channels < 1 || channels > 2) return;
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
  if (const char* error = state->open(std::move(file))) {
    if (why) *why = error;
    return nullptr;
  }
  return std::unique_ptr<Stream>(new Stream(std::move(state)));
}

int Stream::rate() const { return s_->codec->sample_rate; }
bool Stream::read(std::vector<std::int16_t>& out) { return s_->decode(out); }

bool Stream::rewind() {
  auto state = std::make_unique<State>();
  if (state->open(s_->file)) return false;
  s_ = std::move(state);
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

void Mixer::stop_owner(int owner) {
  for (Voice& v : voices_)
    if (v.id != 0 && v.owner == owner) free(v);
}

void Mixer::stop_all() {
  for (Voice& v : voices_) free(v);
}

void Mixer::set_gains(float sounds, float music) {
  sound_gain_ = std::clamp(sounds, 0.0f, 1.0f);
  music_gain_ = std::clamp(music, 0.0f, 1.0f);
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
    if (v.id == 0) continue;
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
