/* GT PSP EBOOT 0x0021A03C - getNeedSizeKB script native. */
#include "save.h"

void save_thunk_size(void *out, GtHObject *self, s32 argc, GT_PTR32(GtHObject) *args)
{
    save_native_save(8, out, self, argc, args);
}
