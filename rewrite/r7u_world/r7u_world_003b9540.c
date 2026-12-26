/* GT PSP EBOOT 0x003b9540 - leaf helper */
#include "r7u_world.h"

void r7u_world_003b9540(R7uObj_003b9540_value *value, u32 value2, u32 value3, u32 value4, u32 value5, float fvalue6, float fvalue7, u32 value8, float fvalue9, float fvalue10)
{
  (void) value8;
  (void) fvalue9;
  R7uObj_003b9540_ptr *ptr;
  ptr = GT_LOAD_P(void, value->f_c);
  if (ptr == 0)
  {
    return;
  }
  ((R7uFn_void_vp) (GT_LOAD_FN(R7uCode, *((GT_FNPTR32(R7uCode) *) (GT_LOAD_P(void, ptr->f_0) + 4)))))(ptr, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), 0, fvalue6, fvalue7, 0.0f, fvalue10);
  return;
}
