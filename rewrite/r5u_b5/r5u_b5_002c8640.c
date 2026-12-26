/* GT PSP EBOOT 0x002c8640 - wait for lock byte then dispatch vtable slot 0x20. */
#include "r5u_b5.h"

s32 r5u_b5_002c8640(R5uB5Obj_002c8640 *object)
{
 s32 result;
 r5u_callee_00330888(&object->f_60[0]);
 while (object->f_8d != 0)
 {
  r5u_callee_00330b2c(&object->f_60[0]);
 }
 GT_LOAD_FN(GtFn_R5uB5Vt_002c8640_f_20, GT_LOAD_P(R5uB5Vt_002c8640, object->f_0)->f_20)(object);
 result = object->f_90;
 r5u_callee_00330b24(&object->f_60[0]);
 return result;
}
