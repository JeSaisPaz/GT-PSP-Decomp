/* GT PSP EBOOT 0x0021A3F0 - listAllDelete script native. */
#include "save.h"

u32 save_thunk_list_all_delete(void *out, GtHObject *self, s32 argc, GT_PTR32(GtHObject) *args)
{
    return save_native_delete(7, out, self, argc, args);
}
