/* GT PSP EBOOT (EU UCES01245 v2.00) - non-VFPU skipped/unusual helpers. */
/* Adapted in part from amt911/gran-turismo-decomp, MIT by permission (see THIRD_PARTY.md). */
#ifndef GT_P2R9_MISC_H
#define GT_P2R9_MISC_H

#include "../include/gt_types.h"
#include "../include/gt_fpu.h"

/* Callee-saved machine context block written by EBOOT 0x003772e4. */
typedef struct GtMiscCalleeContext {
    u32 s0, s1, s2, s3, s4, s5, s6, s7;
    u32 sp, fp, ra;
    float f20, f21, f22, f23, f24, f25, f26, f27, f28, f29, f30, f31;
} GtMiscCalleeContext;

/* Object touched by EBOOT 0x001725c0: name string slot at +4, float output at +0xc. */
typedef struct GtMiscVectorOwner {
    u8 unused_0[4];
    u8 string_obj[4];
    u8 unused_8[4];
    GT_PTR32(float) values;
} GtMiscVectorOwner;

#if GT_GUEST_LAYOUT
_Static_assert(offsetof(GtMiscVectorOwner, string_obj) == 0x4, "GtMiscVectorOwner.string_obj");
_Static_assert(offsetof(GtMiscVectorOwner, values) == 0xc, "GtMiscVectorOwner.values");
#endif

/* Guest stack frame locals used by EBOOT 0x001725c0 (offsets match the PSP frame). */
typedef struct GtMiscParseFrame {
    u8 cell_tag;        /* +0x00 */
    u8 text_tag;        /* +0x01 */
    u8 literal_tag;     /* +0x02 */
    u8 string_tag;      /* +0x03 */
    GT_PTR32(u8) literal_data;   /* +0x04 */
    GT_PTR32(u8) text_data;      /* +0x08 */
    u32 text_length;    /* +0x0c */
    u32 literal_length; /* +0x10 */
    GT_PTR32(u8) cell;           /* +0x14 */
    float values[2];    /* +0x18 */
} GtMiscParseFrame;

typedef struct GtMiscStringHeader {
    u32 length;
    u32 capacity;
    s32 refs;
} GtMiscStringHeader;

/* ---- EBOOT globals (address-suffixed externs, resolved to the EBOOT copy) ---- */
extern u32 gen_data_00487d9c;
extern u32 gen_data_00487da0;
extern u8 gen_str_0049ee50[];
extern u32 gen_data_00491408;
extern u32 gen_data_0049140c;
extern u32 gen_data_00491410;
extern u32 gen_data_00491414;
extern u32 gen_data_00491418;
extern u32 gen_data_0049141c;
extern u32 gen_data_00491420;
extern u32 gen_data_00491424;
extern u32 gen_data_00491428;
extern u8 gen_arru8_00570fd0[];
extern u8 gen_arru8_00570fdc[];

/* ---- callees outside this folder ---- */
extern void FUN_00332018(void *dst, u32 value, u32 count);
extern void FUN_00375a88(void *dst, const void *src, u32 length);
extern s32 FUN_00332170(u8 *a, u8 *b, s32 n);
extern void FUN_00384f44(void *out_cell, const void *src);
extern void FUN_00381eb8(void *out_cell, const void *literal, void *tag);
extern s32 FUN_0035c804(void *ref_count_word, s32 delta);
extern void FUN_0038142c(void *header, void *tag);
extern s32 FUN_00183a74(u32 stream, void *cell_slot);
extern void FUN_0018282c(u32 stream, s32 count);
extern u64 FUN_00373bf4(u8 *text);
extern float FUN_0036dec8(u32 low, u32 high);

/* ---- helpers ---- */
static __inline__ __attribute__((unused)) u32 p2r9_misc_pack_le32(const u8 *bytes)
{
    return (u32)bytes[0]
         | ((u32)bytes[1] << 8)
         | ((u32)bytes[2] << 16)
         | ((u32)bytes[3] << 24);
}

static __inline__ __attribute__((unused)) u32 p2r9_misc_string_length(const u8 *chars)
{
    GtMiscStringHeader header;
    __builtin_memcpy(&header, chars - 0xc, sizeof header);
    return header.length;
}

static __inline__ __attribute__((unused)) void p2r9_misc_release_string(u8 *chars, u8 *tag)
{
    if ((chars - 0xc) != gen_arru8_00570fd0 &&
        FUN_0035c804(chars - 4, -1) < 1) {
        FUN_0038142c(chars - 0xc, tag);
    }
}

/* ---- function prototypes (one per written file) ---- */
u32 p2r9_misc_003772e4(GtMiscCalleeContext *context);
u32 p2r9_misc_00325930(u32 *out, const u8 *name, u32 length);
void p2r9_misc_0034ea48(void);
void p2r9_misc_001725c0(GtMiscVectorOwner *self, u32 stream);

#endif
