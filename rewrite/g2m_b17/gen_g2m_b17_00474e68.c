/* GT PSP EBOOT 0x00474e68 - leaf helper */
#include "g2m_b17.h"
void gen_g2m_b17_00474e68(Arg0Object_b65483 *object, Arg1Object_30cdc5 *object2)
{
  Frame_00474e68 frame;
  u8 word;
  u8 state;
  u32 status;
  s32 offset;
  s32 value;
  LocalView_g2m_b17_00474e68_ptr *object_ptr;
  void *aux_ptr;
  LocalView_g2m_b17_00474e68_ptr2 *item_ptr;
  status = FUN_003582b0(gen_arrs32_0056e1c8);
  if ((GT_LOAD_P(LocalView_g2m_b17_00474e68_ptr2, object2->ptr_0)->u32_8 <= status) || ((word = 1, (*((s32 *) ((status * 4) + GT_LOAD_P(void, GT_LOAD_P(LocalView_g2m_b17_00474e68_ptr2, object2->ptr_0)->voidptr_4)))) == 0)))
  {
    word = 0;
  }
  item_ptr = 0;
  if (word)
  {
    status = FUN_003582b0(gen_arrs32_0056e1c8);
    if ((GT_LOAD_P(LocalView_g2m_b17_00474e68_ptr2, object2->ptr_0)->u32_8 <= status) || ((item_ptr = (void *) (GT_LOAD_P(s32, *((GT_PTR32(s32) *) ((status * 4) + GT_LOAD_P(void, GT_LOAD_P(LocalView_g2m_b17_00474e68_ptr2, object2->ptr_0)->voidptr_4))))), item_ptr == 0)))
      goto label_1;
  }
  offset = FUN_0035d534(((void *) object) + 0x24);
  if (offset == 0)
  {
    GT_STORE_P(object->ptr_90 , (void *) ((void *) item_ptr));
    return;
  }
  if (object->u8_81 == '\0')
  {
    state = '\0';
    if (object->u8_82 != '\0')
    {
      object_ptr = (void *) GT_LOAD_P(void, object->voidptr_90);
      goto label_2;
    }
  }
  else
  {
    object_ptr = (void *) GT_LOAD_P(void, object->voidptr_90);
    label_2:
    if (object_ptr == 0)
      goto label_1;

    offset = GT_LOAD_FN(Vcall_00474e68_1, GT_LOAD_P(Vtable_00474e68_ptr, object_ptr->ptr_0)->ptr_14)(object_ptr);
    if (offset == (-1))
    {
      object->s32_90 = 0;
      return;
    }
    state = object->u8_81;
  }
  if (state == '\0')
  {
    if (object->u8_82 == '\0')
    {
      GT_STORE_P(object->ptr_90 , (void *) ((void *) item_ptr));
      return;
    }
    offset = FUN_00472b7c(object);
    if (offset == 0)
    {
      object->s32_90 = 0;
      return;
    }
    offset = object->s32_78;
    object->s32_14 = 0;
    object->s32_c = offset;
    object->s32_4 = offset;
    object->s32_8 = offset;
    object->s32_10 = 0;
    object->s32_18 = 0;
  }
  else
  {
    if (GT_LOAD_P(void, object->voidptr_90) == 0)
    {
      label_1:
      FUN_f5f9_003569fc();

    }
    offset = GT_LOAD_FN(Vcall_00474e68_1, GT_LOAD_P(Vtable_00474e68_obj1, ((LocalView_g2m_b17_00474e68_obj1 *) GT_LOAD_P(void, object->voidptr_90))->ptr_0)->ptr_18)(((LocalView_g2m_b17_00474e68_obj1 *) GT_LOAD_P(void, object->voidptr_90)));
    if (offset == 0)
    {
      aux_ptr = (void *) GT_LOAD_P(u32, object->ptr_94);
      offset = GT_LOAD_FN(Vcall_00474e68_2, GT_LOAD_P(Vtable_00474e68_obj1, ((LocalView_g2m_b17_00474e68_obj1 *) GT_LOAD_P(void, object->voidptr_90))->ptr_0)->ptr_1c)(GT_LOAD_P(void, object->voidptr_90), &object->s32_60, aux_ptr, object->s32_9c, object->s32_8 - object->s32_4);
      aux_ptr = ((u8 *) aux_ptr) + offset;
      GT_STORE_P(object->ptr_9c , (void *) aux_ptr);
      offset = GT_LOAD_P(u8, object->ptr_a0) - ((u8 *) aux_ptr);
      if (offset == 0)
      {
        aux_ptr = (void *) GT_LOAD_P(u32, object->ptr_94);
        offset = 0;
      }
      else
      {
        FUN_32b2_00375bac(GT_LOAD_P(u32, object->ptr_94), aux_ptr, offset);
        aux_ptr = (void *) GT_LOAD_P(u32, object->ptr_94);
      }
      value = object->s32_78;
      GT_STORE_P(object->ptr_a0 , (void *) (((u8 *) aux_ptr) + offset));
      object->s32_c = value;
      object->s32_60 = object->s32_30;
      object->s32_64 = object->s32_34;
      object->s32_68 = object->s32_38;
      object->s32_6c = object->s32_3c;
      object->s32_70 = object->s32_40;
      object->s32_74 = object->s32_44;
      GT_STORE_P(object->ptr_9c , (void *) aux_ptr);
      object->s32_4 = value;
      object->s32_8 = value;
      object->s32_14 = 0;
      object->s32_10 = 0;
      object->s32_18 = 0;
      object->s32_48 = object->s32_30;
      object->s32_4c = object->s32_34;
      object->s32_50 = object->s32_38;
      object->s32_54 = object->s32_3c;
      object->s32_58 = object->s32_40;
      object->s32_5c = object->s32_44;
    }
    else
    {
      if (item_ptr == 0)
      {
        object->s32_90 = 0;
        return;
      }
      offset = GT_LOAD_FN(Vcall_00474e68_3, GT_LOAD_P(Vtable_00474e68_ptr2, item_ptr->ptr_0)->ptr_18)(item_ptr);
      if ((offset == 0) && ((GT_LOAD_FN(Vcall_00474e68_4, GT_LOAD_P(Vtable_00474e68_object, object->ptr_0)->ptr_10)(&frame.slot_40, object, 0, 0, 1, object->s32_2c), frame.slot_40 == (-1))))
      {
        if (frame.slot_3c == (-1))
        {
          object->s32_90 = 0;
          return;
        }
        GT_STORE_P(object->ptr_90 , (void *) ((void *) item_ptr));
        return;
      }
    }
  }
  GT_STORE_P(object->ptr_90 , (void *) ((void *) item_ptr));
  return;
}
