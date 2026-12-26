/* GT PSP EBOOT 0x001670a8 - leaf helper */
#include "b05_ui_r2_00.h"
u32 gen_b05_ui_r2_00_001670a8(Arg0Object_83da0f *value)
{
  if ((value->u32_e0 & 0x100000) != 0)
  {
    fn_str_mtransform_d3c4_00166d58(value);
  }
  return value->u32_a0;
}
