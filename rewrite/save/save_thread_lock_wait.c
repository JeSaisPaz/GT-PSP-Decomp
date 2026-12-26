/* 0x002C7484: wait for the thread to be idle, call vtable slot 0x20, return result. */
#include "save.h"

s32 save_thread_lock_wait(GtSaveThread *s)
{
    s32 r;
    FUN_00330888(&s->lock);
    if (s->busy != 0) {
        do {
            FUN_00330b2c(&s->lock);
        } while (s->busy != 0);
    }
    GT_LOAD_FN(GtFn_GtSaveThreadVtbl_finish, GT_LOAD_P(const GtSaveThreadVtbl, s->vtbl)->finish)(s);
    r = s->result;
    FUN_00330b24(&s->lock);
    return r;
}
