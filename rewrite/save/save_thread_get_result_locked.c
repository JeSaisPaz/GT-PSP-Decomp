/* 0x002C730C: lock, read result field, unlock. */
#include "save.h"

s32 save_thread_get_result_locked(GtSaveThread *s)
{
    s32 r;
    FUN_00330888(&s->lock);
    r = s->result;
    FUN_00330b24(&s->lock);
    return r;
}
