/* GT PSP EBOOT 0x002c124c - decoder thread of the user-soundtrack MP3 player: skip the ID3v2 or RIFF
 * header (taking the ID3 replay gain), then decode the stream into the PCM ring until stopped. */
#include "mp3_player.h"

enum { SEEK_FROM_START = 0, SEEK_FROM_HERE = 1, SEEK_FROM_END = 2 };

/* RVAD/RVA adjustments are 16-bit fractions of 1.0: (x + 0x10000) / 0xffff, rounded as the EBOOT stores it. */
#define RVA_UNIT 1.5259022e-05f

static s64 stream_seek(Mp3Stream *stream, s32 whence, s64 offset)
{
    return GT_LOAD_FN(Mp3Stream_seek, GT_LOAD_P(const Mp3StreamVtbl, stream->vtbl)->seek_14)(stream, whence, offset);
}

static s32 stream_read(Mp3Stream *stream, u8 *out, s32 size)
{
    return GT_LOAD_FN(Mp3Stream_read, GT_LOAD_P(const Mp3StreamVtbl, stream->vtbl)->read_10)(stream, out, size);
}

static u32 be32(const u8 *p)
{
    return ((u32)p[0] << 24) | ((u32)p[1] << 16) | ((u32)p[2] << 8) | p[3];
}

static u32 le32(const u8 *p)
{
    return ((u32)p[3] << 24) | ((u32)p[2] << 16) | ((u32)p[1] << 8) | p[0];
}

/* ID3 sizes: 7 bits per byte, top bits clear. Returns -1 when one is set. */
static s32 synchsafe32(const u8 *p)
{
    u32 v = be32(p);

    if (v & 0x80808080u)
        return -1;
    return (s32)(((v & 0x7f000000u) >> 3) | ((v & 0x7f0000u) >> 2) | ((v & 0x7f00u) >> 1) | (v & 0x7fu));
}

/* RVA (v2.2) / RVAD (v2.3) body with 16-bit fields: mean of the right and left adjustments. */
static float relative_volume(const u8 *body)
{
    s32 left = (body[4] << 8) | body[5];
    s32 right = (body[2] << 8) | body[3];

    if ((body[0] & 2) == 0)
        left = -left;
    if ((body[0] & 1) == 0)
        right = -right;
    return (float)(((right + left) >> 1) + 0x10000) * RVA_UNIT;
}

/* Walk the frames of an ID3v2 tag of `size` bytes and return the volume factor they ask for. */
static float id3_gain(Mp3Stream *stream, u8 *buf, u8 version, u32 size)
{
    float gain = 1.0f;
    float adjust = 1.0f;
    float peak = 1.0f;
    s32 seen_peak = 0;

    if (version < 2 || version > 4)
        return 1.0f;
    for (;;) {
        s64 pos = GT_LOAD_FN(Mp3Stream_tell, GT_LOAD_P(const Mp3StreamVtbl, stream->vtbl)->tell_18)(stream);
        s32 header = version == 2 ? 6 : 10;
        s32 frame;
        s8 id[4];

        if (pos < 10 || pos >= (s64)size)
            return gain;
        if (stream_read(stream, buf, header) != header)
            return 1.0f;
        __builtin_memcpy(id, buf, 4);
        if (version == 2)
            frame = (s32)(be32(buf + 3) >> 8);
        else if (version == 3)
            frame = (s32)be32(buf + 4);
        else if ((frame = synchsafe32(buf + 4)) < 0)
            return 1.0f;
        if (frame > 0x2000) {
            stream_seek(stream, SEEK_FROM_HERE, (s64)(u32)frame);
            continue;
        }
        if (stream_read(stream, buf, frame) != frame)
            return 1.0f;
        if (version == 2) {
            if (gt_memcmp_00332170(id, gen_arru8_004b0728, 3) == 0) {   /* "RVA" */
                if (buf[1] == 16)
                    gain = relative_volume(buf);
                continue;
            }
        } else {
            if (version == 3 && gt_memcmp_00332170(id, gen_arru8_004b072c, 4) == 0) {   /* "RVAD" */
                if (buf[1] == 16) {
                    adjust = relative_volume(buf);
                    gain = peak * adjust;
                }
                continue;
            }
            /* "RVA2" (the EBOOT keeps one copy per version) */
            if (gt_memcmp_00332170(id, version == 3 ? gen_arru8_004b0734 : gen_arru8_004b073c, 4) == 0) {
                const u8 *channel = mp3_rva2_master_002c04a0(buf, buf + frame);

                if (channel == 0)
                    return gain;
                if (channel[0] == 1) {
                    s32 step = (s16)((channel[1] << 8) | channel[2]);
                    float volume = gt_expf_00380954((float)step * 0.001953125f * 0.05f * 2.3025851f);   /* dB/512 -> 10^(dB/20) */

                    if (seen_peak && volume <= peak)
                        volume = peak;
                    seen_peak = 1;
                    peak = volume;
                    gain = version == 3 ? adjust * volume : volume;
                }
                continue;
            }
        }
        if (!mp3_id3_id_char_002c047c(id[0]) || !mp3_id3_id_char_002c047c(id[1]) || !mp3_id3_id_char_002c047c(id[2]))
            return gain;
    }
}

