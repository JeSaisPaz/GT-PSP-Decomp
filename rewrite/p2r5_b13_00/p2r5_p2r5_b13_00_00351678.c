/* GT PSP EBOOT 0x00351678 - leaf helper */
#include "p2r5_b13_00.h"
void p2r5_p2r5_b13_00_00351678(u32 value)
{
  gen_data_005690dc = value;
  *((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c)) = (value & 0xffffff) | 0x12000000;
  GT_STORE_P(gen_ptr_00568e5c , ((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c)) + 1);
  return;
}
