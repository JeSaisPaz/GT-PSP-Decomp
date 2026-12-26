/* GT PSP EBOOT 0x002d172c - leaf helper */
#include "gen_bulk2_2c_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_2c_retry_002d172c(GenObj_2c_retry_arg0_affc9d *object, u32 value2)
{
  s32 state;
  if (((float) object->f_1c) == 0.0f)
  {
    return;
  }
  state = object->f_0;
  if (state == 1)
  {
    state = gen_callee_5b93f7_002db39c(object->f_4, object->f_8, object->f_c, value2);
    object->f_10 = state;
  }
  else
    if (state == 2)
  {
    state = gen_callee_ac701a_002db460(object->f_4, object->f_8, object->f_c, value2);
    object->f_10 = state;
  }
  else
  {
    if (state != 0)
    {
      state = object->f_10;
      goto label_1;
    }
    state = gen_callee_ce2446_002db258(object->f_4, object->f_c, value2);
    object->f_10 = state;
  }
  state = object->f_10;
  label_1:
  if ((-1) < state)
  {
    gen_callee_e4b48c_002d16ac(object);
  }

  if ((value2 & 1) == 0)
  {
    object->f_10 = -1;
  }
  return;
}
