/* GT PSP EBOOT 0x001bf754 - leaf helper */
#include "gen_c2r3_sample.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void fn_str_mmotionevent_001bf754(s32 value, s32 value2)
{
  if ((value == 1) && (value2 == 0xffff))
  {
    gen_callee_0028e114(gen_arru32_004f0e2c, gen_str_004a2240, 0x2c, gen_func_001bf5fc, gen_code_001bf8b0, gen_code_001bf620);
    return;
  }
  return;
}
