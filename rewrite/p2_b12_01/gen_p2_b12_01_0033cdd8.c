/* GT PSP EBOOT 0x0033cdd8 - leaf helper */
#include "p2_b12_01.h"
u32 gen_p2_b12_01_0033cdd8(Arg0Object_bc9956 *value)
{
  LocalView_p2_b12_01_0033cdd8_ptr *object_ptr;
  s32 state;
  s32 status;
  LocalView_p2_b12_01_0033cdd8_tmp3 *item_ptr;
  u32 word;
  object_ptr = thunk_FUN_0033b360(((void *) value) + 0x8dc);
  if (object_ptr == 0)
  {
    return 1;
  }
  word = 1;
  item_ptr = GT_LOAD_P(LocalView_p2_b12_01_0033cdd8_tmp3, object_ptr->ptr_0);
  do
  {
    status = item_ptr->s32_28;
    if (item_ptr->s8_4 != '\0')
    {
      word = 0;
    }
    if (status == 2)
    {
      FUN_0033ba3c(((void *) item_ptr) + 0x12, 20000);
      state = GT_LOAD_FN(Vcall_0033cdd8_1, GT_LOAD_P(Vtable_0033cdd8_obj1, ((LocalView_p2_b12_01_0033cdd8_obj1 *) GT_LOAD_P(void, value->voidptr_b0))->ptr_0)->ptr_44)(GT_LOAD_P(void, value->voidptr_b0), ((void *) item_ptr) + 0x12, 1);
      status = 3;
      if ((-1) < state)
      {
        item_ptr->s32_c = state;
        item_ptr->u32_28 = 3;
        goto label_1;
      }
      item_ptr->u32_28 = 6;
      item_ptr->u32_c = 0xffffffff;
      goto label_2;
    }
    label_1:
    if (status == 3)
    {
      if (item_ptr->s32_c < 0)
      {
        object_ptr = GT_LOAD_P(LocalView_p2_b12_01_0033cdd8_ptr, object_ptr->ptr_8);
      }
      else
      {
        status = GT_LOAD_FN(Vcall_0033cdd8_2, GT_LOAD_P(Vtable_0033cdd8_obj1, ((LocalView_p2_b12_01_0033cdd8_obj1 *) GT_LOAD_P(void, value->voidptr_b0))->ptr_0)->ptr_48)(((LocalView_p2_b12_01_0033cdd8_obj1 *) GT_LOAD_P(void, value->voidptr_b0)), item_ptr->s32_c);
        if (status == 1)
        {
          item_ptr->u32_28 = 4;
          item_ptr->u32_8 = item_ptr->u32_c;
          label_2:
          object_ptr = GT_LOAD_P(LocalView_p2_b12_01_0033cdd8_ptr, object_ptr->ptr_8);

        }
        else
          if (status == 0)
        {
          object_ptr = GT_LOAD_P(LocalView_p2_b12_01_0033cdd8_ptr, object_ptr->ptr_8);
        }
        else
        {
          if (status < 0)
          {
            item_ptr->u32_c = 0xffffffff;
            item_ptr->u32_28 = 6;
            goto label_2;
          }
          object_ptr = GT_LOAD_P(LocalView_p2_b12_01_0033cdd8_ptr, object_ptr->ptr_8);
        }
      }
    }
    else
    {
      object_ptr = GT_LOAD_P(LocalView_p2_b12_01_0033cdd8_ptr, object_ptr->ptr_8);
    }

    if (object_ptr == 0)
    {
      return word;
    }
    item_ptr = GT_LOAD_P(LocalView_p2_b12_01_0033cdd8_tmp3, object_ptr->ptr_0);
  }
  while (1);
}
