/* GT PSP EBOOT 0x003532c8 - leaf helper */
#include "p2r5_b13_00.h"
#include "../include/gt_fpu.h"
void p2r5_p2r5_b13_00_003532c8(float value_f, s32 value2)
{
  u32 value = gt_fpu_bits(value_f);
  if (value2 != 2)
  {
    *((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c)) = (value >> 8) | 0x5b000000;
    GT_STORE_P(gen_ptr_00568e5c , ((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c)) + 1);
  }
  return;
}
