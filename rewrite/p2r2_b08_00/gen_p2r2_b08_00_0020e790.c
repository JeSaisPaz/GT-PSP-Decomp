/* GT PSP EBOOT 0x0020e790 - leaf helper */
#include "p2r2_b08_00.h"
u32 gen_p2r2_b08_00_0020e790(Arg0Object_25a395 *value, Arg1Object_217c65 *value2, u32 value3, u32 value4_word)
{
  u8 value4 = (u8) value4_word;
  u16 word;
  s32 state;
  u32 data_word;
  (void) value3;
  if ((value2 == 0) || ((state = FUN_002f2ce8(value2), state == 0)))
  {
    data_word = 0;
  }
  else
  {
    FUN_8cdc_002f371c(value2, 0);
    FUN_002f3b0c(value2, 0xffffffff);
    value->u16_12 = GT_LOAD_P(LocalView_p2r2_b08_00_NestedView_0020e790_1, value2->ptr_1c)->u16_c;
    word = GT_LOAD_P(LocalView_p2r2_b08_00_NestedView_0020e790_1, value2->ptr_1c)->u16_e;
    value->f32_1c = GenBitsF32((u32) 0x3f800000);
    value->u16_14 = word;
    value->u8_24 = value4;
    value->f32_18 = GenBitsF32((u32) 0x3f800000);
    GT_STORE_P(value->ptr_20 , value2);
    data_word = 1;
  }
  return data_word;
}
