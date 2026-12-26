/* GT PSP EBOOT 0x00218D60 - class registration callback. */
#include "save.h"

void save_script_module_register(s32 a, s32 b)
{
    if (a == 1 && b == 0xFFFF) {
        FUN_0028e114(gt_save_module_class_004f244c, gt_save_class_name_004a62ec,
                     0x1Cu, &gt_save_hook_00218ae4, &gt_save_hook_00219904,
                     &gt_save_hook_00218b08);
    }
}
