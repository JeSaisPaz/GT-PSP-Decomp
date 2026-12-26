/* GT PSP EBOOT 0x0008d710 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_08_0008d710(GenObj_front_08_arg0_c5d48d *object, void *value2, u32 value3)
{
  s32 state;
  u32 word;
  if ((((u32) object->f_4) < value3) || ((state = (u32) gen_callee_b9aeb5_0008d124(value2, value3), state == 0)))
  {
    word = 0;
  }
  else
  {
    object->f_4 = value3;
    gen_callee_4306e1_00375a88(GT_LOAD_P(u32, object->f_0), value2, value3);
    gen_callee_61ff00_0008b53c(((void *) object) + 8, GT_LOAD_P(u32, object->f_0), object->f_4);
    word = 1;
  }
  return word;
}
