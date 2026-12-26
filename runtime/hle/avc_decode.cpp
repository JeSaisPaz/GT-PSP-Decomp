// H.264/AVC decoder for the sceMpeg HLE (MIT).
//
// Demuxes the PSMF MPEG-2 program stream (video stream id 0xE0) and decodes
// H.264 with dynamically linked FFmpeg libavcodec (LGPL). Output is RGBA8888
// with the PSP movie layout: width x height picture, row stride frame_width
// pixels, alpha byte zeroed (same layout as sceMpegAvcDecode / PPSSPP's
// writeVideoLineRGBA). YUV->RGB currently uses libswscale with the same
// range/format settings as the PPSSPP reference; the PSP Media Engine's
// exact CSC is still provisional.
#include "hle/avc_decode.hpp"

extern "C" {
#include <libavcodec/avcodec.h>
#include <libavutil/frame.h>
#include <libswscale/swscale.h>
}

#include <algorithm>
#include <cstring>
#include <deque>
#include <string>
#include <vector>

struct GtAvcDecoder {
    AVCodecContext *codec = nullptr;
    AVCodecParserContext *parser = nullptr;
    AVFrame *frame = nullptr;
    SwsContext *sws = nullptr;
    int sws_src_w = 0;
    int sws_src_h = 0;
    int sws_src_fmt = -1;
    int sws_dst_w = 0;
    int sws_dst_h = 0;

    // Input MPEG-PS bytes not yet parsed (queue_[head_]..end).
    std::vector<uint8_t> queue_;
    size_t head_ = 0;
    uint64_t total_fed_ = 0;
    uint64_t total_consumed_ = 0;

    // Parsed H.264 access units waiting to be sent to libavcodec.
    std::deque<AVPacket *> pending_;

    bool flush_input_ = false;
    bool parser_flushed_ = false;
    bool codec_eof_sent_ = false;
    bool finished_ = false;
    bool fatal_ = false;

    uint32_t cfg_width_ = 0;
    uint32_t cfg_height_ = 0;
    uint32_t frame_width_ = 0;
    std::vector<uint8_t> rgba_;
    uint32_t out_width_ = 0;
    uint32_t out_height_ = 0;
    int64_t last_pts_ = 0;
    std::string error_;

    ~GtAvcDecoder() {
        while (!pending_.empty()) {
            AVPacket *pkt = pending_.front();
            pending_.pop_front();
            av_packet_free(&pkt);
        }
        if (sws != nullptr) sws_freeContext(sws);
        if (frame != nullptr) av_frame_free(&frame);
        if (parser != nullptr) av_parser_close(parser);
        if (codec != nullptr) avcodec_free_context(&codec);
    }

    void set_error(const char *msg) {
        if (error_.empty()) error_ = msg;
    }

    size_t unread() const { return queue_.size() - head_; }
    const uint8_t *data() const { return queue_.data() + head_; }

    void compact() {
        if (head_ == 0) return;
        if (head_ == queue_.size()) {
            queue_.clear();
            head_ = 0;
            return;
        }
        if (head_ >= (1u << 20) || head_ * 2u >= queue_.size()) {
            queue_.erase(queue_.begin(), queue_.begin() + static_cast<std::ptrdiff_t>(head_));
            head_ = 0;
        }
    }

    void advance(size_t n) {
        const size_t unread_now = unread();
        if (n > unread_now) n = unread_now;
        head_ += n;
        total_consumed_ += n;
        compact();
    }
};

