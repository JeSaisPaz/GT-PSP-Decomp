/* GT PSP EBOOT 0x003543d0 - leaf helper */
#include "p2r5_b13_00.h"
void p2r5_p2r5_b13_00_003543d0(u32 value, u32 value2, u32 value3)
{
  *((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c)) = ((((value3 & 0xff) << 0x10) | 0xdc000000) | ((value2 & 0xff) << 8)) | (value & 7);
  GT_STORE_P(gen_ptr_00568e5c , ((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c)) + 1);
  return;
}
