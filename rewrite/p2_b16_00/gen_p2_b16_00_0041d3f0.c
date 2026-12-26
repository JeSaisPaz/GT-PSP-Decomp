/* GT PSP EBOOT 0x0041d3f0 - leaf helper */
#include "p2_b16_00.h"
u32 gen_p2_b16_00_0041d3f0(Arg0Object_e385bf *value, Arg1Object_5f8e73 *object2)
{
  LocalView_p2_b16_00_0041d3f0_tmp *object_ptr;
  u32 result;
  LocalView_p2_b16_00_0041d3f0_tmp3 *item_ptr;
  s32 offset;
  object_ptr = GT_LOAD_P(void, value->voidptr_8);
  result = 0;
  if (object_ptr != 0)
  {
    item_ptr = GT_LOAD_P(LocalView_p2_b16_00_0041d3f0_tmp3, object_ptr->ptr_30);
    offset = value->s32_c;
    if (item_ptr == 0)
    {
      FUN_00257b7c(gen_str_004ac2a4);
      object_ptr = GT_LOAD_P(void, value->voidptr_8);
    }
    result = FUN_0028c5b4(object_ptr, ((offset - item_ptr->s32_1c) >> 2) + (-1));
    object2->u32_0 = result;
    result = 1;
    object2->u32_4 = value->u32_8;
    object2->u32_8 = value->u32_10;
  }
  return result;
}
