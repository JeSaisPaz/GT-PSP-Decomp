/* GT PSP EBOOT 0x001c9fc4 - element count of the selected indexed span. */
#include "c2r3_ops.h"
u32 r3ops_001c9fc4_span_count(R3IndexedObj *obj)
{
    R3Elem *span = &obj->elems[obj->span_index];
    return (u32)(((s32)(span->end_word - span->begin_word)) >> 2);
}
