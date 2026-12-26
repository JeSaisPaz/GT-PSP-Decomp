/* 0x002C7358: thunk to save_thread_get_result_locked(*p). */
#include "save.h"

s32 save_thread_get_result_ptr(GT_PTR32(GtSaveThread) *p)
{
    return save_thread_get_result_locked(GT_LOAD_P(GtSaveThread, *p));
}
