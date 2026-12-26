/* GT PSP EBOOT 0x003547a8 - leaf helper */
#include "p2r5_b13_00.h"
void p2r5_p2r5_b13_00_003547a8(u32 value)
{
  gen_data_00568ec0 = value;
  *((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c)) = (value & 7) | 0xde000000;
  GT_STORE_P(gen_ptr_00568e5c , ((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c)) + 1);
  return;
}
