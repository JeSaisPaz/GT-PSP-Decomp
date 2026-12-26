/* GT PSP EBOOT 0x0001707c - register the MCarCollection class descriptor. */
#include "gtgarage.h"

extern GT_PTR32(void) DAT_004deaac[];
extern const char s_mCarCollection_00494f04[];

void car_collection_register(s32 mode, u32 code)
{
    if (mode == 1 && code == 0xffffu)
        FUN_0028e114((void *)DAT_004deaac, s_mCarCollection_00494f04, 0x1c,
                     (void *)car_collection_class_init, ext_00018890, ext_00017054);
}