namespace {

uint16_t read_be16(const uint8_t *p) {
    return static_cast<uint16_t>((static_cast<uint16_t>(p[0]) << 8u) | p[1]);
}

int64_t parse_pes_timestamp(const uint8_t *p) {
    // 33-bit PTS/DTS field in 5 bytes (MPEG-2 PES).
    return (static_cast<int64_t>((p[0] >> 1u) & 0x07u) << 30) |
           (static_cast<int64_t>(p[1]) << 22) |
           (static_cast<int64_t>((p[2] >> 1u) & 0x7Fu) << 15) |
           (static_cast<int64_t>(p[3]) << 7) |
           static_cast<int64_t>(p[4] >> 1u);
}

void queue_packet(GtAvcDecoder *d, const uint8_t *data, int size, int64_t pts, int64_t dts) {
    if (size <= 0) return;
    AVPacket *pkt = av_packet_alloc();
    if (pkt == nullptr) {
        d->set_error("av_packet_alloc failed");
        d->fatal_ = true;
        return;
    }
    if (av_new_packet(pkt, size) < 0) {
        av_packet_free(&pkt);
        d->set_error("av_new_packet failed");
        d->fatal_ = true;
        return;
    }
    std::memcpy(pkt->data, data, static_cast<std::size_t>(size));
    pkt->pts = pts;
    pkt->dts = dts;
    pkt->stream_index = 0;
    d->pending_.push_back(pkt);
}

// Feed H.264 elementary-stream bytes (one PES payload) to the FFmpeg parser.
void feed_h264(GtAvcDecoder *d, const uint8_t *data, int size, int64_t pts, int64_t dts) {
    if (size <= 0 || d->parser == nullptr) return;
    const uint8_t *const base = data;
    const int64_t base_pos = static_cast<int64_t>(d->total_consumed_);
    const uint8_t *cur = data;
    int left = size;
    int64_t cur_pts = pts;
    int64_t cur_dts = dts;
    while (left > 0) {
        uint8_t *out = nullptr;
        int out_size = 0;
        const int64_t pos = base_pos + static_cast<int64_t>(cur - base);
        const int used = av_parser_parse2(d->parser, d->codec, &out, &out_size,
                                          cur, left, cur_pts, cur_dts, pos);
        if (used < 0) {
            // Skip a corrupt PES payload rather than wedging the demuxer.
            return;
        }
        if (out_size > 0) {
            queue_packet(d, out, out_size, d->parser->pts, d->parser->dts);
        }
        if (used > 0) {
            cur += used;
            left -= used;
            // Only the first chunk of a PES carries its timestamp; further
            // pieces are continuations (the parser keeps the AU timestamp).
            cur_pts = AV_NOPTS_VALUE;
            cur_dts = AV_NOPTS_VALUE;
        } else if (out_size == 0) {
            return;
        }
        // used == 0 with out_size > 0: the parser emitted a buffered AU and
        // still needs this input; retry with the same cur/left/pts.
        if (left == 0) return;
    }
}

// Parse at most one MPEG-PS container element from the head of the queue.
// Returns 1 if progress was made (bytes consumed or packets queued),
// 0 if more input bytes are needed, -1 on fatal error.
int parse_ps_one(GtAvcDecoder *d) {
    if (d->unread() == 0) return 0;

    // Locate the next start code (00 00 01). Wait while a short tail could
    // still turn into one as more bytes arrive.
    const uint8_t *p = d->data();
    size_t n = d->unread();
    size_t skip = 0;
    while (skip + 4u <= n) {
        if (p[skip] == 0x00 && p[skip + 1] == 0x00 && p[skip + 2] == 0x01) break;
        ++skip;
    }
    if (skip > 0) {
        d->advance(skip);
        if (d->unread() < 4u) return 0;
        p = d->data();
        n = d->unread();
        if (!(p[0] == 0x00 && p[1] == 0x00 && p[2] == 0x01)) return 0;
    }
    if (n < 4u) return 0;

    const uint8_t code = p[3];
    if (code == 0xBAu) {  // pack header
        if (n < 5u) return 0;
        const size_t pack_len = ((p[4] & 0xC0u) == 0x40u) ? 14u : 12u;
        if (n < pack_len) return 0;
        d->advance(pack_len);
        return 1;
    }
    if (code == 0xB9u) {  // program end code
        d->advance(4u);
        return 1;
    }
    if (code == 0xBBu || code == 0xBCu || code == 0xBEu || code == 0xBFu ||
        code == 0xBDu || (code >= 0xE0u && code <= 0xEFu)) {
        if (n < 6u) return 0;
        const size_t len = read_be16(p + 4);
        const size_t total = 6u + len;
        if (n < total) return 0;
        if (code >= 0xE0u && code <= 0xEFu && len >= 3u) {
            const uint8_t *payload = nullptr;
            size_t payload_len = 0;
            int64_t pts = AV_NOPTS_VALUE;
            int64_t dts = AV_NOPTS_VALUE;
            const uint8_t *pes = p + 6;  // PES body (after 6-byte start + length)
            if ((pes[0] & 0xC0u) == 0x80u) {
                // MPEG-2 PES header.
                if (len >= 3u) {
                    const uint8_t flags = pes[1];
                    const size_t hlen = pes[2];
                    if (3u + hlen <= len) {
                        if ((flags & 0x80u) != 0u && hlen >= 5u) {
                            pts = parse_pes_timestamp(pes + 3);
                        }
                        if ((flags & 0x40u) != 0u && hlen >= 10u) {
                            dts = parse_pes_timestamp(pes + 8);
                        }
                        payload = pes + 3u + hlen;
                        payload_len = len - 3u - hlen;
                    }
                }
            } else {
                // MPEG-1 PES header: stuffing, optional STD, PTS/DTS.
                size_t pos = 0;
                while (pos < len && pes[pos] == 0xFFu) ++pos;
                if (pos + 2u <= len && (pes[pos] & 0xC0u) == 0x40u) pos += 2u;
                if (pos < len && (pes[pos] & 0xF0u) == 0x20u && pos + 5u <= len) {
                    pts = parse_pes_timestamp(pes + pos);
                    pos += 5u;
                } else if (pos < len && (pes[pos] & 0xF0u) == 0x30u && pos + 10u <= len) {
                    pts = parse_pes_timestamp(pes + pos);
                    dts = parse_pes_timestamp(pes + pos + 5u);
                    pos += 10u;
                } else if (pos < len && pes[pos] == 0x0Fu) {
                    ++pos;
                }
                if (pos <= len) {
                    payload = pes + pos;
                    payload_len = len - pos;
                }
            }
            if (payload != nullptr && payload_len > 0u) {
                feed_h264(d, payload, static_cast<int>(payload_len), pts, dts);
            }
        }
        d->advance(total);
        return 1;
    }

    // Unknown start code: skip four bytes and resync.
    d->advance(4u);
    return 1;
}

bool convert_frame(GtAvcDecoder *d, AVFrame *f, GtAvcFrame *out) {
    if (f->width <= 0 || f->height <= 0) return false;
    const int src_w = f->width;
    const int src_h = f->height;
    const int src_fmt = f->format;

    uint32_t dst_w = d->cfg_width_ != 0u ? d->cfg_width_ : static_cast<uint32_t>(src_w);
    uint32_t dst_h = d->cfg_height_ != 0u ? d->cfg_height_ : static_cast<uint32_t>(src_h);
    uint32_t stride_px = d->frame_width_ != 0u ? d->frame_width_ : dst_w;
    if (stride_px < dst_w) stride_px = dst_w;

    if (d->sws == nullptr || d->sws_src_w != src_w || d->sws_src_h != src_h ||
        d->sws_src_fmt != src_fmt || d->sws_dst_w != static_cast<int>(dst_w) ||
        d->sws_dst_h != static_cast<int>(dst_h)) {
        if (d->sws != nullptr) {
            sws_freeContext(d->sws);
            d->sws = nullptr;
        }
        d->sws = sws_getContext(src_w, src_h, static_cast<AVPixelFormat>(src_fmt),
                                static_cast<int>(dst_w), static_cast<int>(dst_h),
                                AV_PIX_FMT_RGBA, SWS_BILINEAR, nullptr, nullptr, nullptr);
        if (d->sws == nullptr) {
            d->set_error("sws_getContext failed");
            d->fatal_ = true;
            return false;
        }
        // PPSSPP reference forces TV range on both sides (semantics only).
        int *inv_coeff = nullptr;
        int *coeff = nullptr;
        int src_range = 0;
        int dst_range = 0;
        int brightness = 0;
        int contrast = 0;
        int saturation = 0;
        if (sws_getColorspaceDetails(d->sws, &inv_coeff, &src_range, &coeff, &dst_range,
                                     &brightness, &contrast, &saturation) != -1) {
            src_range = 0;
            dst_range = 0;
            sws_setColorspaceDetails(d->sws, inv_coeff, src_range, coeff, dst_range,
                                     brightness, contrast, saturation);
        }
        d->sws_src_w = src_w;
        d->sws_src_h = src_h;
        d->sws_src_fmt = src_fmt;
        d->sws_dst_w = static_cast<int>(dst_w);
        d->sws_dst_h = static_cast<int>(dst_h);
    }

    const uint32_t stride_bytes = stride_px * 4u;
    const size_t bytes = static_cast<size_t>(stride_bytes) * dst_h;
    if (d->rgba_.size() != bytes) d->rgba_.resize(bytes);
    std::memset(d->rgba_.data(), 0, bytes);

    uint8_t *dst_data[4] = {d->rgba_.data(), nullptr, nullptr, nullptr};
    int dst_linesize[4] = {static_cast<int>(stride_bytes), 0, 0, 0};
    sws_scale(d->sws, f->data, f->linesize, 0, src_h, dst_data, dst_linesize);

    // PSP/PPSSPP 8888 output has zero alpha; the gap between width and stride
    // stays zero (buffer was zeroed above).
    const uint32_t row_bytes = dst_w * 4u;
    for (uint32_t y = 0; y < dst_h; ++y) {
        uint8_t *row = d->rgba_.data() + static_cast<size_t>(y) * stride_bytes;
        for (uint32_t x = 0; x < row_bytes; x += 4u) row[x + 3u] = 0u;
    }

    out->data = d->rgba_.data();
    out->width = dst_w;
    out->height = dst_h;
    out->stride_bytes = stride_bytes;
    if (f->best_effort_timestamp != AV_NOPTS_VALUE) {
        out->pts = f->best_effort_timestamp;
        d->last_pts_ = out->pts;
    } else {
        d->last_pts_ += 3003;
        out->pts = d->last_pts_;
    }
    d->out_width_ = dst_w;
    d->out_height_ = dst_h;
    return true;
}

}  // namespace

