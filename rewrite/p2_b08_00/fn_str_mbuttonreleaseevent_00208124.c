/* GT PSP EBOOT 0x00208124 - leaf helper */
#include "p2_b08_00.h"
void fn_str_mbuttonreleaseevent_00208124(s32 value, s32 value2)
{
  if ((value == 1) && (value2 == 0xffff))
  {
    FUN_8b3a_0028e114(gen_arru32_004f1fe0, gen_str_004a52f8, 0x34, gt_u32_from_ptr((const void *)gen_func_0020806c), gen_code_00208418, gen_code_00208090);
    return;
  }
  return;
}
