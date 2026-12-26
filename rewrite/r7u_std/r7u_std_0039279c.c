/* GT PSP EBOOT 0x0039279c - leaf helper */
#include "r7u_std.h"

void r7u_std_0039279c(u32 value, R7uObj_0039279c_object2 *object2, u32 value3, float fvalue4)
{
  R7uObj_0039279c_ptr *ptr;
  (void) value;
  if (object2 == 0)
  {
    return;
  }
  ptr = (R7uObj_0039279c_ptr *) GT_LOAD_P(void, object2->f_0);
  if (ptr != 0)
  {
    ((R7uFn_void_vp) (GT_LOAD_FN(R7uCode, *((GT_FNPTR32(R7uCode) *) (GT_LOAD_P(void, ptr->f_0) + 0x2c)))))(ptr, object2, gt_ptr_from_u32(value3), 0, 0, 0, fvalue4, 0.0f, 0.0f, 0.0f);
    GT_STORE_P(object2->f_0 , 0);
  }
  r7u_callee2_00360654(object2);
  return;
}
