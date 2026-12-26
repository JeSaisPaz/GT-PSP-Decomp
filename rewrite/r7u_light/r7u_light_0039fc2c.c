/* GT PSP EBOOT 0x0039fc2c - leaf helper */
#include "r7u_light.h"

void r7u_light_0039fc2c(R7uObj_0039fc2c_value *value, u32 value2, u32 value3, u32 value4, u32 value5, float fvalue6, float fvalue7, u32 value8, float fvalue9, float fvalue10)
{
  R7uObj_0039fc2c_ptr *ptr;
  ptr = GT_LOAD_P(void, value->f_c);
  if (ptr == 0)
  {
    return;
  }
  ((R7uFn_void_vp) (GT_LOAD_FN(R7uCode, *((GT_FNPTR32(R7uCode) *) (GT_LOAD_P(void, ptr->f_0) + 4)))))(ptr, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), value5, fvalue6, fvalue7, value8, fvalue9, fvalue10);
  return;
}
