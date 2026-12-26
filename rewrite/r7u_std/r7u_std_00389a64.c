/* GT PSP EBOOT 0x00389a64 - leaf helper */
#include "r7u_std.h"

void r7u_std_00389a64(u32 value, R7uObj_00389a64_object2 *object2, u32 value3, float fvalue4)
{
  R7uObj_00389a64_ptr *ptr;
  (void) value;
  if (object2 == 0)
  {
    return;
  }
  ptr = (R7uObj_00389a64_ptr *) GT_LOAD_P(void, object2->f_4);
  if (ptr != 0)
  {
    ((R7uFn_void_vp_vp) (GT_LOAD_FN(R7uCode, *((GT_FNPTR32(R7uCode) *) GT_LOAD_P(void, ptr->f_0)))))(ptr, GT_LOAD_P(void, object2->f_0), gt_ptr_from_u32(value3), fvalue4);
    GT_STORE_P(object2->f_4 , 0);
    GT_STORE_P(object2->f_0 , 0);
  }
  r7u_callee2_00360654(object2);
  return;
}
