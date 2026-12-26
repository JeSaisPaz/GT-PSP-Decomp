/* GT PSP EBOOT 0x0041aeec - leaf helper */
#include "p2_b16_00.h"
LocalView_p2_b16_00_0041aeec_tmp *gen_p2_b16_00_0041aeec(Arg0Object_db6c66 *value, Arg1Object_730ce9 *value2, s32 *object3)
{
  LocalView_p2_b16_00_0041aeec_tmp *object_ptr;
  Arg1Object_730ce9 *item_ptr;
  s32 state;
  if ((((void *) value) + 4) == value2)
  {
    if ((value->s32_14 == 0) || ((value2 = GT_LOAD_P(Arg1Object_730ce9, value->ptr_10), (*object3) <= value2->s32_10)))
    {
      object_ptr = gt_ptr_from_u32((u32) FUN_0041ae14(value, object3));
      return object_ptr;
    }
  }
  else
  {
    if ((*object3) < value2->s32_10)
    {
      if (value2 == GT_LOAD_P(void, value->voidptr_c))
      {
        object_ptr = FUN_0041ad4c((Arg0Object_5c4f79 *) value, (s32) ((__INTPTR_TYPE__) value2), (Arg2Object_339e38 *) value2, (Arg3Object_31e67e *) object3);
        return object_ptr;
      }
      item_ptr = FUN_6b0e_0035b174(value2, value2, value2);
      if ((*object3) <= item_ptr->s32_10)
      {
        object_ptr = gt_ptr_from_u32((u32) FUN_0041ae14(value, object3));
        return object_ptr;
      }
      state = item_ptr->s32_c;
      object_ptr = (void *) value2;
      value2 = item_ptr;
    }
    else
    {
      if ((*object3) <= value2->s32_10)
      {
        return (void *) value2;
      }
      if (GT_LOAD_P(Arg1Object_730ce9, value->ptr_10) == value2)
        goto label_1;
      object_ptr = FUN_6b0e_0035b100(value2, value2, value2);
      if (object_ptr->s32_10 <= (*object3))
      {
        object_ptr = gt_ptr_from_u32((u32) FUN_0041ae14(value, object3));
        return object_ptr;
      }
      state = value2->s32_c;
    }
    if (state != 0)
    {
      object_ptr = FUN_7d90_0041ad4c(value, object_ptr, object_ptr, object3);
      return object_ptr;
    }
  }
  label_1:
  object_ptr = FUN_4fa3_0041ad4c(value, 0, value2, object3);

  return object_ptr;
}
