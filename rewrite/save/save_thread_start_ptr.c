/* 0x002C75B4: thunk to save_thread_start(*p, param). */
#include "save.h"

void save_thread_start_ptr(GT_PTR32(GtSaveThread) *p, const SceUtilitySavedataParam *param)
{
    save_thread_start(GT_LOAD_P(GtSaveThread, *p), param);
}
