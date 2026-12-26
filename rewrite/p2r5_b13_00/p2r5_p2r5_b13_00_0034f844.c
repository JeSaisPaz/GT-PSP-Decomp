/* GT PSP EBOOT 0x0034f844 - leaf helper */
#include "p2r5_b13_00.h"
void p2r5_p2r5_b13_00_0034f844(float fvalue)
{
  gen_fdata_005655c4 = fvalue;
  *((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c)) = (gt_fpu_bits(GenSubF(gen_fdata_004b218c, fvalue)) >> 8) | 0x2c000000;
  ((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c))[1] = (gt_fpu_bits(fvalue) >> 8) | 0x2d000000;
  GT_STORE_P(gen_ptr_00568e5c , ((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c)) + 2);
  return;
}
