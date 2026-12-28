// One ATRAC3plus RIFF file behind a sceAtrac ID (MIT): sample positions, looping, the state of the game's
// stream buffer, and decoding through the dynamically linked FFmpeg libavcodec (LGPL, EX-45).
//
// Sample counts and return values follow results recorded on a real PSP (pspautotests tests/audio/atrac).
#pragma once

#include <cstddef>
#include <cstdint>
#include <memory>
#include <vector>

#include "hle/pcm.hpp"

struct AVCodecContext;
struct AVPacket;
struct AVFrame;

namespace gt::hle {

// The codec alone: frames of a fixed size in, 2048 interleaved stereo samples out (mono plays on both sides).
class Atrac3pDecoder {
public:
    static constexpr std::uint32_t kFrameSamples = 2048;

    bool open(std::uint32_t channels, std::uint32_t rate, std::uint32_t frame_bytes);
    bool is_open() const { return codec_ != nullptr; }
    bool decode(const std::uint8_t *frame, std::int16_t (&out)[2 * kFrameSamples]);  // silence when the frame is bad

private:
    struct Close {
        void operator()(AVCodecContext *c) const;
        void operator()(AVPacket *p) const;
        void operator()(AVFrame *f) const;
    };
    std::unique_ptr<AVCodecContext, Close> codec_;
    std::unique_ptr<AVPacket, Close> packet_;
    std::unique_ptr<AVFrame, Close> frame_;
};

// The sound of a PSMF movie: takes the program stream as the game feeds it, hands out decoded frames.
class PsmfAudio {
public:
    void feed(const std::uint8_t *data, std::size_t size);  // whole 2048-byte packs
    bool decode(std::int16_t (&out)[2 * Atrac3pDecoder::kFrameSamples]);  // false when no complete frame has arrived

private:
    std::vector<std::uint8_t> stream_;  // elementary stream not decoded yet
    Atrac3pDecoder decoder_;
};

class Atrac3p {
public:
    static constexpr std::uint32_t kFrameSamples = Atrac3pDecoder::kFrameSamples;

    // sceAtrac error codes (pspsdk pspatrac3.h)
    enum Error : std::uint32_t {
        kOk = 0,
        kBadId = 0x80630005u,
        kUnknownFormat = 0x80630006u,
        kAllDataInMemory = 0x80630009u,
        kReadTooSmall = 0x80630011u,
        kAddTooBig = 0x80630018u,
        kNoLoop = 0x80630021u,
        kNoData = 0x80630023u,
        kAllDecoded = 0x80630024u,
    };

    // riff holds the first `size` bytes of the file, which is also the capacity of the game's buffer.
    Error open(const std::uint8_t *riff, std::uint32_t size);

    // Decodes up to one frame of interleaved stereo (kFrameSamples * 2 values) into out.
    Error decode(std::int16_t *out, std::uint32_t &samples, bool &finished);
    Error set_loops(std::int32_t loops);  // -1 = forever
    // Right after open(): `other` plays in the file's place, at its own length, looped as a whole where the file
    // loops. The game is told all of it is in memory, so it reads no more of the file.
    void replace(std::unique_ptr<Pcm> other);

    std::uint32_t next_samples() const;         // length of the next decode, 0 at the end
    std::int32_t end_sample() const { return static_cast<std::int32_t>(total_) - 1; }
    std::int32_t loop_start() const { return loop_start_; }  // -1 without a loop
    std::int32_t loop_end() const { return loop_end_; }
    std::int32_t remaining_frames() const;      // -1 whole file in memory, -2 rest of the file buffered

    // Where the game may put more of the file: offset in its buffer, room there, and file offset to read from.
    struct Request {
        std::uint32_t buffer_offset, bytes, file_offset;
    };
    Request request() const;
    Error add(const std::uint8_t *data, std::uint32_t bytes);  // the bytes of request()

private:
    bool streamed() const { return file_.size() > capacity_; }
    bool looping() const { return loops_ != 0; }
    std::uint32_t loop_file_offset() const;  // where a loop resumes reading: two frames early, to warm the decoder up

    std::vector<std::uint8_t> file_;  // what has arrived so far; the game's buffer only paces the reading
    std::uint32_t data_ = 0, block_ = 0, capacity_ = 0;
    std::uint32_t total_ = 0, skip_ = 0;
    std::int32_t loop_start_ = -1, loop_end_ = -1, loops_ = 0;

    std::uint32_t position_ = 0;     // next sample
    std::uint32_t next_frame_ = 0;   // the frame the decoder expects
    std::uint64_t written_ = 0, read_ = 0;  // stream bytes put into and taken from the game's buffer
    std::uint32_t file_offset_ = 0;  // next file byte the game has to supply; file size when done

    Atrac3pDecoder decoder_;
    std::int16_t pcm_[2 * kFrameSamples]{};  // the frame before next_frame_
    std::unique_ptr<Pcm> other_;
};

}  // namespace gt::hle
