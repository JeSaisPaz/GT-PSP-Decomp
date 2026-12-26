// H.264/AVC decoder for the sceMpeg HLE (MIT).
//
// The PSMF movie stream is MPEG-2 program stream (stream id 0xE0 video).
// This module demuxes it, decodes H.264 through the dynamically linked FFmpeg
// libavcodec (LGPL, same dependency decision as ATRAC3plus in EX-45) and
// converts each decoded picture to the RGBA8888 layout of sceMpegAvcDecode
// (row stride `frame_width` pixels, 480x272 picture, alpha byte zero).
//
// The interface is plain C so runtime/hle/mpeg.cpp can call it without C++
// ABI coupling:
//   - gt_avc_create() once per SceMpeg handle (sceMpegCreate)
//   - gt_avc_feed() with each ringbuffer chunk the guest callback wrote
//   - gt_avc_decode() once per sceMpegAvcDecode call (1 frame per call)
//   - gt_avc_consumed_bytes() to update ringbuffer packetsAvail
//   - gt_avc_flush() when no more stream bytes will be fed; decode then drains
//     buffered frames and returns -1 at end of stream
//   - gt_avc_destroy() (sceMpegDelete / sceMpegFinish)
#ifndef GT_HLE_AVC_DECODE_HPP
#define GT_HLE_AVC_DECODE_HPP

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct GtAvcDecoder GtAvcDecoder;

typedef struct GtAvcConfig {
    uint32_t width;        // picture width in pixels (0 = from H.264 SPS, e.g. 480)
    uint32_t height;       // picture height in pixels (0 = from H.264 SPS, e.g. 272)
    uint32_t frame_width;  // output row stride in pixels (0 = width; game passes 512)
    uint32_t pixel_mode;   // 3 = RGBA8888 (alpha 0); other modes unsupported (NULL)
} GtAvcConfig;

typedef struct GtAvcFrame {
    const uint8_t *data;    // RGBA8888, width x height, row stride stride_bytes
    uint32_t width;
    uint32_t height;
    uint32_t stride_bytes;  // frame_width * 4
    int64_t pts;            // 90 kHz PES PTS if known, else 0
} GtAvcFrame;

// Returns NULL if the decoder cannot be created or pixel_mode != 3.
GtAvcDecoder *gt_avc_create(const GtAvcConfig *config);
void gt_avc_destroy(GtAvcDecoder *dec);

// Append MPEG-PS stream bytes (2048-byte ringbuffer packets in stream order).
// Returns 0 on success, -1 on allocation failure.
int gt_avc_feed(GtAvcDecoder *dec, const uint8_t *data, size_t size);

// Decode the next video frame in presentation order.
// Returns:
//   1  frame produced (*out valid until the next decode/flush/destroy call)
//   0  no frame yet; more input is needed (feed more or call gt_avc_flush)
//  -1  end of stream; all buffered frames have been produced
//  -2  fatal decoder error
int gt_avc_decode(GtAvcDecoder *dec, GtAvcFrame *out);

// Signal that no more input will be fed (end of PSMF stream / flush).
void gt_avc_flush(GtAvcDecoder *dec);

// Total MPEG-PS input bytes consumed so far; advances as the demuxer parses
// complete PES packets out of the queue. Runtime uses floor(consumed / 2048)
// to release ringbuffer packets (packetsAvail).
uint64_t gt_avc_consumed_bytes(const GtAvcDecoder *dec);

// True once gt_avc_decode has returned -1.
int gt_avc_finished(const GtAvcDecoder *dec);

// Last error string (empty if none). Static lifetime.
const char *gt_avc_error_string(const GtAvcDecoder *dec);

#ifdef __cplusplus
}
#endif

#endif  // GT_HLE_AVC_DECODE_HPP
