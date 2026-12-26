/* 0x002C7548: start a savedata request on the thread. */
#include "save.h"

void save_thread_start(GtSaveThread *s, const SceUtilitySavedataParam *param)
{
    FUN_00330888(&s->lock);
    save_thread_lock_wait(s);
    GT_STORE_P(s->param , param);
    s->result = 0;
    GT_LOAD_FN(GtFn_GtSaveThreadVtbl_start, GT_LOAD_P(const GtSaveThreadVtbl, s->vtbl)->start)(s);
    s->init_pending = 1;
    FUN_00330b24(&s->lock);
}
