/* GT PSP EBOOT 0x0038a360 - leaf helper */
#include "r7u_std.h"

void r7u_std_0038a360(R7uObj_0038a360_object *object, u32 value2, u32 value3, u32 value4, u32 value5, float fvalue6, float fvalue7, u32 value8, float fvalue9, float fvalue10)
{
  if (object == 0)
  {
    return;
  }
  ((R7uFn_void_void) (GT_LOAD_FN(R7uCode, *((GT_FNPTR32(R7uCode) *) (GT_LOAD_P(void, object->f_0) + 4)))))(object, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), value5, fvalue6, fvalue7, gt_ptr_from_u32(value8), fvalue9, fvalue10);
  return;
}
