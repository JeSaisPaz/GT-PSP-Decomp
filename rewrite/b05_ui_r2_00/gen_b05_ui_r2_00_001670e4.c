/* GT PSP EBOOT 0x001670e4 - leaf helper */
#include "b05_ui_r2_00.h"
void gen_b05_ui_r2_00_001670e4(Arg0Object_5e8c96 *value, u32 value2)
{
  LocalView_b05_ui_r2_00_001670e4_tmp *object_ptr;
  FUN_001b6654(value);
  object_ptr = FUN_91c7_001b94dc(value);
  if (object_ptr != 0)
  {
    object_ptr->u32_14c = value2;
    fn_str_mtransform_d3c4_00166d58(value);
    if (value->s32_d0 != 0)
    {
      fn_str_ontimeout_c420_00161b24(value->s32_d0, value2, value);
    }
  }
  value->u32_e0 = value->u32_e0 | 0x100000;
  value->u32_e4 = value->u32_e4 | 4;
  return;
}
