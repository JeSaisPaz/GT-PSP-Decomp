/* GT PSP EBOOT 0x0034e308 - fill one entry and the mode byte of a stream task */
#include "r7_stream.h"

void stream_task_assign_0034e308(R7StreamTask *task, s32 index, u32 value, u8 mode, u16 extra)
{
    R7StreamEntry *entry;

    entry = task->entries + index;
    entry->extra = extra;
    entry->value = value;
    task->mode = mode;
}
