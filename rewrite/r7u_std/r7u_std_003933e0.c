/* GT PSP EBOOT 0x003933e0 - leaf helper */
#include "r7u_std.h"

void r7u_std_003933e0(R7uObj_003933e0_object *object, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8, float fvalue9, float fvalue10)
{
  (void) value2;
  (void) value3;
  (void) value4;
  (void) value5;
  (void) fvalue7;
  (void) fvalue8;
  if (object->f_48 == 0)
  {
    ((R7uFn_void_void) (GT_LOAD_FN(R7uCode, *((GT_FNPTR32(R7uCode) *) (GT_LOAD_P(void, object->f_0) + 0x20)))))(object, 0, 0, 0, 0, 0.0f, 0.0f, gt_ptr_from_u32(value6), fvalue9, fvalue10);
    return;
  }
  return;
}
