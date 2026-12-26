/* GT PSP EBOOT 0x003440c0 - leaf helper */
#include "p2r4_b13_00.h"
s32 gen_p2r4_b13_00_003440c0(Arg0Object_b06829 *object, s32 value2, s32 value3, s8 value4)
{
  u8 word;
  LocalView_p2r4_b13_00_003440c0_ptr *object_ptr;
  s32 state;
  LocalView_p2r4_b13_00_003440c0_ptr2 *item_ptr;
  GT_LOAD_FN(Vcall_003440c0_1, GT_LOAD_P(Vtable_003440c0_object, object->ptr_0)->ptr_14)(object, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), gt_ptr_from_u32(value4));
  item_ptr = GT_LOAD_P(LocalView_p2r4_b13_00_003440c0_ptr2, object->ptr_30);
  word = value3 != 0;
  if (item_ptr != 0)
  {
    do
    {
      object_ptr = GT_LOAD_P(LocalView_p2r4_b13_00_003440c0_ptr, item_ptr->ptr_0);
      if (((s8) object_ptr->s32_30) == '\0')
      {
        item_ptr = GT_LOAD_P(LocalView_p2r4_b13_00_003440c0_ptr2, item_ptr->ptr_8);
      }
      else
        if (object_ptr->s32_0 < 0)
      {
        item_ptr = GT_LOAD_P(LocalView_p2r4_b13_00_003440c0_ptr2, item_ptr->ptr_8);
      }
      else
        if (value4 == '\0')
      {
        if (value2 == 0)
        {
          if (word)
          {
            label_1:
            state = FUN_35d9_0033b980(value3, ((u8 *) object_ptr) + 0x1a);

            if (state != 0)
            {
              state = object_ptr->s32_0;
              goto label_2;
            }
            item_ptr = GT_LOAD_P(LocalView_p2r4_b13_00_003440c0_ptr2, item_ptr->ptr_8);
          }
          else
          {
            item_ptr = GT_LOAD_P(LocalView_p2r4_b13_00_003440c0_ptr2, item_ptr->ptr_8);
          }
        }
        else
          if (word)
        {
          state = FUN_61ae_0033b980(value2, ((void *) object_ptr) + 4);
          if (state != 0)
            goto label_1;
          item_ptr = GT_LOAD_P(LocalView_p2r4_b13_00_003440c0_ptr2, item_ptr->ptr_8);
        }
        else
        {
          state = FUN_61ae_0033b980(value2, ((void *) object_ptr) + 4);
          if (state != 0)
          {
            state = object_ptr->s32_0;
            goto label_2;
          }
          item_ptr = GT_LOAD_P(LocalView_p2r4_b13_00_003440c0_ptr2, item_ptr->ptr_8);
        }
      }
      else
        if (value2 == 0)
      {
        if (word)
        {
          label_3:
          state = FUN_0033b9e0(value3, ((u8 *) object_ptr) + 0x1a);

          if (state != 0)
          {
            state = object_ptr->s32_0;
            goto label_2;
          }
          item_ptr = GT_LOAD_P(LocalView_p2r4_b13_00_003440c0_ptr2, item_ptr->ptr_8);
        }
        else
        {
          item_ptr = GT_LOAD_P(LocalView_p2r4_b13_00_003440c0_ptr2, item_ptr->ptr_8);
        }
      }
      else
        if (word)
      {
        state = FUN_0ed3_0033b9e0(value2, ((void *) object_ptr) + 4);
        if (state != 0)
          goto label_3;
        item_ptr = GT_LOAD_P(LocalView_p2r4_b13_00_003440c0_ptr2, item_ptr->ptr_8);
      }
      else
      {
        state = FUN_0ed3_0033b9e0(value2, ((void *) object_ptr) + 4);
        if (state != 0)
        {
          state = object_ptr->s32_0;
          goto label_2;
        }
        item_ptr = GT_LOAD_P(LocalView_p2r4_b13_00_003440c0_ptr2, item_ptr->ptr_8);
      }
    }
    while (item_ptr != 0);
  }
  state = -1;
  label_2:
  GT_LOAD_FN(Vcall_003440c0_2, GT_LOAD_P(Vtable_003440c0_object, object->ptr_0)->ptr_18)(object);

  return state;
}
