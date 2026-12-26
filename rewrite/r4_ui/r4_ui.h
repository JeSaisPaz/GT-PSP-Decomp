/*
 * GT PSP EBOOT (EU UCES01245 v2.00) - Range 4 small UI/object helpers.
 */
#ifndef GT_R4_UI_H
#define GT_R4_UI_H
#include "../r4_core/r4_core.h"
static __inline__ __attribute__((unused)) u32 r4_ld32a(u32 addr) { return r4_ld32((const void *)(uintptr_t)addr); }
static __inline__ __attribute__((unused)) void r4_st32a(u32 addr, u32 v) { r4_st32((void *)(uintptr_t)addr, v); }
typedef struct R4UiFlagWord {
    u32 value;
} R4UiFlagWord;
_Static_assert(offsetof(R4UiFlagWord, value) == 0, "ui flag word at 0");

typedef struct R4UiSelfPtr00 {
    GT_PTR32(R4UiFlagWord) f_00;
} R4UiSelfPtr00;
_Static_assert(offsetof(R4UiSelfPtr00, f_00) == 0, "ui self pointer at 0");

typedef struct R4UiWord0 {
    u32 f_00;
} R4UiWord0;
_Static_assert(offsetof(R4UiWord0, f_00) == 0, "ui word at 0");

typedef struct R4UiPtr0 {
    GT_PTR32(void) f_00;
} R4UiPtr0;
_Static_assert(offsetof(R4UiPtr0, f_00) == 0, "ui pointer at 0");

typedef struct R4UiSource4 {
    u8 pad[4];
    u32 f_04;
} R4UiSource4;
_Static_assert(offsetof(R4UiSource4, f_04) == 4, "ui source word at 4");

typedef struct R4UiSource8 {
    u8 pad[8];
    u32 f_08;
} R4UiSource8;
_Static_assert(offsetof(R4UiSource8, f_08) == 8, "ui source word at 8");

typedef struct R4UiSource7c {
    u8 pad[0x7c];
    u32 f_7c;
} R4UiSource7c;
_Static_assert(offsetof(R4UiSource7c, f_7c) == 0x7c, "ui source word at 0x7c");

typedef struct R4UiFlags1b0 {
    u8 pad[0x1b0];
    u32 flags;
} R4UiFlags1b0;
_Static_assert(offsetof(R4UiFlags1b0, flags) == 0x1b0, "ui flags at 0x1b0");

typedef struct R4UiFlags1a0 {
    u8 pad[0x1a0];
    u32 flags;
} R4UiFlags1a0;
_Static_assert(offsetof(R4UiFlags1a0, flags) == 0x1a0, "ui flags at 0x1a0");

extern u8 r4_data_00488fd8[];
extern u8 r4_data_00488fe8[];
extern u8 r4_data_00489174[];
extern u8 r4_data_0048942c[];
extern u8 r4_data_00489dac[];
extern u8 r4_data_004f21b0[];
u32 r4_callee_00162da4(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_0016326c(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00163380(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001677ac(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_001db9f0(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00200bdc(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_002579ec(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00257ad8(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_0025ba8c(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00272f20(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00281b1c(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_003167a4(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_0031c920(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_0031c968(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_0031ca54(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_003304e0(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_0033057c(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00331418(u32 a0, u32 a1, u32 a2, u32 a3);
u32 r4_callee_00381eb8(u32 a0, u32 a1, u32 a2, u32 a3);
/* Function prototypes. */
void *r4_build_and_bind_001d35d8(void *self, void *source, void *a2, void *a3);
void *r4_build_and_bind_001d3640(void *self, void *source, void *a2, void *a3);
void *r4_build_and_bind_001d4bb8(void *self, void *source, void *a2, void *a3);
u32 r4_set_field_from_text_001dc4f8(void *self, void *text_ptr, void *a2, void *a3);
u32 r4_set_field_from_text_001dc5c8(void *self, void *text_ptr, void *a2, void *a3);
u32 r4_probe_then_release_001dcfec(void *self, void *slot, void *a2, void *a3);
u32 r4_probe_then_release_00200fec(void *self, void *slot, void *a2, void *a3);
u32 r4_set_field_from_text_00203468(void *self, void *text_ptr, void *a2, void *a3);
u32 r4_assign_under_lock_0020c6c0(void *self, void *source, void *a2, void *a3);
u32 r4_assign_under_lock_0020c770(void *self, void *source, void *a2, void *a3);
u32 r4_assign_under_lock_0020c7c8(void *self, void *source, void *a2, void *a3);
void r4_choose_tail_00213c80(void *self, void *a1, void *a2, void *a3);
void r4_choose_tail_00213cac(void *self, void *a1, void *a2, void *a3);
void r4_choose_tail_00213d24(void *self, void *a1, void *a2, void *a3);
void r4_choose_tail_00213d50(void *self, void *a1, void *a2, void *a3);
void r4_name_assign_00248538(void *self, void *a1, void *a2, void *a3);
void r4_name_assign_00248800(void *self, void *a1, void *a2, void *a3);

#endif
