/* GT PSP EBOOT (EU UCES01245 v2.00) - Range 7 engine records. */
#ifndef GT_R7_ENGINE_H
#define GT_R7_ENGINE_H
#include "../include/gt_types.h"

typedef struct R7EngineRecord {
    u32 word_0;
    u8 byte_4;
} R7EngineRecord;

#if __SIZEOF_POINTER__ == 4
_Static_assert(offsetof(R7EngineRecord, word_0) == 0, "R7EngineRecord.word_0");
_Static_assert(offsetof(R7EngineRecord, byte_4) == 4, "R7EngineRecord.byte_4");
#endif

/* @protos */
u16 *engine_record_word_and_next_00343b28(u16 * record, u32 * out);
s32 engine_offset_add_00343b48(s32 base, s32 offset);
s32 engine_record_half_plus_1c_00343bb4(u16 * record);
void engine_record_clear_003447ac(R7EngineRecord * record);
/* @end */
#endif
