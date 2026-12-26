/* GT PSP EBOOT 0x00354388 - leaf helper */
#include "p2r5_b13_00.h"
void p2r5_p2r5_b13_00_00354388(u32 value, u32 value2, u32 value3)
{
  u32 word;
  u32 data_word;
  u32 field_value;
  field_value = (value & 0x7f) >> 4;
  if (value == 0)
  {
    field_value = 1;
  }
  data_word = (value2 & 0x7f) >> 4;
  if (value2 == 0)
  {
    data_word = 1;
  }
  word = 1;
  if (value3 != 0)
  {
    word = (value3 & 0x7f) >> 4;
  }
  *((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c)) = (((word << 0x10) | 0xdd000000) | (data_word << 8)) | field_value;
  GT_STORE_P(gen_ptr_00568e5c , ((u32 *) GT_LOAD_P(void, gen_ptr_00568e5c)) + 1);
  return;
}
