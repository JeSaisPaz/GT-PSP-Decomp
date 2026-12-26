/* GT PSP EBOOT 0x002cc2c8 - lock state, dispatch then finish or forward. */
#include "r5u_b6.h"

void r5u_b6_002cc2c8(R5uB6Obj_002cc2c8 *object, float fvalue)
{
 s32 result;
 r5u_callee_00330888(&object->f_lock[0]);
 result = object->f_60;
 r5u_callee_00330b24(&object->f_lock[0]);
 GT_LOAD_FN(GtFn_R5uB6Vt_002cc2c8_f_48, GT_LOAD_P(R5uB6Vt_002cc2c8, object->f_0)->f_48)(object);
 if (result != 0)
 {
  return;
 }
 GT_LOAD_FN(GtFn_R5uB6Vt_002cc2c8_f_44, GT_LOAD_P(R5uB6Vt_002cc2c8, object->f_0)->f_44)(object);
 if (object->f_5d == 0)
 {
  GT_LOAD_FN(GtFn_R5uB6Vt_002cc2c8_f_28, GT_LOAD_P(R5uB6Vt_002cc2c8, object->f_0)->f_28)(object, fvalue);
 }
 else
 {
  GT_LOAD_FN(GtFn_R5uB6Vt_002cc2c8_f_0, GT_LOAD_P(R5uB6Vt_002cc2c8, object->f_0)->f_0)(object, fvalue);
 }
}
