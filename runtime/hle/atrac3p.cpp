#include "hle/atrac3p.hpp"

extern "C" {
#include <libavcodec/avcodec.h>
#include <libavutil/channel_layout.h>
}

#include <algorithm>
#include <cmath>
#include <cstring>

namespace gt::hle {
namespace {

constexpr std::uint32_t kDecoderDelay = 368;  // samples the codec adds in front, besides the offset in the fact chunk

std::uint32_t load32(const std::uint8_t *p) {
    std::uint32_t v;
    std::memcpy(&v, p, 4);
    return v;
}
std::uint16_t load16(const std::uint8_t *p) {
    std::uint16_t v;
    std::memcpy(&v, p, 2);
    return v;
}

}  // namespace

void Atrac3pDecoder::Close::operator()(AVCodecContext *c) const { avcodec_free_context(&c); }
void Atrac3pDecoder::Close::operator()(AVPacket *p) const { av_packet_free(&p); }
void Atrac3pDecoder::Close::operator()(AVFrame *f) const { av_frame_free(&f); }

bool Atrac3pDecoder::open(std::uint32_t channels, std::uint32_t rate, std::uint32_t frame_bytes) {
    codec_.reset(avcodec_alloc_context3(avcodec_find_decoder(AV_CODEC_ID_ATRAC3P)));
    av_channel_layout_default(&codec_->ch_layout, static_cast<int>(channels));
    codec_->sample_rate = static_cast<int>(rate);
    codec_->block_align = static_cast<int>(frame_bytes);
    if (avcodec_open2(codec_.get(), codec_->codec, nullptr) < 0) {
        codec_.reset();
        return false;
    }
    packet_.reset(av_packet_alloc());
    frame_.reset(av_frame_alloc());
    return true;
}

bool Atrac3pDecoder::decode(const std::uint8_t *frame, std::int16_t (&out)[2 * kFrameSamples]) {
    packet_->data = const_cast<std::uint8_t *>(frame);  // not reference counted, so the codec takes a copy
    packet_->size = codec_->block_align;
    if (avcodec_send_packet(codec_.get(), packet_.get()) != 0 || avcodec_receive_frame(codec_.get(), frame_.get()) != 0) {
        std::memset(out, 0, sizeof out);
        return false;
    }
    for (int c = 0; c < 2; ++c) {
        const int source = std::min(c, codec_->ch_layout.nb_channels - 1);
        const auto *plane = reinterpret_cast<const float *>(frame_->extended_data[source]);
        for (std::uint32_t i = 0; i < kFrameSamples; ++i)
            out[2 * i + c] = static_cast<std::int16_t>(std::clamp(std::lrint(plane[i] * 32768.0f), -32768l, 32767l));
    }
    return true;
}

void PsmfAudio::feed(const std::uint8_t *data, std::size_t size) {
    // Program stream: pack headers and packets (start code, id, 16-bit length); sound is private stream 1.
    for (std::size_t at = 0; at + 6 <= size;) {
        const std::uint8_t *p = data + at;
        if (p[0] != 0 || p[1] != 0 || p[2] != 1) {
            ++at;
            continue;
        }
        if (p[3] == 0xBA) {
            at += 14;
            continue;
        }
        const std::size_t end = at + 6 + (static_cast<std::size_t>(p[4]) << 8 | p[5]);
        const std::size_t payload = at + 9 + (at + 8 < size ? p[8] : 0) + 4;  // after the PES header and the private one
        if (p[3] == 0xBD && end <= size && payload <= end) stream_.insert(stream_.end(), data + payload, data + end);
        at = end;
    }
}

bool PsmfAudio::decode(std::int16_t (&out)[2 * Atrac3pDecoder::kFrameSamples]) {
    // Each frame has an 8-byte header: 0F D0, then 6 bits of channels and 10 bits of size in 8-byte units, minus one.
    if (stream_.size() < 8 || stream_[0] != 0x0F || stream_[1] != 0xD0) return false;
    const std::uint32_t bytes = ((stream_[2] & 3u) << 8 | stream_[3]) * 8 + 8;
    if (stream_.size() < 8 + bytes) return false;
    if (!decoder_.is_open() && !decoder_.open(stream_[2] >> 2 & 7u, 44100, bytes)) return false;
    decoder_.decode(stream_.data() + 8, out);
    stream_.erase(stream_.begin(), stream_.begin() + 8 + bytes);
    return true;
}

Atrac3p::Error Atrac3p::open(const std::uint8_t *riff, std::uint32_t size) {
    *this = {};
    if (size < 12 || std::memcmp(riff, "RIFF", 4) != 0 || std::memcmp(riff + 8, "WAVE", 4) != 0) return kUnknownFormat;
    std::uint32_t channels = 0, rate = 0, data_size = 0, offset = 0;
    for (std::uint32_t at = 12; data_ == 0;) {
        if (at + 8 > size) return kReadTooSmall;
        const std::uint8_t *chunk = riff + at + 8;
        const std::uint32_t bytes = load32(riff + at + 4);
        if (std::memcmp(riff + at, "data", 4) == 0) {
            data_ = at + 8;
            data_size = bytes;
            break;
        }
        if (bytes > size - at - 8) return kReadTooSmall;
        if (std::memcmp(riff + at, "fmt ", 4) == 0 && bytes >= 16) {
            if (load16(chunk) != 0xFFFE) return kUnknownFormat;  // ATRAC3plus is WAVE_FORMAT_EXTENSIBLE
            channels = load16(chunk + 2);
            rate = load32(chunk + 4);
            block_ = load16(chunk + 12);
        } else if (std::memcmp(riff + at, "fact", 4) == 0 && bytes >= 4) {
            total_ = load32(chunk);
            if (bytes >= 8) offset = load32(chunk + 4);
        } else if (std::memcmp(riff + at, "smpl", 4) == 0 && bytes >= 52 && load32(chunk + 28) != 0) {
            loop_start_ = static_cast<std::int32_t>(load32(chunk + 44));
            loop_end_ = static_cast<std::int32_t>(load32(chunk + 48));
        }
        at += 8 + bytes + (bytes & 1);
    }
    if (block_ == 0 || channels < 1 || channels > 2 || total_ == 0) return kUnknownFormat;
    if (offset == 0) offset = kFrameSamples;
    if (loop_end_ >= 0) {
        loop_start_ -= static_cast<std::int32_t>(offset);
        loop_end_ -= static_cast<std::int32_t>(offset);
    }
    skip_ = offset + kDecoderDelay;

    if (!decoder_.open(channels, rate, block_)) return kUnknownFormat;

    capacity_ = size;
    file_.resize(data_ + data_size);
    file_offset_ = std::min(size, data_ + data_size);
    std::memcpy(file_.data(), riff, file_offset_);
    written_ = file_offset_;
    read_ = data_;
    return kOk;
}

std::uint32_t Atrac3p::next_samples() const {
    const std::uint32_t end = looping() ? static_cast<std::uint32_t>(loop_end_) + 1 : total_;
    return std::min(kFrameSamples - (position_ + skip_) % kFrameSamples, end - std::min(position_, end));
}

Atrac3p::Error Atrac3p::decode(std::int16_t *out, std::uint32_t &samples, bool &finished) {
    finished = false;
    samples = next_samples();
    if (samples == 0) {
        finished = true;
        return kAllDecoded;
    }
    if (other_) {
        other_->read(out, samples);
        position_ += samples;
        if (looping() && position_ > static_cast<std::uint32_t>(loop_end_)) {
            position_ = 0;
            other_->rewind();
            if (loops_ > 0) --loops_;
        }
        finished = next_samples() == 0;
        return kOk;
    }
    const std::uint32_t start = position_ + skip_, wanted = start / kFrameSamples;
    // The first call and a loop start in the middle of the file: the frames before it only warm the decoder up.
    const std::uint32_t frames = wanted + 1 - std::min(next_frame_, wanted + 1);
    if (streamed() && written_ - read_ < static_cast<std::uint64_t>(frames) * block_) {
        samples = 0;
        return kNoData;
    }
    for (; next_frame_ <= wanted; ++next_frame_) {
        const std::size_t at = data_ + static_cast<std::size_t>(next_frame_) * block_;
        if (at + block_ <= file_.size()) decoder_.decode(file_.data() + at, pcm_);
        else std::memset(pcm_, 0, sizeof pcm_);
    }
    read_ += static_cast<std::uint64_t>(frames) * block_;
    std::memcpy(out, pcm_ + start % kFrameSamples * 2, samples * 4);
    position_ += samples;
    if (looping() && position_ > static_cast<std::uint32_t>(loop_end_)) {
        position_ = static_cast<std::uint32_t>(loop_start_);
        read_ += file_.size() - (data_ + static_cast<std::size_t>(next_frame_) * block_);  // unused tail
        next_frame_ = (loop_file_offset() - data_) / block_;
        if (loops_ > 0) --loops_;
    }
    finished = next_samples() == 0;
    return kOk;
}

void Atrac3p::replace(std::unique_ptr<Pcm> other) {
    other_ = std::move(other);
    total_ = other_->samples();
    skip_ = 0;
    if (loop_end_ >= 0) loop_start_ = 0, loop_end_ = static_cast<std::int32_t>(total_) - 1;
    capacity_ = static_cast<std::uint32_t>(file_.size());  // not streamed()
}

Atrac3p::Error Atrac3p::set_loops(std::int32_t loops) {
    if (loop_end_ < 0) return kNoLoop;
    loops_ = loops;
    return kOk;
}

std::uint32_t Atrac3p::loop_file_offset() const {
    const std::uint32_t frame = (static_cast<std::uint32_t>(loop_start_) + skip_) / kFrameSamples;
    return data_ + (frame - std::min(frame, 2u)) * block_;
}

std::int32_t Atrac3p::remaining_frames() const {
    if (!streamed()) return -1;
    if (file_offset_ == file_.size() && !looping()) return -2;
    return static_cast<std::int32_t>((written_ - read_) / block_);
}

Atrac3p::Request Atrac3p::request() const {
    if (!streamed()) return {0, 0, 0};
    std::uint32_t from = file_offset_;
    if (from == file_.size()) {
        if (!looping()) return {0, 0, 0};
        from = loop_file_offset();
    }
    const auto free = static_cast<std::uint32_t>(capacity_ - (written_ - read_));
    const auto at = static_cast<std::uint32_t>(written_ % capacity_);
    return {at, std::min({free, capacity_ - at, static_cast<std::uint32_t>(file_.size()) - from}), from};
}

Atrac3p::Error Atrac3p::add(const std::uint8_t *data, std::uint32_t bytes) {
    if (!streamed()) return kAllDataInMemory;
    const Request r = request();
    if (bytes > r.bytes) return kAddTooBig;
    std::memcpy(file_.data() + r.file_offset, data, bytes);
    file_offset_ = r.file_offset + bytes;
    written_ += bytes;
    return kOk;
}

}  // namespace gt::hle
