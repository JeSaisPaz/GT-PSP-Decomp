/* GT PSP EBOOT 0x00351820 - leaf helper */
#include "p2r9g_b13_00.h"
void p2r9g_p2r9g_b13_00_00351820(float value, float value2)
{
  *((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c)) = (gt_fpu_bits(value) >> 8) | 0x48000000;
  ((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c))[1] = (gt_fpu_bits(value2) >> 8) | 0x49000000;
  GT_STORE_P(gen_ptr_00568e5c , ((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c)) + 2);
  return;
}
