/* GT PSP EBOOT 0x00353d40 - leaf helper */
#include "p2r5_b13_00.h"
u32 p2r5_p2r5_b13_00_00353d40(u32 value)
{
  u32 word;
  word = gen_data_00568f90;
  *((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c)) = (value & 0xffffff) | 0xcf000000;
  gen_data_00568f90 = value;
  GT_STORE_P(gen_ptr_00568e5c , ((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c)) + 1);
  return word;
}
