/* GT PSP EBOOT 0x003a6544 - leaf helper */
#include "r7u_light.h"

void r7u_light_003a6544(u32 value, R7uObj_003a6544_object2 *object2, u32 value3, u32 value4, u32 value5, float fvalue6, float fvalue7, u32 value8, float fvalue9, float fvalue10)
{
  (void) value;
  if (object2 == 0)
  {
    return;
  }
  ((R7uFn_void_vp) (GT_LOAD_FN(R7uCode, *((GT_FNPTR32(R7uCode) *) (GT_LOAD_P(void, object2->f_0) + 4)))))(object2, object2, gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), value5, fvalue6, fvalue7, value8, fvalue9, fvalue10);
  return;
}