/* Find the MPEG data: sets its start offset and the player's gain; returns its size, or 0 when the file
 * is not playable (which also stops the player). */
static s32 locate_audio(Mp3Player *player, Mp3Stream *stream, u8 *buf, s32 *start)
{
    float gain = 1.0f;
    s32 tail;

    *start = 0;
    if (stream_read(stream, buf, 12) != 12)
        goto unplayable;
    if (buf[0] == 'R') {
        u32 riff_size;
        u32 pos = 12;

        if (buf[1] == 'I' && buf[2] == 'F' && buf[3] == 'F') {
            riff_size = le32(buf + 4);
            if (buf[8] != 'R' || buf[9] != 'M' || buf[10] != 'P' || buf[11] != '3' || riff_size <= 12)
                goto unplayable;
            do {
                u32 chunk_size;

                if (stream_read(stream, buf, 8) != 8)
                    goto unplayable;
                chunk_size = le32(buf + 4);
                if (buf[0] == 'd' && buf[1] == 'a' && buf[2] == 't' && buf[3] == 'a') {
                    *start = (s32)(pos + 8);
                    player->gain_25a4 = 1.0f;
                    return (s32)chunk_size;
                }
                pos = (u32)stream_seek(stream, SEEK_FROM_HERE, (s64)chunk_size);
            } while (pos < riff_size && (s32)pos >= 12);
            goto unplayable;
        }
    } else if (buf[0] == 'I' && buf[1] == 'D' && buf[2] == '3') {
        u8 version = buf[3];
        s32 size;

        if (version == 0xff || buf[4] == 0xff)
            goto unplayable;
        size = synchsafe32(buf + 6);
        if (size < 0 || stream_seek(stream, SEEK_FROM_START, 10) != 10)
            goto unplayable;
        *start = size + 10;
        gain = id3_gain(stream, buf, version, (u32)size);
    }
    /* MP4 containers and ATRAC3 files */
    if (buf[4] == 'f' && buf[5] == 't' && buf[6] == 'y' && buf[7] == 'p')
        goto unplayable;
    if (((buf[0] == 'e' && buf[1] == 'a') || (buf[0] == 'E' && buf[1] == 'A')) && buf[2] == '3')
        goto unplayable;
    stream_seek(stream, SEEK_FROM_END, -138);
    if (stream_read(stream, buf, 138) != 138)
        goto unplayable;
    tail = buf[10] == 'T' && buf[11] == 'A' && buf[12] == 'G' ? 128 : 0;   /* ID3v1 */
    player->gain_25a4 = gain;
    return GT_LOAD_FN(Mp3Stream_info, GT_LOAD_P(const Mp3StreamVtbl, stream->vtbl)->info_1c)(stream)->file_size_b8
        - *start - tail;

unplayable:
    player->running_25b2 = 0;
    return 0;
}

/* Reserve and set up the decoder for the located data; clears `running` on any failure. Returns the
 * handle, or -1 when none was reserved. */
static s32 open_decoder(Mp3Player *player, Mp3Stream *stream, u8 *buf, s32 start, s32 size)
{
    Mp3InitArg arg;
    s32 handle;
    s32 samples;

    arg.stream_start = (u32)start;
    arg.unk_04 = 0;
    arg.stream_end = (u32)(size + start);
    arg.unk_0c = 0;
    GT_STORE_P(arg.stream_buf, buf);
    arg.stream_buf_size = 0x2000;
    GT_STORE_P(arg.pcm_buf, player->pcm_4600);
    arg.pcm_buf_size = 0x2400;
    handle = sceMp3ReserveMp3Handle_00476cc0(&arg);
    if (handle < 0) {
        player->running_25b2 = 0;
        return -1;
    }
    if (mp3_feed_002c0cb8((u32)handle, stream, buf, 0x2000, 0) <= 0
        || sceMp3Init_00476ce8((u32)handle) < 0
        || sceMp3GetSamplingRate_00476cf8((u32)handle) != 44100
        || sceMp3SetLoopNum_00476ce0((u32)handle, 0) < 0
        || (samples = sceMp3GetMaxOutputSample_00476cf0((u32)handle)) < 0
        || (u32)samples * 4 > 0x2400)
        player->running_25b2 = 0;
    return handle;
}

/* The block the decoder writes next, waiting while the ring is full. Null when the player is stopped
 * (stopped set) or the ring has no storage. */
static u8 *ring_write_block(Mp3Player *player, s32 *stopped)
{
    Mp3Ring *ring = &player->ring_25c0;
    u8 *block;

    *stopped = 0;
    gt_monitor_enter_00330888(player->monitor_30);
    if (ring->count_18 == ring->capacity_0c) {
        player->waiting_25dc = 1;
        gt_monitor_wait_00330b2c(player->monitor_30);
        if (player->running_25b2 == 0) {
            gt_monitor_leave_00330b24(player->monitor_30);
            *stopped = 1;
            return 0;
        }
    }
    block = GT_LOAD_P(u8, ring->base_10) + ring->block_size_04 * ring->write_14;
    gt_monitor_leave_00330b24(player->monitor_30);
    return block;
}

