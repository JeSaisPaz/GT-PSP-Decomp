/* GT PSP EBOOT arithmetic, range-clamp, lock and constructor helpers. */
#ifndef C2R3_OPS_H
#define C2R3_OPS_H
#include "../include/gt_types.h"

typedef struct R3Counter { u32 accumulator; } R3Counter;
typedef struct R3ModuloContext { u32 reserved_00; } R3ModuloContext;

typedef struct R3RangeObj {
    u8 pad_000[0x120];
    float clamped_120;
    float upper_limit_124;
    float lower_limit_128;
    float mirror_12c;
    float mirror_130;
    u8 pad_134[8];
    u32 flags_13c;
    u8 pad_140[8];
    float result_148;
} R3RangeObj;
_Static_assert(offsetof(R3RangeObj, clamped_120) == 0x120, "clamped_120");
_Static_assert(offsetof(R3RangeObj, upper_limit_124) == 0x124, "upper_limit_124");
_Static_assert(offsetof(R3RangeObj, lower_limit_128) == 0x128, "lower_limit_128");
_Static_assert(offsetof(R3RangeObj, flags_13c) == 0x13c, "flags_13c");
_Static_assert(offsetof(R3RangeObj, mirror_12c) == 0x12c, "mirror_12c");
_Static_assert(offsetof(R3RangeObj, mirror_130) == 0x130, "mirror_130");
_Static_assert(offsetof(R3RangeObj, result_148) == 0x148, "result_148");

typedef struct R3SimpleFlag { u8 pad_000[0x20]; u32 cleared_word; } R3SimpleFlag;
_Static_assert(offsetof(R3SimpleFlag, cleared_word) == 0x20, "cleared_word");

typedef struct R3RowCouple { float first; float second; } R3RowCouple;
_Static_assert(sizeof(R3RowCouple) == 8, "R3RowCouple");

typedef struct R3OpsFlagsObj { u8 pad_000[0x58]; u32 compared_word; } R3OpsFlagsObj;
_Static_assert(offsetof(R3OpsFlagsObj, compared_word) == 0x58, "compared_word");

extern u32 r3_marker_004f2fdc;
extern u8 r3_empty_table_00570fdc[];

typedef struct R3OpsEntry { u8 pad_000[0x20]; float value_20; float value_24; } R3OpsEntry;
_Static_assert(sizeof(R3OpsEntry) == 0x28, "R3OpsEntry");
typedef struct R3OpsTableObj { u8 pad_000[0xa8]; GT_PTR32(R3OpsEntry) entries; } R3OpsTableObj;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R3OpsTableObj, entries) == 0xa8, "entries");
#endif

extern u32 nested_lock_count_004f0c54;
extern u8 nested_lock_mutex_004f0c2c[];
extern void mutex_lock_003304e0(u8 *mutex);
extern void mutex_unlock_0033057c(u8 *mutex);

typedef struct R3LinkNode { u8 pad_000[4]; u32 active; } R3LinkNode;
typedef struct R3LinkOwner { u8 pad_000[0x3c]; GT_PTR32(R3LinkNode) link; } R3LinkOwner;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R3LinkOwner, link) == 0x3c, "link");
#endif

typedef struct R3CtorObj { GT_PTR32(u8) vtable; GT_PTR32(void) owner; u32 cleared_words[5]; } R3CtorObj;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R3CtorObj, owner) == 4, "owner");
_Static_assert(offsetof(R3CtorObj, cleared_words) == 8, "cleared_words");
#endif
extern u8 r3_vtable_004caf10[];
extern void fn_001b66b0(void *owner, R3CtorObj *obj, void *owner_copy);

typedef struct R3TableOwner { GT_PTR32(u8) table_00; } R3TableOwner;
#if defined(__SIZEOF_POINTER__) && __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R3TableOwner, table_00) == 0, "table_00");
#endif

typedef struct R3Elem { u32 begin_word; u32 end_word; u32 capacity_word; } R3Elem;
typedef struct R3IndexedObj {
    u8 prefix_000[0x160];
    R3Elem elems[2];
    u32 span_index;
} R3IndexedObj;
_Static_assert(offsetof(R3IndexedObj, elems) == 0x160, "elems");
_Static_assert(offsetof(R3IndexedObj, span_index) == 0x178, "span_index");

u32 r3ops_001899e8_mod_add(R3ModuloContext *context, R3Counter *counter, u32 modulus, u32 delta);
u32 r3ops_0019906c_clamp_flags(R3RangeObj *obj, float input);
float r3ops_001990d0_clamp_store(R3RangeObj *obj, float input);
void r3ops_001b47b8_nested_unlock(void);
void r3ops_001b4980_nested_lock(void);
void r3ops_001b483c_init_child(R3CtorObj *obj, void *owner);
void *r3ops_001b6b0c_owner_or_link(R3LinkOwner *obj);
u32 r3ops_001c9fc4_span_count(R3IndexedObj *obj);
u32 r3ops_001921cc_fail_and_zero(R3SimpleFlag *obj);
void r3ops_001921e4_copy_pair(R3RowCouple *dest_base, u32 index, const R3RowCouple *src);
u32 r3ops_001990b0_store_12c_flags(R3RangeObj *obj, float input);
u32 r3ops_0019914c_store_130_flags(R3RangeObj *obj, float input);
float r3ops_0019cb98_entry20(R3OpsTableObj *obj, u32 index);
float r3ops_0019cbb4_entry24(R3OpsTableObj *obj, u32 index);
R3TableOwner *r3ops_001c1700_set_table(R3TableOwner *owner);
u32 r3ops_001b6f28_differs(R3OpsFlagsObj *obj);
#endif
