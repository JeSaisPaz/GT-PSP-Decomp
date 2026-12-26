/* GT PSP EBOOT 0x00393408 - leaf helper */
#include "r7u_std.h"

u8 *r7u_std_00393408(R7uObj_00393408_object *object, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8)
{
  u8 *tmp;
  tmp = 0;
  if (object->f_48 != 0)
  {
    tmp = ((R7uFn_vp_void) (GT_LOAD_FN(R7uCode, *((GT_FNPTR32(R7uCode) *) (GT_LOAD_P(void, object->f_0) + 0x20)))))(object, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), gt_ptr_from_u32(value6), fvalue7, fvalue8);
    tmp = tmp - object->f_48;
  }
  return tmp;
}
