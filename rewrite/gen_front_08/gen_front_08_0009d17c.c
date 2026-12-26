/* GT PSP EBOOT 0x0009d17c - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_08_0009d17c(GenObj_front_08_arg0_4fd16f *value)
{
  s32 offset;
  s32 offset2;
  gen_callee_a875ed_003304e0(((void *) value) + 4);
  if (0 < value->f_38)
  {
    offset2 = 0;
    offset = 0;
    do
    {
      offset2 = offset2 + 1;
      gen_callee_ed737f_0009d004(value->f_3c + offset);
      offset = offset + 0x7c;
    }
    while (offset2 < value->f_38);
  }
  return gen_callee_bdf83c_0033057c(((void *) value) + 4);
}
