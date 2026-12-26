/* GT PSP EBOOT 0x00333c24 - leaf helper */
#include "p2r9s_b12_00.h"
void p2r9s_p2r9s_b12_00_00333c24(Arg0Object_b6fd3c *value, Arg1Object_9eba0d *object2, void *value3)
{
  s32 state;
  LocalView_p2r9s_b12_00_00333c24_ptr *object_ptr;
  s32 offset;
  u8 *aux_ptr;
  LocalView_p2r9s_b12_00_00333c24_tmp3 *item_ptr;
  item_ptr = (LocalView_p2r9s_b12_00_00333c24_tmp3 *) (((u8 *) value3) + 7);
  if ((-1) < ((s32) ((__UINTPTR_TYPE__) value3)))
  {
    item_ptr = value3;
  }
  aux_ptr = ((u8 *) GT_LOAD_P(void, object2->voidptr_0)) + (((u32) ((__UINTPTR_TYPE__) item_ptr)) >> 3);
  *aux_ptr = ((u8) (1 << (GenSrem((s32) ((__INTPTR_TYPE__) value3), 8) & 0x1fU))) | (*aux_ptr);
  item_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) gt_ptr_from_u32(gt_u32_from_ptr(GT_LOAD_P(LocalView_p2r9s_b12_00_00333c24_tmp3, value->ptr_4)) + (u32) (((s32) ((__INTPTR_TYPE__) value3)) * 4))));
  if (item_ptr == 0)
  {
    return;
  }
  object_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b12_00_00333c24_ptr, item_ptr->ptr_4);
  do
  {
    if (((void *) object_ptr) == GT_LOAD_P(void, gen_ptr_005654d8))
    {
      offset = item_ptr->s32_8;
      label_1:
      state = offset + 7;

      if ((-1) < offset)
      {
        state = offset;
      }
      if (((((s32) ((u32) (*(((u8 *) GT_LOAD_P(void, object2->voidptr_0)) + (state >> 3))))) >> (GenSrem(offset, 8) & 0x1fU)) & 1U) == 0)
      {
        p2r9s_p2r9s_b12_00_00333c24(value, object2, value3);
      }
      label_2:
      item_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b12_00_00333c24_tmp3, item_ptr->ptr_c);

    }
    else
      if (object_ptr == 0)
    {
      item_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b12_00_00333c24_tmp3, item_ptr->ptr_c);
    }
    else
    {
      if (GT_LOAD_P(void, gen_ptr_005654d8) == 0)
        goto label_2;
      offset = GT_LOAD_FN(Vcall_00333c24_2, GT_LOAD_P(Vtable_00333c24_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr);
      state = GT_LOAD_FN(Vcall_00333c24_3, GT_LOAD_P(Vtable_00333c24_gen_ptr_005654d8, ((LocalView_p2r9s_b12_00_00333c24_gen_ptr_005654d8 *) GT_LOAD_P(void, gen_ptr_005654d8))->ptr_0)->ptr_8)(((LocalView_p2r9s_b12_00_00333c24_gen_ptr_005654d8 *) GT_LOAD_P(void, gen_ptr_005654d8)));
      if (offset == state)
      {
        offset = GT_LOAD_FN(Vcall_00333c24_1, GT_LOAD_P(Vtable_00333c24_obj1, ((LocalView_p2r9s_b12_00_00333c24_obj1 *) GT_LOAD_P(LocalView_p2r9s_b12_00_00333c24_ptr, item_ptr->ptr_4))->ptr_0)->ptr_c)(GT_LOAD_P(LocalView_p2r9s_b12_00_00333c24_ptr, item_ptr->ptr_4), GT_LOAD_P(void, gen_ptr_005654d8));
        if (offset != 0)
        {
          offset = item_ptr->s32_8;
          goto label_1;
        }
        item_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b12_00_00333c24_tmp3, item_ptr->ptr_c);
      }
      else
      {
        item_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b12_00_00333c24_tmp3, item_ptr->ptr_c);
      }
    }
    if (item_ptr == 0)
    {
      return;
    }
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b12_00_00333c24_ptr, item_ptr->ptr_4);
  }
  while (1);
}
