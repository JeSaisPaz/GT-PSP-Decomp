/* GT PSP EBOOT 0x00218AD0 - returns the savedata module HObject. */
#include "save.h"

u32 save_module_hvalue(void)
{
    return gt_save_module_hvalue_004f2460;
}
