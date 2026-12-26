/* GT PSP EBOOT 0x0021A93C - fixedLoad script native. */
#include "save.h"

u32 save_thunk_fixed_load(void *out, GtHObject *self, s32 argc, GT_PTR32(GtHObject) *args)
{
    return save_native_load(2, out, self, argc, args);
}
