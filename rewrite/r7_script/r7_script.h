/* GT PSP EBOOT (EU UCES01245 v2.00) - Range 7 script runtime helpers. */
#ifndef GT_R7_SCRIPT_H
#define GT_R7_SCRIPT_H

#include "../include/gt_types.h"

typedef struct R7ScriptRefCount {
    u32 reserved_0;
    s32 count;
} R7ScriptRefCount;

typedef struct R7ScriptQuad {
    u32 word[4];
} R7ScriptQuad;

typedef struct R7ScriptU32Pair {
    u32 first;
    u32 second;
} R7ScriptU32Pair;

typedef struct R7ScriptBlock7 {
    u32 word[7];
} R7ScriptBlock7;

typedef struct R7ScriptBlock11 {
    u32 word[11];
} R7ScriptBlock11;

typedef struct R7ScriptDualRef {
    u32 first;
    GT_PTR32(R7ScriptRefCount) first_ref;
    u32 third;
    GT_PTR32(R7ScriptRefCount) second_ref;
} R7ScriptDualRef;

typedef struct R7ScriptHeapItem {
    float key;
    float tie;
} R7ScriptHeapItem;

typedef struct R7ScriptCounter {
    u32 word0;
    u32 low;
    u32 high;
    s32 total;
} R7ScriptCounter;

#if __SIZEOF_POINTER__ == 4
_Static_assert(sizeof(R7ScriptRefCount) == 8, "R7ScriptRefCount size");
_Static_assert(offsetof(R7ScriptRefCount, count) == 4, "R7ScriptRefCount.count");
_Static_assert(sizeof(R7ScriptQuad) == 16, "R7ScriptQuad size");
_Static_assert(sizeof(R7ScriptU32Pair) == 8, "R7ScriptU32Pair size");
_Static_assert(sizeof(R7ScriptBlock7) == 28, "R7ScriptBlock7 size");
_Static_assert(sizeof(R7ScriptBlock11) == 44, "R7ScriptBlock11 size");
_Static_assert(sizeof(R7ScriptDualRef) == 16, "R7ScriptDualRef size");
_Static_assert(offsetof(R7ScriptDualRef, first_ref) == 4, "R7ScriptDualRef.first_ref");
_Static_assert(offsetof(R7ScriptDualRef, third) == 8, "R7ScriptDualRef.third");
_Static_assert(offsetof(R7ScriptDualRef, second_ref) == 12, "R7ScriptDualRef.second_ref");
_Static_assert(sizeof(R7ScriptCounter) == 16, "R7ScriptCounter size");
#endif
_Static_assert(offsetof(R7ScriptRefCount, count) == 4, "R7ScriptRefCount.count offset");

R7ScriptQuad *script_copy_quad_range_003851ec(R7ScriptQuad *first, R7ScriptQuad *end, R7ScriptQuad *dest);
void script_ring_add_high_00385dac(R7ScriptCounter *counter, s32 delta);
void script_ring_add_low_00385dd4(R7ScriptCounter *counter, s32 delta);
u16 *script_copy_u16_range_00386654(u16 *first, u16 *end, u16 *dest);
void script_fill_u16_count_00386684(u16 *dest, s32 count, const u16 *value);
u16 *script_copy_u16_range_003866ac(u16 *first, u16 *end, u16 *dest);
void script_fill_u16_range_003866d8(u16 *first, u16 *end, const u16 *value);
u16 *script_copy_u16_range_003866fc(u16 *first, u16 *end, u16 *dest);
void script_copy_u16_count_003867d0(u16 *dest, s32 count, const u16 *value);
u16 *script_copy_u16_range_003867f8(u16 *first, u16 *end, u16 *dest);
u8 *script_copy_u16_span_00388fa8(u8 *first, u8 *end, u8 *dest);
u8 *script_copy_u16_span_00388ff0(u8 *first, u8 *end, u8 *dest);
void script_variadic_spill_stub_0038a380(void);
void script_fill_u8_range_0038a4e0(u8 *first, u8 *end, const u8 *value);
R7ScriptU32Pair *script_copy_pair_range_0038a770(R7ScriptU32Pair *first, R7ScriptU32Pair *end, R7ScriptU32Pair *dest);
void script_copy_u32_range_0038a87c(u32 *first, u32 *end, u32 *dest);
void script_clear_quad_0038ad84(R7ScriptQuad *quad);
R7ScriptDualRef *script_copy_dual_ref_range_0038b7a0(R7ScriptDualRef *first, R7ScriptDualRef *end, R7ScriptDualRef *dest);
R7ScriptDualRef *script_copy_dual_ref_range_0038bfa8(R7ScriptDualRef *first, R7ScriptDualRef *end, R7ScriptDualRef *dest);
R7ScriptDualRef *script_copy_dual_ref_range_0038c45c(R7ScriptDualRef *first, R7ScriptDualRef *end, R7ScriptDualRef *dest);
void script_clear_eleven_words_0038c7c4(R7ScriptBlock11 *block);
void script_heap_sift_up_0038e790(R7ScriptHeapItem *heap, s32 index, s32 floor, const R7ScriptHeapItem *item);
void script_fill_pair_range_0038e974(R7ScriptU32Pair *first, R7ScriptU32Pair *end, const R7ScriptU32Pair *value);
R7ScriptU32Pair *script_copy_pair_range_0038eb58(R7ScriptU32Pair *first, R7ScriptU32Pair *end, R7ScriptU32Pair *dest);
void script_copy_pair_count_0038eb90(R7ScriptU32Pair *dest, s32 count, const R7ScriptU32Pair *value);
R7ScriptU32Pair *script_copy_pair_range_0038ebc0(R7ScriptU32Pair *first, R7ScriptU32Pair *end, R7ScriptU32Pair *dest);
void script_copy_pair_count_0038ebf8(R7ScriptU32Pair *dest, s32 count, const R7ScriptU32Pair *value);
u32 *script_copy_u32_range_00396594(u32 *first, u32 *end, u32 *dest);
void script_clear_seven_words_00396b4c(R7ScriptBlock7 *block);

#endif
