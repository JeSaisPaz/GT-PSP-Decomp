/* GT PSP EBOOT (EU UCES01245 v2.00) - user-soundtrack MP3 player (0x002c0440..0x002c2414). */
#ifndef GT_MP3_PLAYER_H
#define GT_MP3_PLAYER_H

#include "../include/gt_types.h"

typedef struct Mp3Stream Mp3Stream;

typedef struct Mp3FileInfo {
    u8 pad_00[0xb8];
    s32 file_size_b8;
} Mp3FileInfo;

typedef s32 (*Mp3Stream_read)(Mp3Stream *self, void *out, s32 size);
typedef s64 (*Mp3Stream_seek)(Mp3Stream *self, s32 whence, s64 offset);
typedef s64 (*Mp3Stream_tell)(Mp3Stream *self);
typedef Mp3FileInfo *(*Mp3Stream_info)(Mp3Stream *self);

typedef struct Mp3StreamVtbl {
    u32 pad_00[4];
    GT_FNPTR32(Mp3Stream_read) read_10;
    GT_FNPTR32(Mp3Stream_seek) seek_14;
    GT_FNPTR32(Mp3Stream_tell) tell_18;
    GT_FNPTR32(Mp3Stream_info) info_1c;
} Mp3StreamVtbl;

struct Mp3Stream {
    GT_PTR32(const Mp3StreamVtbl) vtbl;
};

/* Ring of PCM blocks shared with the output thread (0x00320a8c advances it). */
typedef struct Mp3Ring {
    u32 unk_00;
    s32 block_size_04;
    u32 unk_08;
    s32 capacity_0c;
    GT_PTR32(u8) base_10;
    s32 write_14;
    s32 count_18;
} Mp3Ring;

typedef struct Mp3Player {
    u8 pad_0000[8];
    u8 mutex_08[0x28];
    u8 monitor_30[0x2c];
    char path_5c[0x404];
    Mp3Stream stream_460;
    u8 pad_0464[0x2140];
    float gain_25a4;
    u8 pad_25a8[8];
    u8 loop_25b0;
    u8 pad_25b1;
    u8 running_25b2;
    u8 playing_25b3;
    u8 done_25b4;
    u8 pad_25b5[7];
    GT_PTR32(void) output_thread_25bc;
    Mp3Ring ring_25c0;
    u8 waiting_25dc;
    u8 pad_25dd[3];
    s32 channel_25e0;
    u8 pad_25e4[0x1c];
    u8 buf_2600[0x2000];
    u8 pcm_4600[0x4400];
    u8 output_8a00[0x1000];
} Mp3Player;

_Static_assert(offsetof(Mp3Player, stream_460) == 0x460, "stream");
_Static_assert(offsetof(Mp3Player, gain_25a4) == 0x25a4, "gain");
_Static_assert(offsetof(Mp3Player, output_thread_25bc) == 0x25bc, "output thread");
_Static_assert(offsetof(Mp3Player, channel_25e0) == 0x25e0, "channel");
_Static_assert(offsetof(Mp3Player, output_8a00) == 0x8a00, "output buffer");

/* SceMp3InitArg */
typedef struct Mp3InitArg {
    u32 stream_start;
    u32 unk_04;
    u32 stream_end;
    u32 unk_0c;
    GT_PTR32(void) stream_buf;
    s32 stream_buf_size;
    GT_PTR32(void) pcm_buf;
    s32 pcm_buf_size;
} Mp3InitArg;

typedef struct Mp3ThreadEntry {
    GT_PTR32(void) fn;
    GT_PTR32(void) arg;
} Mp3ThreadEntry;

extern u8 gen_arru8_004b0728[]; /* "RVA" */
extern u8 gen_arru8_004b072c[]; /* "RVAD" */
extern u8 gen_arru8_004b0734[]; /* "RVA2" */
extern u8 gen_arru8_004b073c[]; /* "RVA2" */
extern u8 gen_code_002c1244[];  /* output thread entry */

extern s32 mp3_stream_open_002c0440(Mp3Stream *stream, const char *path, u32 zero0, u32 zero1);
extern void mp3_stream_close_002c0464(Mp3Stream *stream);
extern u8 mp3_id3_id_char_002c047c(s8 c);
extern u8 *mp3_rva2_master_002c04a0(u8 *body, u8 *end);
extern void mp3_player_drain_002c0850(Mp3Player *player);
extern s32 mp3_feed_002c0cb8(u32 handle, Mp3Stream *stream, u8 *buf, s32 size, u8 *ended);
extern s32 gt_audio_channel_open_002ec508(u32 channel, s32 stereo, u8 *buffer, u32 size);
extern void gt_audio_channel_close_002ec7c8(s32 channel, s32 wait);
extern void *gt_thread_start_0031796c(Mp3ThreadEntry *entry, u32 priority, u8 detached);
extern void gt_thread_join_0031799c(void *thread);
extern void gt_ring_advance_00320a8c(Mp3Ring *ring, s32 count);
extern void gt_thread_set_priority_0032a0a4(u32 priority);
extern u32 gt_thread_native_priority_0032a134(u32 priority);
extern u32 gt_thread_priority_0032a314(u32 mode, s32 offset);
extern void gt_mutex_lock_003304e0(void *mutex);
extern void gt_mutex_unlock_0033057c(void *mutex);
extern void gt_monitor_enter_00330888(void *monitor);
extern void gt_monitor_leave_00330b24(void *monitor);
extern void gt_monitor_wait_00330b2c(void *monitor);
extern void *gt_memset_00332018(void *out, s32 value, u32 size);
extern s32 gt_memcmp_00332170(const void *a, const void *b, u32 size);
extern void *gt_memcpy_00375a88(void *out, const void *in, u32 size);
extern float gt_expf_00380954(float x);
extern s32 sceMp3ReserveMp3Handle_00476cc0(Mp3InitArg *arg);
extern s32 sceMp3SetLoopNum_00476ce0(u32 handle, s32 loops);
extern s32 sceMp3Init_00476ce8(u32 handle);
extern s32 sceMp3GetMaxOutputSample_00476cf0(u32 handle);
extern s32 sceMp3GetSamplingRate_00476cf8(u32 handle);
extern s32 sceMp3Decode_00476d08(u32 handle, void *pcm_slot);
extern s32 sceMp3CheckStreamDataNeeded_00476d10(u32 handle);
extern s32 sceMp3ReleaseMp3Handle_00476d18(u32 handle);

void mp3_player_thread_002c124c(Mp3Player *player);

#endif
