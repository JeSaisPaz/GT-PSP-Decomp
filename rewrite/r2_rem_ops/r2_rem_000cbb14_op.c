/* GT PSP EBOOT 0x000cbb14 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

float r2_rem_000cbb14_op(GenObj_rem_arg0_8e8eb6 *object, GenObj_rem_arg1_9e7cf8 *object2)
{
  u32 *handle;
  float fvalue;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  float fvalue5;
  float fvalue6;
  fvalue3 = object->f_144;
  handle = gen_callee_000d6788(object->f_0, object->f_10);
  fvalue5 = gen_callee_000cba9c(fvalue3, gt_fpu_from_bits(*handle), object);
  fvalue = gen_callee_000cb414(object->f_140, object);
  object->f_114 = fvalue;
  fvalue = gen_callee_000cb4ac(fvalue5, object);
  object->f_120 = fvalue;
  fvalue = GT_LOAD_FN(GenVfn_000cbb14_1, GT_LOAD_P(GenVt_000cbb14_object2, object2->f_0)->f_1c)(object2);
  fvalue = gen_callee_000cb4f8(fvalue, object);
  object->f_118 = fvalue;
  fvalue2 = (float) gen_callee_000cb554(object);
  object->f_11c = fvalue2;
  fvalue6 = fvalue2 * ((((float) object->f_114) * ((float) object->f_120)) * ((float) object->f_118));
  fvalue4 = (fvalue6 * 1000.0f) * 0.016683333f;
  if (0.0f < fvalue4)
  {
    fvalue = GT_LOAD_FN(GenVfn_000cbb14_1, GT_LOAD_P(GenVt_000cbb14_object2, object2->f_0)->f_1c)(object2);
    gen_callee_000cb5f4(fvalue6, fvalue5, fvalue, object);
  }
  else
  {
    object->f_bc = 0;
    fvalue4 = 0.0f;
  }
  return fvalue4;
}
