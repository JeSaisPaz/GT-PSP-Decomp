// gt-at3wav: one ATRAC3plus RIFF file on stdin, 16-bit PCM WAV on stdout (MIT).
// Used by gtcore's art conversion for the menu music. Decodes with FFmpeg's libavcodec (LGPL,
// linked dynamically); the sample positions are those of runtime/hle/atrac3p.cpp.
// Built by third_party/build_ffmpeg.sh.
#include <libavcodec/avcodec.h>
#include <libavutil/channel_layout.h>

#include <math.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#ifdef _WIN32
#include <fcntl.h>
#include <io.h>
#endif

#define FRAME 2048
#define DECODER_DELAY 368  // samples the codec adds in front, besides the offset in the fact chunk

static void die(const char *message) {
    fprintf(stderr, "gt-at3wav: %s\n", message);
    exit(1);
}

static uint32_t load16(const uint8_t *p) { return p[0] | (uint32_t)p[1] << 8; }
static uint32_t load32(const uint8_t *p) { return load16(p) | load16(p + 2) << 16; }

static void put(uint32_t value, int bytes) {
    for (int i = 0; i < bytes; ++i) putchar((int)(value >> (8 * i) & 0xFF));
}

static uint8_t *read_input(size_t *size) {
    uint8_t *data = NULL;
    size_t used = 0, room = 0;
    do {
        if (used == room) {
            room = room ? room * 2 : 1 << 20;
            if (room > 1u << 28 || !(data = realloc(data, room))) die("input too large");
        }
        used += fread(data + used, 1, room - used, stdin);
    } while (!feof(stdin) && !ferror(stdin));
    if (ferror(stdin)) die("cannot read");
    *size = used;
    return data;
}

int main(void) {
#ifdef _WIN32
    _setmode(_fileno(stdin), _O_BINARY);
    _setmode(_fileno(stdout), _O_BINARY);
#endif
    size_t size;
    uint8_t *riff = read_input(&size);
    if (size < 12 || memcmp(riff, "RIFF", 4) != 0 || memcmp(riff + 8, "WAVE", 4) != 0) die("not a RIFF file");

    uint32_t channels = 0, rate = 0, block = 0, total = 0, offset = 0, data_size = 0;
    const uint8_t *data = NULL;
    for (size_t at = 12; !data && at + 8 <= size;) {
        const uint8_t *chunk = riff + at + 8;
        uint32_t bytes = load32(riff + at + 4);
        if (bytes > size - at - 8) die("truncated");
        if (memcmp(riff + at, "data", 4) == 0) {
            data = chunk;
            data_size = bytes;
        } else if (memcmp(riff + at, "fmt ", 4) == 0 && bytes >= 16) {
            if (load16(chunk) != 0xFFFE) die("not ATRAC3plus");  // WAVE_FORMAT_EXTENSIBLE
            channels = load16(chunk + 2);
            rate = load32(chunk + 4);
            block = load16(chunk + 12);
        } else if (memcmp(riff + at, "fact", 4) == 0 && bytes >= 4) {
            total = load32(chunk);
            if (bytes >= 8) offset = load32(chunk + 4);
        }
        at += 8 + (size_t)bytes + (bytes & 1);
    }
    if (!data || block == 0 || channels < 1 || channels > 2 || total == 0) die("unsupported ATRAC3plus file");

    const AVCodec *decoder = avcodec_find_decoder(AV_CODEC_ID_ATRAC3P);
    AVCodecContext *codec = decoder ? avcodec_alloc_context3(decoder) : NULL;
    AVPacket *packet = av_packet_alloc();
    AVFrame *frame = av_frame_alloc();
    if (!codec || !packet || !frame) die("no ATRAC3plus decoder");
    av_channel_layout_default(&codec->ch_layout, (int)channels);
    codec->sample_rate = (int)rate;
    codec->block_align = (int)block;
    if (avcodec_open2(codec, decoder, NULL) < 0) die("cannot open the decoder");

    // The wanted samples are [skip, skip + total) of the decoded stream.
    const uint64_t skip = (uint64_t)(offset ? offset : FRAME) + DECODER_DELAY;
    const uint64_t frames = data_size / block;
    if (skip >= frames * FRAME) die("no samples");
    if (total > frames * FRAME - skip) total = (uint32_t)(frames * FRAME - skip);
    const uint32_t pcm_bytes = total * channels * 2;

    fputs("RIFF", stdout);
    put(36 + pcm_bytes, 4);
    fputs("WAVEfmt ", stdout);
    put(16, 4);
    put(1, 2);  // PCM
    put(channels, 2);
    put(rate, 4);
    put(rate * channels * 2, 4);
    put(channels * 2, 2);
    put(16, 2);
    fputs("data", stdout);
    put(pcm_bytes, 4);

    for (uint64_t i = 0, position = 0; position < skip + total; ++i, position += FRAME) {
        if (av_new_packet(packet, (int)block) < 0) die("out of memory");
        memcpy(packet->data, data + i * block, block);
        if (avcodec_send_packet(codec, packet) != 0 || avcodec_receive_frame(codec, frame) != 0 ||
            frame->nb_samples != FRAME)
            die("bad frame");
        av_packet_unref(packet);
        int16_t pcm[FRAME * 2];  // little-endian, as every PC this runs on
        size_t used = 0;
        for (uint64_t s = 0; s < FRAME; ++s) {
            if (position + s < skip || position + s >= skip + total) continue;
            for (uint32_t c = 0; c < channels; ++c) {
                const float *plane = (const float *)frame->extended_data[c];
                long v = lrintf(plane[s] * 32768.0f);
                pcm[used++] = (int16_t)(v < -32768 ? -32768 : v > 32767 ? 32767 : v);
            }
        }
        fwrite(pcm, sizeof pcm[0], used, stdout);
    }
    if (fflush(stdout) != 0 || ferror(stdout)) die("cannot write");

    av_frame_free(&frame);
    av_packet_free(&packet);
    avcodec_free_context(&codec);
    free(riff);
    return 0;
}
