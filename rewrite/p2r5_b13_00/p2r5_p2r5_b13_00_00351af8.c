/* GT PSP EBOOT 0x00351af8 - leaf helper */
#include "p2r5_b13_00.h"
void p2r5_p2r5_b13_00_00351af8(s32 value, u32 value2, u32 value3, u32 value4)
{
  if (((gen_data_00569078 & 8) == 0) || (value3 != gen_u8_00569054))
  {
    gen_data_0056907c = gen_data_0056907c | 8;
    gen_u8_00569054 = (u8) value3;
    gen_data_00569078 = gen_data_00569078 | 8;
  }
  else
  {
  }
  *((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c)) = ((value + 0xa0) * 0x1000000) | (value2 & 0xffffff);
  ((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c))[1] = (((value + 0xa8) * 0x1000000) | ((value2 >> 0x18) << 0x10)) | (value4 & 0x7ff);
  gen_data_00568e6c = gen_data_00568e6c | 0x80;
  GT_STORE_P(gen_ptr_00568e5c , ((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c)) + 2);
  gen_data_0056907c = gen_data_0056907c | 0x800;
  gen_data_00569078 = gen_data_00569078 | 0x800;
  return;
}
