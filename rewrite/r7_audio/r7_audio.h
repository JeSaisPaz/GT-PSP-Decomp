/* GT PSP EBOOT (EU UCES01245 v2.00) - Range 7 audio helpers. */
#ifndef GT_R7_AUDIO_H
#define GT_R7_AUDIO_H

#include "../include/gt_types.h"

static __inline__ __attribute__((unused)) u32 r7au_clz32(u32 value)
{
    return value ? (u32)__builtin_clz(value) : 32u;
}

typedef struct R7AuListEntry {
    GT_PTR32(struct R7AuListEntry) next;
    u32 bucket;
} R7AuListEntry;

typedef struct R7AuBucketTable {
    u8 reserved[0x4c];
    GT_PTR32(GT_PTR32(R7AuListEntry)) buckets;
} R7AuBucketTable;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7AuBucketTable, buckets) == 0x4c, "R7AuBucketTable.buckets");
_Static_assert(sizeof(R7AuListEntry) == 8, "R7AuListEntry size");
_Static_assert(offsetof(R7AuListEntry, bucket) == 4, "R7AuListEntry.bucket");
#endif

s32 audio_clz_count_0037d5dc(u32 value);
u32 audio_strip_trailing_zeroes_0037d5e4(u32 *inout);
u64 audio_double_exponent_scale_0037dd1c(u32 unused, u32 high_word);
void audio_bucket_push_front_0037e318(R7AuBucketTable *table, R7AuListEntry *entry);
void audio_fill_bytes_0037fb00(u8 *dst, u8 value, u32 count);
void audio_copy_bytes_0037fb24(u8 *dst, const u8 *src, u32 count);

#endif
