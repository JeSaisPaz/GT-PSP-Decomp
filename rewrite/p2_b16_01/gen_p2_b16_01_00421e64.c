/* GT PSP EBOOT 0x00421e64 - leaf helper */
#include "p2_b16_01.h"
LocalView_p2_b16_01_00421e64_tmp *gen_p2_b16_01_00421e64(Arg0Object_e1f242 *value, Arg1Object_56bef8 *value2, u32 *object3)
{
  LocalView_p2_b16_01_00421e64_tmp *object_ptr;
  Arg1Object_56bef8 *item_ptr;
  s32 state;
  if ((((void *) value) + 4) == value2)
  {
    if ((value->s32_14 == 0) || ((value2 = GT_LOAD_P(Arg1Object_56bef8, value->ptr_10), (*object3) <= value2->u32_10)))
    {
      object_ptr = gt_ptr_from_u32((u32) FUN_00421d8c(value, object3));
      return object_ptr;
    }
  }
  else
  {
    if ((*object3) < value2->u32_10)
    {
      if (value2 == GT_LOAD_P(void, value->voidptr_c))
      {
        object_ptr = FUN_00421b2c((Arg0Object_5c4f79 *) value, (s32) ((__INTPTR_TYPE__) value2), (Arg2Object_9d3597 *) value2, object3);
        return object_ptr;
      }
      item_ptr = FUN_6b0e_0035b174(value2, value2, value2);
      if ((*object3) <= item_ptr->u32_10)
      {
        object_ptr = gt_ptr_from_u32((u32) FUN_00421d8c(value, object3));
        return object_ptr;
      }
      state = item_ptr->s32_c;
      object_ptr = (void *) value2;
      value2 = item_ptr;
    }
    else
    {
      if ((*object3) <= value2->u32_10)
      {
        return (void *) value2;
      }
      if (GT_LOAD_P(Arg1Object_56bef8, value->ptr_10) == value2)
        goto label_1;
      object_ptr = FUN_6b0e_0035b100(value2, value2, value2);
      if (object_ptr->u32_10 <= (*object3))
      {
        object_ptr = gt_ptr_from_u32((u32) FUN_00421d8c(value, object3));
        return object_ptr;
      }
      state = value2->s32_c;
    }
    if (state != 0)
    {
      object_ptr = FUN_4009_00421b2c(value, object_ptr, object_ptr, object3);
      return object_ptr;
    }
  }
  label_1:
  object_ptr = FUN_c707_00421b2c(value, 0, value2, object3);

  return object_ptr;
}
