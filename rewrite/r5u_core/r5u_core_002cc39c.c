/* GT PSP EBOOT 0x002cc39c - leaf helper */
#include "r5u_core.h"

u32 r5u_core_002cc39c(R5uObj_002cc39c_object *object)
{
  R5uFrame_002cc39c frame;
  GT_STORE_P(frame.f_20 , r5u_tbl_004d2be8);
  frame.f_1c = r5u_callee2_002f6a04();
  frame.f_18 = r5u_callee_002f6a1c();
  return GT_LOAD_FN(R5uVfn_002cc39c_1, GT_LOAD_P(R5uVt_002cc39c_object, object->f_0)->f_50)(object, &frame.f_20);
}
