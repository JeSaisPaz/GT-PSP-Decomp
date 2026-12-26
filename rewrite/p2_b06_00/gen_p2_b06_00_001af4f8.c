/* GT PSP EBOOT 0x001af4f8 - leaf helper */
#include "p2_b06_00.h"
u32 gen_p2_b06_00_001af4f8(Arg0Object_4fae91 *value)
{
  u32 word;
  u32 data_word;
  LocalView_p2_b06_00_001af4f8_tmp3 *object_ptr;
  if (GT_LOAD_P(LocalView_p2_b06_00_001af4f8_tmp3, value->ptr_f4) == 0)
  {
    data_word = 0;
  }
  else
  {
    word = GT_LOAD_P(LocalView_p2_b06_00_001af4f8_tmp3, value->ptr_f4)->u32_60;
    while (data_word = 1, (word & 0x10) == 0)
    {
      object_ptr = FUN_fix706bc5_00164e68(GT_LOAD_P(LocalView_p2_b06_00_001af4f8_tmp3, value->ptr_f4));
      if (object_ptr == 0)
      {
        return 0;
      }
      word = object_ptr->u32_60;
    }

  }
  return data_word;
}
