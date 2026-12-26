/* GT PSP EBOOT 0x003b76c8 - leaf helper */
#include "r7u_world.h"

void r7u_world_003b76c8(u32 value, R7uObj_003b76c8_object2 *object2, u32 value3, u32 value4, u32 value5, float fvalue6, float fvalue7, u32 value8, float fvalue9, float fvalue10)
{
  (void) value8;
  (void) fvalue9;
  (void) value;
  if (object2 == 0)
  {
    return;
  }
  ((R7uFn_void_vp) (GT_LOAD_FN(R7uCode, *((GT_FNPTR32(R7uCode) *) (GT_LOAD_P(void, object2->f_0) + 4)))))(object2, object2, gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), 0, fvalue6, fvalue7, 0.0f, fvalue10);
  return;
}