static void ring_commit(Mp3Player *player)
{
    gt_monitor_enter_00330888(player->monitor_30);
    gt_ring_advance_00320a8c(&player->ring_25c0, 1);
    gt_monitor_leave_00330b24(player->monitor_30);
}

/* Decode until the stream ends or the player is stopped, handing 1024-sample blocks to the output thread;
 * the last block is padded with silence. A decoder error stops the player. */
static void decode_stream(Mp3Player *player, Mp3Stream *stream, u8 *buf, s32 handle)
{
    s32 at_end = 0;
    u8 *block = 0;
    s32 filled = 0;

    while (player->running_25b2 != 0 && !at_end) {
        GT_PTR32(u8) pcm;
        s32 needed = sceMp3CheckStreamDataNeeded_00476d10((u32)handle);
        s32 bytes;
        s32 samples;
        s32 silence;

        if (needed < 0)
            goto stop;
        if (needed == 1) {
            u8 ended = 0;

            if (mp3_feed_002c0cb8((u32)handle, stream, buf, 0x2000, &ended) < 0)
                goto stop;
            at_end = ended != 0;
        }
        GT_STORE_P(pcm, (u8 *)0);
        bytes = sceMp3Decode_00476d08((u32)handle, &pcm);
        if (bytes < 0)
            goto stop;
        if (bytes == 0)
            at_end = 1;
        samples = bytes >> 2;
        silence = at_end ? (s32)(((u32)samples + 0x3ff) & 0xfffffc00u) - samples : 0;
        while ((samples != 0 || silence != 0) && player->running_25b2 != 0) {
            s32 *left = samples != 0 ? &samples : &silence;
            s32 count = 0x400 - filled;
            s32 stopped;

            if (block == 0) {
                block = ring_write_block(player, &stopped);
                if (stopped)
                    break;
                if (block == 0) {
                    samples = 0;
                    silence = 0;
                    break;
                }
            }
            if (*left < count)
                count = *left;
            if (left == &samples) {
                gt_memcpy_00375a88(block + filled * 4, GT_LOAD_P(u8, pcm), (u32)count * 4);
                GT_STORE_P(pcm, GT_LOAD_P(u8, pcm) + count * 4);
            } else {
                gt_memset_00332018(block + filled * 4, 0, (u32)count << 2);
            }
            filled += count;
            *left -= count;
            if (filled == 0x400) {
                block = 0;
                ring_commit(player);
                filled = 0;
            }
        }
    }
    return;

stop:
    player->running_25b2 = 0;
}

void mp3_player_thread_002c124c(Mp3Player *player)
{
    Mp3Stream *stream = &player->stream_460;
    u8 *buf = player->buf_2600;
    void *output_thread;
    u8 again;

    do {
        s32 start;
        s32 size;
        s32 handle = -1;

        gt_thread_set_priority_0032a0a4(gt_thread_priority_0032a314(1, 0));
        if ((s32)mp3_stream_open_002c0440(stream, player->path_5c, 0, 0) < 0)
            break;
        stream_seek(stream, SEEK_FROM_START, 0);
        size = locate_audio(player, stream, buf, &start);
        if (player->running_25b2 != 0)
            handle = open_decoder(player, stream, buf, start, size);
        if (player->channel_25e0 < 0 && player->running_25b2 != 0) {
            Mp3ThreadEntry entry;

            gt_mutex_lock_003304e0(player->mutex_08);
            player->channel_25e0 = gt_audio_channel_open_002ec508(0xffffffffu, 2, player->output_8a00, 0x1000);
            player->playing_25b3 = 1;
            GT_STORE_P(entry.fn, gen_code_002c1244);
            GT_STORE_P(entry.arg, player);
            GT_STORE_P(player->output_thread_25bc,
                       gt_thread_start_0031796c(&entry, gt_thread_native_priority_0032a134(gt_thread_priority_0032a314(6, 0)), 0));
            gt_mutex_unlock_0033057c(player->mutex_08);
        }
        gt_thread_set_priority_0032a0a4(gt_thread_priority_0032a314(6, 0));
        decode_stream(player, stream, buf, handle);
        if (handle >= 0)
            sceMp3ReleaseMp3Handle_00476d18((u32)handle);
        mp3_stream_close_002c0464(stream);
        gt_mutex_lock_003304e0(player->mutex_08);
        again = player->running_25b2 != 0 ? player->loop_25b0 : 0;
        gt_mutex_unlock_0033057c(player->mutex_08);
    } while (again != 0);

    mp3_player_drain_002c0850(player);
    gt_mutex_lock_003304e0(player->mutex_08);
    player->playing_25b3 = 0;
    output_thread = GT_LOAD_P(void, player->output_thread_25bc);
    GT_STORE_P(player->output_thread_25bc, (void *)0);
    gt_mutex_unlock_0033057c(player->mutex_08);
    if (output_thread != 0)
        gt_thread_join_0031799c(output_thread);
    gt_audio_channel_close_002ec7c8(player->channel_25e0, 1);
    player->done_25b4 = 1;
}
