/* GT PSP EBOOT 0x00351860 - leaf helper */
#include "p2r5_b13_00.h"
void p2r5_p2r5_b13_00_00351860(u32 value, u32 value2, s32 value3)
{
  s32 offset;
  s32 word;
  word = 3;
  offset = 8;
  if (value2 != 3)
  {
    word = 4;
    offset = 0x10;
  }
  gen_data_0056905c = (gen_data_0056905c & 0xfffffffc) | (value2 & 3);
  gen_u8_00569058 = ((u8) (((value3 + offset) + (-1)) >> word)) & 0x3f;
  gen_data_0056907c = gen_data_0056907c | 0x30;
  gen_data_00569078 = gen_data_00569078 | 0x30;
  gen_data_00568e6c = gen_data_00568e6c | 0x80;
  *((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c)) = (value & 0xffffff) | 0xb0000000;
  ((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c))[1] = ((value >> 0x18) << 0x10) | 0xb1000000;
  GT_STORE_P(gen_ptr_00568e5c , ((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c)) + 2);
  return;
}
