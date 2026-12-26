/* GT PSP EBOOT 0x003518f8 - leaf helper */
#include "p2r5_b13_00.h"
void p2r5_p2r5_b13_00_003518f8(s32 value, u32 value2, u32 value3)
{
  *((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c)) = (((value + 0xb8) * 0x1000000) | ((value3 & 0xff) << 8)) | (value2 & 0xff);
  GT_STORE_P(gen_ptr_00568e5c , ((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c)) + 1);
  return;
}
