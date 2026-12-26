/* GT PSP EBOOT 0x00353750 - leaf helper */
#include "p2r5_b13_00.h"
void p2r5_p2r5_b13_00_00353750(s32 value, u32 value2)
{
  if (value == 3)
  {
    *((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c)) = (value2 & 1) | 0x5e000000;
    GT_STORE_P(gen_ptr_00568e5c , ((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c)) + 1);
  }
  return;
}
