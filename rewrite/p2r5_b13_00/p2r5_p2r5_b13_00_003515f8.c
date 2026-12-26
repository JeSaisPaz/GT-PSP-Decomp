/* GT PSP EBOOT 0x003515f8 - leaf helper */
#include "p2r5_b13_00.h"
void p2r5_p2r5_b13_00_003515f8(u32 value)
{
  gen_data_005690d8 = value;
  *((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c)) = ((value >> 0x18) << 0x10) | 0x10000000;
  ((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c))[1] = (value & 0xffffff) | 0x1000000;
  GT_STORE_P(gen_ptr_00568e5c , ((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c)) + 2);
  return;
}
