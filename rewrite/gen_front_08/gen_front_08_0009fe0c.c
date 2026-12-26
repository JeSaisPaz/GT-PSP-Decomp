/* GT PSP EBOOT 0x0009fe0c - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_08_0009fe0c(GenObj_front_08_arg0_6216ce *value, u32 value2)
{
  u32 result;
  s32 state;
  u8 word;
  word = 0;
  if (value->f_18 != 0)
  {
    result = gen_callee_82de9a_00138780(value->f_18, value2);
    state = gen_callee_d5575d_00150670(gt_ptr_from_u32(result));
    word = state != 0;
  }
  return (u8) (word);
}
