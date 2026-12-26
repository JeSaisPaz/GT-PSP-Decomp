/* GT PSP EBOOT 0x0021950C - value conversion wrapper A. */
#include "save.h"

void save_arg_to_string_wrap_a(void *out, void *value)
{
    FUN_00257ab8(out, gt_save_arg_tag_004f2ed8);
    save_arg_to_string(out, value);
}
