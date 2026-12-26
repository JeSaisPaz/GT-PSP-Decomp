#include "save.h"

void save_thread_pump(GtSaveThread *s)
{
    s32 st;
    s32 rc;
    FUN_00330888(&s->lock);
    st = sceUtilitySavedataGetStatus();
    if (s->init_pending == 0 || (u32)(st - 1) < 4u) {
        if (st == 2) {
            sceUtilitySavedataUpdate(1);
        } else if (st == 3) {
            sceUtilitySavedataShutdownStart();
        } else if (st == 0 && s->busy != 0) {
            s->busy = 0;
            FUN_00330ca0(&s->lock);
        }
    } else {
        rc = sceUtilitySavedataInitStart(GT_LOAD_P(const SceUtilitySavedataParam, s->param));
        s->result = rc;
        if (rc == 0)
            s->busy = 1;
        s->init_pending = 0;
    }
    FUN_00330b24(&s->lock);
}
