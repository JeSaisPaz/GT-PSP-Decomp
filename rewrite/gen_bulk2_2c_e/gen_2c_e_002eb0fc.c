/* GT PSP EBOOT 0x002eb0fc - leaf helper */
#include "gen_bulk2_2c_e.h"

u32 gen_2c_e_002eb0fc(GenObj_2c_e_arg0_d2ddb7 *object, u32 value2)
{
  s32 state;
  u32 result;
  u32 result2;
  u32 result3;
  u32 result4;
  u32 result5;
  u32 result6;
  u32 result7;
  if (GT_LOAD_P(GenObj_2c_e_GenObjNest_002eb0fc_1, object->f_48)->f_0 == 1)
  {
    state = object->f_18;
    if (3 < state)
      goto label_1;
    if (state < 2)
      goto label_2;
    result7 = object->f_10;
    result2 = object->f_0;
    result3 = object->f_14;
    result4 = object->f_4;
    result5 = object->f_8;
    result6 = object->f_c;
    result = 1;
    label_3:
    result = gen_callee_002e5cd8(result, result2, result3, result4, result5, result6, result7, value2);

  }
  else
  {
    if (GT_LOAD_P(GenObj_2c_e_GenObjNest_002eb0fc_1, object->f_48)->f_0 == 2)
    {
      state = object->f_18;
      label_1:
      if (state == 4)
      {
        result3 = object->f_14;
        result2 = object->f_0;
        result4 = 0xffffffff;
        result = 2;
        result5 = 0;
        result6 = 0;
        result7 = 0;
        goto label_3;
      }

    }
    label_2:
    result = 0xffffffff;

  }
  return result;
}
