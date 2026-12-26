/* GT PSP EBOOT 0x0021A3D0 - fixedDelete script native. */
#include "save.h"

u32 save_thunk_fixed_delete(void *out, GtHObject *self, s32 argc, GT_PTR32(GtHObject) *args)
{
    return save_native_delete(10, out, self, argc, args);
}
