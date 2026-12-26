/* GT PSP EBOOT 0x0034255c - leaf helper */
#include "gen_bulk2_33_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_33_retry_0034255c(GenObj_33_retry_arg0_8afc57 *object, u32 value2)
{
  s32 state;
  state = gen_callee_4a74da_00343c50(object, value2);
  if (state != 0)
  {
    state = gen_callee_7bac7c_0032dab4(gen_arrs32_00565170, 0, 0, 0);
    if (state != 0)
    {
      object->f_70_u8 = 0;
      object->f_71 = 0;
      object->f_72 = 0;
      object->f_73 = 0;
      object->f_74_u8 = 0;
      object->f_75 = 0;
      state = gen_callee_8a2027_0032dc14(gen_arru8_00565170, &object->f_70, 6);
      if (state != 0)
      {
        GT_LOAD_FN(GenVfn_0034255c_1, GT_LOAD_P(GenVt_0034255c_object, object->f_0)->f_38)(object, GT_LOAD_P(GenVt_0034255c_object, object->f_0), object->f_70, (s16) object->f_74);
        object->f_8c = 1;
        return 1;
      }
    }
  }
  return 0;
}
