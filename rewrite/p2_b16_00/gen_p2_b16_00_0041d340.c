/* GT PSP EBOOT 0x0041d340 - leaf helper */
#include "p2_b16_00.h"
void gen_p2_b16_00_0041d340(Arg0Object_477b3c *value, Arg1Object_036408 *value2)
{
  u32 word;
  LocalView_p2_b16_00_0041d340_tmp2 *object_ptr;
  value2->u32_48 = value->u32_14;
  FUN_0026eb94(value2->u32_3c);
  value2->s32_40 = value2->s32_40 + (-1);
  value2->u32_3c = value->u32_10;
  value2->u32_38 = value->u32_c;
  FUN_00257970(GT_LOAD_P(LocalView_p2_b16_00_0041d340_tmp2, value2->ptr_34));
  GT_STORE_P(value2->ptr_34 , GT_LOAD_P(LocalView_p2_b16_00_0041d340_tmp2, value->ptr_8));
  value2->u32_30 = value->u32_4;
  word = 0;
  if (GT_LOAD_P(LocalView_p2_b16_00_0041d340_tmp2, value->ptr_8) != 0)
  {
    object_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_p2_b16_00_0041d340_tmp2, value->ptr_8)->voidptr_30);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004ac2a4);
    }
    word = object_ptr->u32_28;
  }
  value2->u32_14 = word;
  if (value->s32_20 != 0)
  {
    value2->s32_18 = value->s32_20;
  }
  return;
}
