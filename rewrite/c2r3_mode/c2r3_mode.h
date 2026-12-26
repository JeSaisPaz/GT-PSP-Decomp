/* GT PSP EBOOT mode/state/flag helpers. */
#ifndef C2R3_MODE_H
#define C2R3_MODE_H
#include "../include/gt_types.h"

typedef struct R3ModeObj {
    u8 pad_000[0x60];
    u32 mode_bits_60;
    u8 pad_064[0x184];
    u8 state_1e8;
} R3ModeObj;
_Static_assert(offsetof(R3ModeObj, mode_bits_60) == 0x60, "mode_bits_60");
_Static_assert(offsetof(R3ModeObj, state_1e8) == 0x1e8, "state_1e8");

typedef struct R3StateSetterObj {
    u8 pad_000[0x1b4];
    u8 dirty_1b4;
    u8 pad_1b5[0x34];
    u8 state_1e9;
} R3StateSetterObj;
_Static_assert(offsetof(R3StateSetterObj, dirty_1b4) == 0x1b4, "dirty_1b4");
_Static_assert(offsetof(R3StateSetterObj, state_1e9) == 0x1e9, "state_1e9");

typedef struct R3FlagWordObj { u8 pad_000[0x13c]; u32 flags_13c; } R3FlagWordObj;
_Static_assert(offsetof(R3FlagWordObj, flags_13c) == 0x13c, "flags_13c");

typedef struct R3ByteFieldObj { u8 pad_000[0x138]; u8 field_138; } R3ByteFieldObj;
typedef struct R3PointerFieldObj { u8 pad_000[0x138]; GT_PTR32(u32) field_138; } R3PointerFieldObj;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R3PointerFieldObj, field_138) == 0x138, "field_138");
#endif

extern void fn_0027405c(R3ModeObj *obj);
extern u32 fn_00272e88(R3ModeObj *obj);
extern void fn_001b65d4(R3ModeObj *obj);
extern void fn_00165b48(R3ModeObj *obj);
extern u32 fn_001860cc(R3ModeObj *obj, const u8 *table);
extern const u8 table_004880c4[];
extern u32 fn_0031c80c(u8 *member);
extern u32 fn_001b1d48(R3PointerFieldObj *obj, u32 *field);
extern void fn_001852ec(R3StateSetterObj *obj, u32 state);
extern void fn_001b4a6c(R3ModeObj *obj, u32 arg1, u32 arg2);

void r3mode_001b65d4_when_mode1(R3ModeObj *obj);
void r3mode_001b6630_when_mode2(R3ModeObj *obj);
void r3mode_001b668c_when_mode3(R3ModeObj *obj);
u32 r3mode_001b65f8_set_mode2(R3ModeObj *obj);
u32 r3mode_001b6654_set_mode3(R3ModeObj *obj);
u32 r3mode_00186188_when_state1(R3ModeObj *obj);
u32 r3mode_001861d4_when_state2(R3ModeObj *obj);
u32 r3mode_00199050_set_flag_bit1(R3FlagWordObj *obj, u32 bit);
u32 r3mode_001995c0_set_flag_bit0(R3FlagWordObj *obj, u32 bit);
u32 r3mode_001b1828_forward_add(R3ByteFieldObj *obj);
u32 r3mode_001b1e10_forward_field(R3PointerFieldObj *obj);
void r3mode_0018530c_tail_a1_one(R3StateSetterObj *obj);
void r3mode_001b4bac_tail_a2_arg1(R3ModeObj *obj, u32 arg);
#endif
