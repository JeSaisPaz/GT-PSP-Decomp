/* GT PSP EBOOT 0x001ba978 - leaf helper */
#include "p2_b06_01.h"
void fn_str_mmovieface_001ba978(s32 value, s32 value2)
{
  if ((value == 1) && (value2 == 0xffff))
  {
    FUN_0028e114(gen_arru32_004f0d60, gen_str_004a1e74, 0x2e0, gen_code_001ba804, gen_code_001bcd9c, gen_code_001ba828);
    FUN_37d6_00179534(gen_arru32_004f0d50, gen_str_004a1e74, gt_u32_from_ptr((const void *)gen_func_001bd0a8), gt_u32_from_ptr((const void *)gen_func_001bc67c));
    return;
  }
  return;
}
