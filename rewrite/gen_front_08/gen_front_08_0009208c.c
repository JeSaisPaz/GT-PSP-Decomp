/* GT PSP EBOOT 0x0009208c - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_0009208c(GenObj_front_08_arg0_2efb7a *object, void *value2)
{
  s32 state;
  if (((s8) object->f_f0) == '\0')
  {
    state = GT_LOAD_FN(GenVfn_0009208c_1, GT_LOAD_P(GenVt_0009208c_object, object->f_0)->f_24)(object, value2);
    if (state == 0)
    {
      label_1:
      gen_callee_a1491e_00127440(value2);

      return;
    }
  }
  else
  {
    object->f_f4 = object->f_f4 + 1;
    if (object->f_ec == 0)
    {
      state = gen_callee_00938c_00091a88(((void *) object) + 0xb4, value2);
      if (state == 0)
      {
        object->f_f0_u8 = 0;
        gen_callee_22c03f_00090e8c(((void *) object) + 0xb4, object->f_f4);
        return;
      }
    }
    else
      if ((object->f_ec == 1) && ((state = gen_callee_3f5b4b_00091544(((void *) object) + 0xb4, value2), state == 0)))
    {
      object->f_f1 = 1;
      object->f_f0_u8 = 0;
      goto label_1;
    }
  }
  return;
}