extern "C" GtAvcDecoder *gt_avc_create(const GtAvcConfig *config) {
    if (config == nullptr || config->pixel_mode != 3u) return nullptr;
    auto *d = new GtAvcDecoder();
    d->cfg_width_ = config->width;
    d->cfg_height_ = config->height;
    d->frame_width_ = config->frame_width;

    const AVCodec *codec = avcodec_find_decoder(AV_CODEC_ID_H264);
    if (codec == nullptr) {
        d->set_error("H.264 decoder not available in libavcodec");
        delete d;
        return nullptr;
    }
    d->codec = avcodec_alloc_context3(codec);
    if (d->codec == nullptr) {
        d->set_error("avcodec_alloc_context3 failed");
        delete d;
        return nullptr;
    }
    // Single-threaded decode: deterministic one-frame-per-AvcDecode pacing and
    // no extra frame-threading latency; 480x272 decodes far faster than 30 fps.
    d->codec->thread_count = 1;
    d->codec->thread_type = 0;
    if (avcodec_open2(d->codec, codec, nullptr) < 0) {
        d->set_error("avcodec_open2 failed");
        delete d;
        return nullptr;
    }
    d->parser = av_parser_init(AV_CODEC_ID_H264);
    if (d->parser == nullptr) {
        d->set_error("av_parser_init failed");
        delete d;
        return nullptr;
    }
    d->frame = av_frame_alloc();
    if (d->frame == nullptr) {
        d->set_error("av_frame_alloc failed");
        delete d;
        return nullptr;
    }
    return d;
}

