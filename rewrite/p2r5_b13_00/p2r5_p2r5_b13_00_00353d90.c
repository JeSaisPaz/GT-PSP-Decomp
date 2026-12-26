/* GT PSP EBOOT 0x00353d90 - leaf helper */
#include "p2r5_b13_00.h"
void p2r5_p2r5_b13_00_00353d90(float fvalue, float fvalue2)
{
  float value_f;
  value_f = GenDivF(gen_fdata_004b21cc, GenSubF(fvalue2, fvalue));
  *((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c)) = (gt_fpu_bits(fvalue2) >> 8) | 0xcd000000;
  ((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c))[1] = (gt_fpu_bits(value_f) >> 8) | 0xce000000;
  gen_fdata_00568f98 = fvalue2;
  GT_STORE_P(gen_ptr_00568e5c , ((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c)) + 2);
  gen_fdata_00568f94 = fvalue;
  return;
}
