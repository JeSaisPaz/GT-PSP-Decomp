/* GT PSP EBOOT 0x000a810c - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

float r2_rem_000a810c_op(GenObj_rem_GenObjNest_000a810c_1 *value, GenObj_rem_arg1_10b5fe *object2)
{
  s32 state;
  float fvalue;
  float fvalue2;
  float fvalue3;
  object2->f_0 = value->f_1c;
  object2->f_4 = value->f_20;
  object2->f_8 = value->f_24;
  object2->f_c = value->f_3c;
  object2->f_10 = value->f_40;
  object2->f_14 = value->f_44;
  fvalue3 = value->f_28;
  state = (s32) ((GenAbsF(fvalue3) + 3.1415927f) / 6.2831855f);
  fvalue = (float) state;
  if (7 < state)
  {
    if (0.0f <= fvalue3)
    {
      fvalue = fvalue * (-6.2831855f);
    }
    else
    {
      fvalue = fvalue * 6.2831855f;
    }
    fvalue3 = fvalue3 + fvalue;
  }
  object2->f_20 = fvalue3;
  fvalue2 = gen_callee_000a80c4(value->f_48);
  object2->f_2c = fvalue2;
  return fvalue2;
}
