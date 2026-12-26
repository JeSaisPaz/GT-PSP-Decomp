/* GT PSP EBOOT 0x0038a080 - leaf helper */
#include "r7u_std.h"

u32 r7u_std_0038a080(R7uObj_0038a080_object *object, u32 value2, u32 value3, float fvalue4)
{
  R7uObj_0038a080_ptr *ptr;
  ptr = (R7uObj_0038a080_ptr *) GT_LOAD_P(void, object->f_38);
  GT_STORE_P(object->f_0 , &r7u_ptr_004badf8);
  if (ptr != 0)
  {
    ((R7uFn_void_vp) (GT_LOAD_FN(R7uCode, *((GT_FNPTR32(R7uCode) *) (GT_LOAD_P(void, ptr->f_0) + 4)))))(ptr, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), 0, 0, 0, fvalue4, 0.0f, 0.0f, 0.0f);
  }
  GT_STORE_P(object->f_0 , &r7u_ptr_004b3440);
  return r7u_callee_002794e4(object);
}
