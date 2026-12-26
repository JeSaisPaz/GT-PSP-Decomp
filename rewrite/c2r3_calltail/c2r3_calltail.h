/* GT PSP EBOOT call-tag-then-tail holder wrappers. */
#ifndef C2R3_CALLTAIL_H
#define C2R3_CALLTAIL_H
#include "../include/gt_types.h"

typedef struct R3HolderRef { GT_PTR32(void) value_00; } R3HolderRef;

extern const u8 tag_004f2ed8[];

extern void fn_00165190(R3HolderRef *self, const void *source_word);
extern u32 fn_00185620(R3HolderRef *self, R3HolderRef *argument);
extern void fn_001f9ab0(R3HolderRef *self, const void *source_word);
extern u32 fn_001b6138(R3HolderRef *self, R3HolderRef *argument);
extern void fn_00173adc(R3HolderRef *self, const void *source_word);
extern u32 fn_001c193c(R3HolderRef *self, R3HolderRef *argument);
extern void fn_001d1e8c(R3HolderRef *self, const void *source_word);
extern u32 fn_001d1184(R3HolderRef *self, R3HolderRef *argument);
extern void fn_001908f4(R3HolderRef *self, const void *source_word);
extern u32 fn_001913b4(R3HolderRef *self, R3HolderRef *argument);
extern void fn_0019e74c(R3HolderRef *self, const void *source_word);
extern u32 fn_0019f4a0(R3HolderRef *self, R3HolderRef *argument);
extern void fn_00272ab4(R3HolderRef *self, const void *source_word);
extern u32 fn_001a72c4(R3HolderRef *self, R3HolderRef *argument);
extern void fn_001dd19c(R3HolderRef *self, const void *source_word);
extern u32 fn_001bada0(R3HolderRef *self, R3HolderRef *argument);
extern void fn_00209868(R3HolderRef *self, const void *source_word);
extern u32 fn_001c6cf4(R3HolderRef *self, R3HolderRef *argument);
extern void fn_0019137c(R3HolderRef *self, const void *source_word);
extern u32 fn_001c9580(R3HolderRef *self, R3HolderRef *argument);
extern void fn_001fbc94(R3HolderRef *self, const void *source_word);
extern void fn_001f85d0(R3HolderRef *self, const void *source_word);
extern void fn_0016fd98(R3HolderRef *self, const void *source_word);
extern void fn_001fd3d0(R3HolderRef *self, const void *source_word);
extern void fn_001b6c44(R3HolderRef *self, const void *source_word);
extern void fn_002780d8(R3HolderRef *self, const void *source_word);
extern void fn_0020bd20(R3HolderRef *self, const void *source_word);
extern void fn_00161854(R3HolderRef *self, const void *source_word);
extern void fn_001fb120(R3HolderRef *self, const void *source_word);

extern u32 fn_0018a0c4(R3HolderRef *self, R3HolderRef *argument);
extern u32 fn_0018d8f4(R3HolderRef *self, R3HolderRef *argument);
extern u32 fn_0018dca0(R3HolderRef *self, R3HolderRef *argument);
extern u32 fn_0018e754(R3HolderRef *self, R3HolderRef *argument);
extern u32 fn_001924c4(R3HolderRef *self, R3HolderRef *argument);
extern u32 fn_00195a28(R3HolderRef *self, R3HolderRef *argument);
extern u32 fn_00196ea0(R3HolderRef *self, R3HolderRef *argument);
extern u32 fn_001979d8(R3HolderRef *self, R3HolderRef *argument);
extern u32 fn_00199cb4(R3HolderRef *self, R3HolderRef *argument);
extern u32 fn_0019e76c(R3HolderRef *self, R3HolderRef *argument);
extern u32 fn_001a2a88(R3HolderRef *self, R3HolderRef *argument);
extern u32 fn_001af744(R3HolderRef *self, R3HolderRef *argument);
extern u32 fn_001b0ad8(R3HolderRef *self, R3HolderRef *argument);
extern u32 fn_001b144c(R3HolderRef *self, R3HolderRef *argument);
extern u32 fn_001b55b4(R3HolderRef *self, R3HolderRef *argument);
extern u32 fn_001b72fc(R3HolderRef *self, R3HolderRef *argument);
extern u32 fn_001be18c(R3HolderRef *self, R3HolderRef *argument);
extern u32 fn_001bf928(R3HolderRef *self, R3HolderRef *argument);
extern u32 fn_001c17a4(R3HolderRef *self, R3HolderRef *argument);
extern u32 fn_001d0eac(R3HolderRef *self, R3HolderRef *argument);
extern u32 fn_001d15e4(R3HolderRef *self, R3HolderRef *argument);

