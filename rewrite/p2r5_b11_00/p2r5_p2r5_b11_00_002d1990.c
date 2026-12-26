/* GT PSP EBOOT 0x002d1990 - leaf helper */
#include "p2r5_b11_00.h"
#include "../include/gt_fpu.h"
void p2r5_p2r5_b11_00_002d1990(float value_f, void *value2, s32 value3)
{
  u32 value = gt_fpu_bits(value_f);
  if (value3 < 2)
  {
    *((u32 *) (((value3 * 4) + value2) + 0x104)) = value;
  }
  return;
}
