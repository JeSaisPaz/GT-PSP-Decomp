/* 0x002C71BC: returns (*holder)->init_pending. */
#include "save.h"

u32 save_thread_by_ptr(GT_PTR32(GtSaveThread) *holder)
{
    return (u8) (GT_LOAD_P(GtSaveThread, *holder)->init_pending);
}