u32 r3ct_001858dc_call_then_tail_pair(R3HolderRef *self, R3HolderRef *argument);
u32 r3ct_001b6224_call_then_tail_pair(R3HolderRef *self, R3HolderRef *argument);
u32 r3ct_001c19e8_call_then_tail_pair(R3HolderRef *self, R3HolderRef *argument);
u32 r3ct_001d1230_call_then_tail_pair(R3HolderRef *self, R3HolderRef *argument);
u32 r3ct_00191594_call_then_tail(R3HolderRef *self, R3HolderRef *argument);
u32 r3ct_0019f704_call_then_tail(R3HolderRef *self, R3HolderRef *argument);
u32 r3ct_001a762c_call_then_tail(R3HolderRef *self, R3HolderRef *argument);
u32 r3ct_001baf20_call_then_tail(R3HolderRef *self, R3HolderRef *argument);
u32 r3ct_001c6e00_call_then_tail(R3HolderRef *self, R3HolderRef *argument);
u32 r3ct_001c966c_call_then_tail(R3HolderRef *self, R3HolderRef *argument);
u32 r3ct_0018a1b0_call_tag_then_tail(R3HolderRef *self, R3HolderRef *argument);
u32 r3ct_0018d9a0_call_tag_then_tail(R3HolderRef *self, R3HolderRef *argument);
u32 r3ct_0018d9e0_call_tag_then_tail(R3HolderRef *self, R3HolderRef *argument);
u32 r3ct_0018ddac_call_tag_then_tail(R3HolderRef *self, R3HolderRef *argument);
u32 r3ct_0018e860_call_tag_then_tail(R3HolderRef *self, R3HolderRef *argument);
u32 r3ct_001925b0_call_tag_then_tail(R3HolderRef *self, R3HolderRef *argument);
u32 r3ct_00195ad4_call_tag_then_tail(R3HolderRef *self, R3HolderRef *argument);
u32 r3ct_00195b14_call_tag_then_tail(R3HolderRef *self, R3HolderRef *argument);
u32 r3ct_00196f4c_call_tag_then_tail(R3HolderRef *self, R3HolderRef *argument);
u32 r3ct_00196f8c_call_tag_then_tail(R3HolderRef *self, R3HolderRef *argument);
u32 r3ct_00197ac4_call_tag_then_tail(R3HolderRef *self, R3HolderRef *argument);
u32 r3ct_00199f28_call_tag_then_tail(R3HolderRef *self, R3HolderRef *argument);
u32 r3ct_0019e818_call_tag_then_tail(R3HolderRef *self, R3HolderRef *argument);
u32 r3ct_0019e858_call_tag_then_tail(R3HolderRef *self, R3HolderRef *argument);
u32 r3ct_001a2b74_call_tag_then_tail(R3HolderRef *self, R3HolderRef *argument);
u32 r3ct_001af90c_call_tag_then_tail(R3HolderRef *self, R3HolderRef *argument);
u32 r3ct_001b0b84_call_tag_then_tail(R3HolderRef *self, R3HolderRef *argument);
u32 r3ct_001b0bc4_call_tag_then_tail(R3HolderRef *self, R3HolderRef *argument);
u32 r3ct_001b1558_call_tag_then_tail(R3HolderRef *self, R3HolderRef *argument);
u32 r3ct_001b56a0_call_tag_then_tail(R3HolderRef *self, R3HolderRef *argument);
u32 r3ct_001b74c4_call_tag_then_tail(R3HolderRef *self, R3HolderRef *argument);
u32 r3ct_001be238_call_tag_then_tail(R3HolderRef *self, R3HolderRef *argument);
u32 r3ct_001be310_call_tag_then_tail(R3HolderRef *self, R3HolderRef *argument);
u32 r3ct_001bfa94_call_tag_then_tail(R3HolderRef *self, R3HolderRef *argument);
u32 r3ct_001c1890_call_tag_then_tail(R3HolderRef *self, R3HolderRef *argument);
u32 r3ct_001d0f58_call_tag_then_tail(R3HolderRef *self, R3HolderRef *argument);
u32 r3ct_001d1270_call_tag_then_tail(R3HolderRef *self, R3HolderRef *argument);
u32 r3ct_001d17ac_call_tag_then_tail(R3HolderRef *self, R3HolderRef *argument);
#endif
