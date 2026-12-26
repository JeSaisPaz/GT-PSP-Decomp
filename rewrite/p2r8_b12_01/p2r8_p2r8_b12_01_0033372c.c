/* GT PSP EBOOT 0x0033372c - leaf helper */
#include "p2r8_b12_01.h"
u32 p2r8_p2r8_b12_01_0033372c(Arg0Object_2111a3 *value, Arg1Object_29b6d6 *object2, Arg2Object_c4e59d *object3)
{
  u32 word;
  s32 offset;
  u32 state;
  s32 result;
  u32 status;
  LocalView_p2r8_b12_01_0033372c_ptr *object_ptr;
  s32 delta;
  LocalView_p2r8_b12_01_0033372c_tmp7 *item_ptr;
  u32 mode;
  if (((s8) object2->u8_4) == '\0')
  {
    word = object3->s32_14;
    mode = 0;
  }
  else
  {
    word = object3->s32_14;
    mode = word;
  }
  item_ptr = GT_LOAD_P(LocalView_p2r8_b12_01_0033372c_tmp7, object2->ptr_0);
  if (item_ptr == 0)
  {
    return mode;
  }
  object_ptr = GT_LOAD_P(LocalView_p2r8_b12_01_0033372c_ptr, item_ptr->ptr_4);
  do
  {
    offset = GT_LOAD_FN(Vcall_0033372c_1, GT_LOAD_P(Vtable_0033372c_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr, 0);
    state = mode;
    if (offset == 2)
    {
      state = p2r8_p2r8_b12_01_0033372c(value, (void *) (((u8 *) GT_LOAD_P(void, value->voidptr_4)) + (item_ptr->s32_8 * 8)), object3);
      if (mode < state)
      {
        offset = object3->s32_0;
        delta = object3->s32_14;
        result = GT_LOAD_FN(Vcall_0033372c_1, GT_LOAD_P(Vtable_0033372c_obj1, ((LocalView_p2r8_b12_01_0033372c_obj1 *) GT_LOAD_P(LocalView_p2r8_b12_01_0033372c_ptr, item_ptr->ptr_4))->ptr_0)->ptr_1c)(((LocalView_p2r8_b12_01_0033372c_obj1 *) GT_LOAD_P(LocalView_p2r8_b12_01_0033372c_ptr, item_ptr->ptr_4)), gt_ptr_from_u32(*((u32 *) (((void *) object3) + 0x14))));
        if ((*((s32 *) (((u8 *) GT_LOAD_P(void, object3->voidptr_c)) + (result * 8)))) < (delta - offset))
        {
          result = GT_LOAD_FN(Vcall_0033372c_1, GT_LOAD_P(Vtable_0033372c_obj1, ((LocalView_p2r8_b12_01_0033372c_obj1 *) GT_LOAD_P(LocalView_p2r8_b12_01_0033372c_ptr, item_ptr->ptr_4))->ptr_0)->ptr_1c)(((LocalView_p2r8_b12_01_0033372c_obj1 *) GT_LOAD_P(LocalView_p2r8_b12_01_0033372c_ptr, item_ptr->ptr_4)), 0);
          *((s32 *) (((u8 *) GT_LOAD_P(void, object3->voidptr_c)) + (result * 8))) = delta - offset;
          goto label_1;
        }
        object3->s32_14 = word;
      }
      else
      {
        object3->s32_14 = word;
        state = mode;
      }
    }
    else
    {
      offset = GT_LOAD_FN(Vcall_0033372c_1, GT_LOAD_P(Vtable_0033372c_obj1, ((LocalView_p2r8_b12_01_0033372c_obj1 *) GT_LOAD_P(LocalView_p2r8_b12_01_0033372c_ptr, item_ptr->ptr_4))->ptr_0)->ptr_8)(((LocalView_p2r8_b12_01_0033372c_obj1 *) GT_LOAD_P(LocalView_p2r8_b12_01_0033372c_ptr, item_ptr->ptr_4)), 0);
      if (offset == 3)
      {
        state = p2r8_p2r8_b12_01_0033372c(value, (void *) (((u8 *) GT_LOAD_P(void, value->voidptr_4)) + (item_ptr->s32_8 * 8)), object3);
        if (mode < state)
        {
          offset = object3->s32_0;
          delta = object3->s32_14;
          result = GT_LOAD_FN(Vcall_0033372c_1, GT_LOAD_P(Vtable_0033372c_obj1, ((LocalView_p2r8_b12_01_0033372c_obj1 *) GT_LOAD_P(LocalView_p2r8_b12_01_0033372c_ptr, item_ptr->ptr_4))->ptr_0)->ptr_1c)(((LocalView_p2r8_b12_01_0033372c_obj1 *) GT_LOAD_P(LocalView_p2r8_b12_01_0033372c_ptr, item_ptr->ptr_4)), gt_ptr_from_u32(*((u32 *) (((void *) object3) + 0x14))));
          if ((*((s32 *) ((((u8 *) GT_LOAD_P(void, object3->voidptr_c)) + (result * 8)) + 4))) < (delta - offset))
          {
            result = GT_LOAD_FN(Vcall_0033372c_1, GT_LOAD_P(Vtable_0033372c_obj1, ((LocalView_p2r8_b12_01_0033372c_obj1 *) GT_LOAD_P(LocalView_p2r8_b12_01_0033372c_ptr, item_ptr->ptr_4))->ptr_0)->ptr_1c)(((LocalView_p2r8_b12_01_0033372c_obj1 *) GT_LOAD_P(LocalView_p2r8_b12_01_0033372c_ptr, item_ptr->ptr_4)), 0);
            *((s32 *) ((((u8 *) GT_LOAD_P(void, object3->voidptr_c)) + (result * 8)) + 4)) = delta - offset;
            goto label_1;
          }
          object3->s32_14 = word;
        }
        else
        {
          object3->s32_14 = word;
          state = mode;
        }
      }
      else
      {
        offset = GT_LOAD_FN(Vcall_0033372c_2, GT_LOAD_P(Vtable_0033372c_obj1, ((LocalView_p2r8_b12_01_0033372c_obj1 *) GT_LOAD_P(LocalView_p2r8_b12_01_0033372c_ptr, item_ptr->ptr_4))->ptr_0)->ptr_10)(GT_LOAD_P(LocalView_p2r8_b12_01_0033372c_ptr, item_ptr->ptr_4), object3);
        if (offset == 0)
        {
          object3->s32_14 = word;
        }
        else
        {
          status = p2r8_p2r8_b12_01_0033372c(value, (void *) (((u8 *) GT_LOAD_P(void, value->voidptr_4)) + (item_ptr->s32_8 * 8)), object3);
          if (mode < status)
          {
            state = status;
          }
          label_1:
          object3->s32_14 = word;

        }
      }
    }
    item_ptr = GT_LOAD_P(LocalView_p2r8_b12_01_0033372c_tmp7, item_ptr->ptr_c);
    if (item_ptr == 0)
    {
      return state;
    }
    object_ptr = GT_LOAD_P(LocalView_p2r8_b12_01_0033372c_ptr, item_ptr->ptr_4);
    mode = state;
  }
  while (1);
}
