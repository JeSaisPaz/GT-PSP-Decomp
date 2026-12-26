/* GT PSP EBOOT 0x00099d14 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_08_00099d14(GenObj_front_08_arg0_ff2e05 *value)
{
  s32 state;
  u32 word;
  word = 0;
  if (GT_LOAD_P(GenObj_front_08_GenObjNest_00099d14_1, value->f_24)->f_2c == 0)
  {
    state = gen_callee_a3aa0c_00095e34(((void *) value) + 0x28);
    word = 1;
    if (state == 0)
    {
      word = 0;
    }
  }
  return word;
}
