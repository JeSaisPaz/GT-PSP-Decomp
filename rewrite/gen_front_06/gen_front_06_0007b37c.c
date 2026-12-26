/* GT PSP EBOOT 0x0007b37c - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_06_0007b37c(GenObj_front_06_arg0_879535 *value, void *object2, u32 value3)
{
  s32 state;
  u32 word;
  word = 0;
  if (value->f_20 != '\0')
  {
    state = gen_callee_70d0be_0007f010(value->f_74, object2, value3);
    word = 1;
    if (state == 0)
    {
      word = 0;
    }
  }
  return word;
}
