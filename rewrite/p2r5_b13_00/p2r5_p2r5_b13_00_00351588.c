/* GT PSP EBOOT 0x00351588 - leaf helper */
#include "p2r5_b13_00.h"
void p2r5_p2r5_b13_00_00351588(u32 value, u32 value2)
{
  if (gen_data_00568e6c != 0)
  {
    FUN_00355118(gen_arru8_00568e00, gen_data_00568e6c);
  }
  *((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c)) = (((value & 7) << 0x10) | 0x4000000) | (value2 & 0xffff);
  GT_STORE_P(gen_ptr_00568e5c , ((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c)) + 1);
  return;
}
