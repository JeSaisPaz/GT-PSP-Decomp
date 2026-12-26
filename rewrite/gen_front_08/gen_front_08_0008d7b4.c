/* GT PSP EBOOT 0x0008d7b4 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_08_0008d7b4(GenObj_front_08_arg0_158d7d *object, u32 value2, u32 value3)
{
  s32 state;
  u32 word;
  state = (u32) gen_callee_629981_0008d124(value2, value3);
  if (state != 0)
  {
    word = object->f_0;
    object->f_0 = value2;
    object->f_a4 = word;
    object->f_a8 = object->f_4;
    object->f_4 = value3;
    gen_callee_f0731d_0008b53c(((void *) object) + 8, value2, value3);
    object->f_ac = 1;
  }
  return (u8) (state != 0);
}
