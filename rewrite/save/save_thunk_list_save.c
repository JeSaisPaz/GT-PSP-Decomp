/* GT PSP EBOOT 0x0021A07C - listSave script native. */
#include "save.h"

void save_thunk_list_save(void *out, GtHObject *self, s32 argc, GT_PTR32(GtHObject) *args)
{
    save_native_save(5, out, self, argc, args);
}