extern "C" void gt_avc_destroy(GtAvcDecoder *dec) {
    delete dec;
}

extern "C" int gt_avc_feed(GtAvcDecoder *dec, const uint8_t *data, size_t size) {
    if (dec == nullptr) return -1;
    if (size == 0u) return 0;
    if (data == nullptr) return -1;
    if (dec->fatal_) return -1;
    dec->queue_.insert(dec->queue_.end(), data, data + size);
    dec->total_fed_ += size;
    return 0;
}

extern "C" void gt_avc_flush(GtAvcDecoder *dec) {
    if (dec != nullptr) dec->flush_input_ = true;
}

extern "C" int gt_avc_decode(GtAvcDecoder *dec, GtAvcFrame *out) {
    if (dec == nullptr || out == nullptr) return -2;
    std::memset(out, 0, sizeof(*out));
    if (dec->finished_) return -1;
    if (dec->fatal_) return -2;

    for (;;) {
        int ret = avcodec_receive_frame(dec->codec, dec->frame);
        if (ret == 0) {
            if (!convert_frame(dec, dec->frame, out)) {
                av_frame_unref(dec->frame);
                return -2;
            }
            av_frame_unref(dec->frame);
            return 1;
        }
        if (ret == AVERROR_EOF) {
            dec->finished_ = true;
            return -1;
        }
        if (ret != AVERROR(EAGAIN)) {
            // Corrupt frame/decoder error: record and stop.
            dec->set_error("avcodec_receive_frame failed");
            dec->fatal_ = true;
            return -2;
        }

        if (!dec->pending_.empty()) {
            AVPacket *pkt = dec->pending_.front();
            dec->pending_.pop_front();
            avcodec_send_packet(dec->codec, pkt);
            av_packet_free(&pkt);
            continue;
        }

        if (dec->flush_input_ && !dec->parser_flushed_ && dec->unread() == 0u) {
            // All input parsed; flush the H.264 parser's final buffered AU.
            for (;;) {
                uint8_t *out_data = nullptr;
                int out_size = 0;
                const int used = av_parser_parse2(dec->parser, dec->codec, &out_data,
                                                  &out_size, nullptr, 0, AV_NOPTS_VALUE,
                                                  AV_NOPTS_VALUE, AV_NOPTS_VALUE);
                if (out_size > 0) {
                    queue_packet(dec, out_data, out_size, dec->parser->pts, dec->parser->dts);
                }
                if (used <= 0 && out_size <= 0) break;
            }
            dec->parser_flushed_ = true;
            continue;
        }

        if (dec->flush_input_ && dec->parser_flushed_ && dec->pending_.empty() &&
            !dec->codec_eof_sent_) {
            avcodec_send_packet(dec->codec, nullptr);
            dec->codec_eof_sent_ = true;
            continue;
        }

        const int parsed = parse_ps_one(dec);
        if (parsed < 0) return -2;
        if (parsed > 0) continue;

        // No complete MPEG-PS element available.
        if (dec->flush_input_) {
            if (dec->unread() > 0u) {
                // Trailing partial element at EOS: drop it and flush parser.
                dec->advance(dec->unread());
                continue;
            }
            if (!dec->parser_flushed_ || !dec->codec_eof_sent_) continue;
            // Codec drained but receive reported EAGAIN: treat as done.
            dec->finished_ = true;
            return -1;
        }
        return 0;
    }
}

extern "C" uint64_t gt_avc_consumed_bytes(const GtAvcDecoder *dec) {
    return dec != nullptr ? dec->total_consumed_ : 0u;
}

extern "C" int gt_avc_finished(const GtAvcDecoder *dec) {
    return (dec != nullptr && dec->finished_) ? 1 : 0;
}

extern "C" const char *gt_avc_error_string(const GtAvcDecoder *dec) {
    return dec != nullptr ? dec->error_.c_str() : "null decoder";
}
