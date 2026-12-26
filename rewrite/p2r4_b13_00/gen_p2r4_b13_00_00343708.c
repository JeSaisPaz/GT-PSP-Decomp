/* GT PSP EBOOT 0x00343708 - leaf helper */
#include "p2r4_b13_00.h"
u32 gen_p2r4_b13_00_00343708(Arg0Object_b73f82 *object, s32 value2, void *value3, void *value4)
{
  u32 word;
  LocalView_p2r4_b13_00_00343708_ptr *object_ptr;
  s32 value;
  s32 *aux_ptr;
  GT_LOAD_FN(Vcall_00343708_1, GT_LOAD_P(Vtable_00343708_object, object->ptr_0)->ptr_14)(object, gt_ptr_from_u32(value2), value3, value4);
  object_ptr = GT_LOAD_P(LocalView_p2r4_b13_00_00343708_ptr, object->ptr_30);
  if (object_ptr == 0)
  {
    (void) value;
    label_1:
    GT_LOAD_FN(Vcall_00343708_2, GT_LOAD_P(Vtable_00343708_object, object->ptr_0)->ptr_18)(object);

    word = 0;
  }
  else
  {
    aux_ptr = GT_LOAD_P(void, object_ptr->voidptr_0);
    while (value2 != (*aux_ptr))
    {
      object_ptr = GT_LOAD_P(LocalView_p2r4_b13_00_00343708_ptr, object_ptr->ptr_8);
      if (object_ptr == 0)
      {
        (void) value;
        goto label_1;
      }
      aux_ptr = GT_LOAD_P(void, object_ptr->voidptr_0);
    }

    if (value3 != 0)
    {
      FUN_0033b7cc(value3, (s32 *) (((u8 *) aux_ptr) + 4));
    }
    if (value4 == 0)
    {
      (void) value;
    }
    else
    {
      FUN_5271_0033b7cc(value4, ((u8 *) aux_ptr) + 0x1a);
      (void) value;
    }
    GT_LOAD_FN(Vcall_00343708_2, GT_LOAD_P(Vtable_00343708_object, object->ptr_0)->ptr_18)(object);
    word = 1;
  }
  return word;
}
