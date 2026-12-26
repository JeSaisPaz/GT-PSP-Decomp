/* GT PSP EBOOT (EU UCES01245 v2.00) - hand-fixed generator skips (r5_28/r5_2b). */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md) */
#ifndef R5_UP116_H
#define R5_UP116_H
#include "../include/gt_types.h"

typedef struct R5Up116_DoubleValue {
    u8 pad_0[0x18];
    u32 low;   /* 0x18 */
    u32 high;  /* 0x1c */
} R5Up116_DoubleValue;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Up116_DoubleValue, low) == 0x18, "R5Up116_DoubleValue.low");
_Static_assert(offsetof(R5Up116_DoubleValue, high) == 0x1c, "R5Up116_DoubleValue.high");
#endif

typedef struct R5Up116_HRef {
    GT_PTR32(void) object;
} R5Up116_HRef;

typedef struct R5Up116_Entry {
    u8 name[0x80];
    u32 words[8];
    u32 id;
} R5Up116_Entry;
_Static_assert(sizeof(R5Up116_Entry) == 0xa4, "R5Up116_Entry size");
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Up116_Entry, words) == 0x80, "R5Up116_Entry.words");
_Static_assert(offsetof(R5Up116_Entry, id) == 0xa0, "R5Up116_Entry.id");
#endif

typedef struct R5Up116_Db {
    R5Up116_Entry entries[32];
    s32 count; /* 0x1480 */
} R5Up116_Db;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Up116_Db, count) == 0x1480, "R5Up116_Db.count");
#endif

typedef struct __attribute__((packed)) R5Up116_Source {
    u32 words[8];
} R5Up116_Source;


typedef struct R5Up116_Bf81c {
    s32 f_0;
    u8 pad_4[0x188];
    u8 f_18c[0x28];
    u8 f_1b4;
    u8 f_1b5;
    u8 f_1b6;
} R5Up116_Bf81c;
#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R5Up116_Bf81c, f_18c) == 0x18c, "R5Up116_Bf81c.f_18c");
_Static_assert(offsetof(R5Up116_Bf81c, f_1b4) == 0x1b4, "R5Up116_Bf81c.f_1b4");
_Static_assert(offsetof(R5Up116_Bf81c, f_1b5) == 0x1b5, "R5Up116_Bf81c.f_1b5");
_Static_assert(offsetof(R5Up116_Bf81c, f_1b6) == 0x1b6, "R5Up116_Bf81c.f_1b6");
#endif

extern s64 up116_callee_0036d328(u32 low, u32 high, u32 zero, u32 one_hi);
extern s64 up116_callee_0036d2b0(u32 low, u32 high, u32 zero, u32 one_hi);
extern void up116_callee_00287098(R5Up116_HRef *out, u32 unused, u32 low, u32 high);
extern void up116_callee_00257ad8(void *holder, void *object);
extern u32 up116_callee_002579ec(R5Up116_HRef *ref);
extern s32 up116_callee_00331fd8(const u8 *a, const u8 *b);
extern void up116_callee_00325930(void *dst, const void *src, u32 size);
extern void up116_callee_00325798(void *state, const u8 *data, u32 size);
extern void up116_callee_003304e0(void *object);
extern void up116_callee_002bf7c8(void *object);
extern u32 up116_callee_002bf6e0(void *object, u8 *buffer);
extern void up116_callee_0033057c(void *object);
extern u32 up116_callee_00325e88(u32 init, const u8 *data, u32 size);
extern void up116_callee_00378830(R5Up116_Entry *entry, const u8 *name, u32 size);

u32 r5_up116_00287b2c(R5Up116_DoubleValue *value, void *holder);
u32 r5_up116_00287b9c(R5Up116_DoubleValue *value, void *holder);
u32 r5_up116_00287c0c(R5Up116_DoubleValue *value, void *holder);
u32 r5_up116_00287c94(R5Up116_DoubleValue *value, void *holder);
u32 r5_up116_002b3ff4(R5Up116_Db *value, const u8 *extra, const u8 *data, u32 length);
u32 r5_up116_002b4104(R5Up116_Db *value, const u8 *extra, const R5Up116_Source *source, const u32 *fourth);
u32 r5_up116_002bf81c(R5Up116_Bf81c *value);

#endif
