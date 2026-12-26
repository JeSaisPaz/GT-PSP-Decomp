/* GT PSP EBOOT 0x0021A95C - listLoad script native. */
#include "save.h"

u32 save_thunk_list_load(void *out, GtHObject *self, s32 argc, GT_PTR32(GtHObject) *args)
{
    return save_native_load(4, out, self, argc, args);
}
