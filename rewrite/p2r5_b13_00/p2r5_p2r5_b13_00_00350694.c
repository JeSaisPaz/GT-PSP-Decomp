/* GT PSP EBOOT 0x00350694 - leaf helper */
#include "p2r5_b13_00.h"
void p2r5_p2r5_b13_00_00350694(u32 value, u32 value2)
{
  u32 word;
  u32 data_word;
  data_word = gen_data_00568de4 >> 0x18;
  word = gen_data_00568de4 & 0xffffff;
  *((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c)) = (value & 0xffffff) | 0xb2000000;
  ((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c))[1] = ((value >> 0x18) << 0x10) | 0xb3000100;
  ((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c))[2] = (value2 & 0xffffff) | 0xb4000000;
  ((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c))[3] = ((value2 >> 0x18) << 0x10) | 0xb5000010;
  ((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c))[4] = (data_word << 0x10) | 0x10000000;
  ((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c))[5] = word | 0xa000000;
  ((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c))[6] = 0xcc000000;
  GT_STORE_P(gen_ptr_00568e5c , ((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c)) + 7);
  return;
}
