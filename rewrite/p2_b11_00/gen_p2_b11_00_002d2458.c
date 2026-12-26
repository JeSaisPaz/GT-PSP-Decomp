/* GT PSP EBOOT 0x002d2458 - leaf helper */
#include "p2_b11_00.h"
u32 gen_p2_b11_00_002d2458(Arg0Object_1260fb *value, Arg1Object_127b5d *object2)
{
  void *aux_ptr;
  u32 word;
  if (value->s32_24 == 0)
  {
    if (object2->s32_0 == 0)
    {
      word = 0;
    }
    else
      if (((object2->s32_4 ^ 1U) & 1) == 0)
    {
      word = 0;
    }
    else
    {
      aux_ptr = FUN_002b7550(gt_ptr_from_u32(*((u32 *) (((u8 *) object2) + 0x0))));
      if (aux_ptr == 0)
      {
        word = 0;
      }
      else
      {
        FUN_002b761c(aux_ptr, object2->s32_4);
        GT_STORE_P(value->ptr_24 , aux_ptr);
        word = 1;
        value->s32_28 = object2->s32_0;
        aux_ptr = GT_LOAD_P(void, object2->voidptr_4);
        value->u8_22 = 2;
        GT_STORE_P(value->ptr_2c , aux_ptr);
      }
    }
  }
  else
  {
    word = 0;
  }
  return word;
}
