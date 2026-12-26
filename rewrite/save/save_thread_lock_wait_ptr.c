/* 0x002C74F8: thunk to save_thread_lock_wait(*p). */
#include "save.h"

s32 save_thread_lock_wait_ptr(GT_PTR32(GtSaveThread) *p)
{
    return save_thread_lock_wait(GT_LOAD_P(GtSaveThread, *p));
}
