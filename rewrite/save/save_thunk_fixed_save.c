/* GT PSP EBOOT 0x0021A05C - fixedSave script native. */
#include "save.h"

void save_thunk_fixed_save(void *out, GtHObject *self, s32 argc, GT_PTR32(GtHObject) *args)
{
    save_native_save(3, out, self, argc, args);
}
