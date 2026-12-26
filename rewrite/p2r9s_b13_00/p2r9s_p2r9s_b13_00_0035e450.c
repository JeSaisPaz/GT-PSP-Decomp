/* GT PSP EBOOT 0x0035e450 - leaf helper */
#include "p2r9s_b13_00.h"
void p2r9s_p2r9s_b13_00_0035e450(u32 value, u8 *value2)
{
  if (1 < value)
  {
    FUN_00360564(*((u32 *) (value2 + (-0x24))));
  }
  if ((GT_LOAD_FN(GenCode, *((GT_FNPTR32(GenCode) *) (value2 + (-0x2c))))) != 0)
  {
    ((u32 (*)(void *, u32)) ((__INTPTR_TYPE__) (*(GT_LOAD_FN(GenCode, *((GT_FNPTR32(GenCode) *) (value2 + (-0x2c))))))))(value2 + 0x20, gt_u32_from_ptr(value2));
  }
  FUN_0035ddf4(value2 + 0x20);
  return;
}
