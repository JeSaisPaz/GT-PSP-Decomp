/* GT PSP EBOOT 0x0021954C - value conversion wrapper B. */
#include "save.h"

u32 save_arg_to_string_wrap_b(void *out, void *value)
{
    FUN_00257ab8(out, gt_save_arg_tag_004f2ed8);
    return save_arg_to_string(out, value);
}
