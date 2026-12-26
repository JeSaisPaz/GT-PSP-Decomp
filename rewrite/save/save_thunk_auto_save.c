/* GT PSP EBOOT 0x0021A09C - autoSave script native. */
#include "save.h"

void save_thunk_auto_save(void *out, GtHObject *self, s32 argc, GT_PTR32(GtHObject) *args)
{
    save_native_save(1, out, self, argc, args);
}
