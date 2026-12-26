/* GT PSP EBOOT 0x0021A97C - autoLoad script native. */
#include "save.h"

u32 save_thunk_auto_load(void *out, GtHObject *self, s32 argc, GT_PTR32(GtHObject) *args)
{
    return save_native_load(0, out, self, argc, args);
}
