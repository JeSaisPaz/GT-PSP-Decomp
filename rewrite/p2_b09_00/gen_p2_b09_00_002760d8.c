/* GT PSP EBOOT 0x002760d8 - leaf helper */
#include "p2_b09_00.h"
void gen_p2_b09_00_002760d8(Arg0Object_05cc3c *value, u32 *object2, s32 *object3)
{
  Frame_002760d8 frame;
  LocalView_p2_b09_00_002760d8_tmp *object_ptr;
  LocalView_p2_b09_00_002760d8_tmp2 *item_ptr;
  void *aux_ptr;
  LocalView_p2_b09_00_002760d8_ptr *node_ptr;
  LocalView_p2_b09_00_002760d8_tmp4 *record_ptr;
  if (value->s32_10 == 0)
  {
    if ((*object3) == 0)
    {
      return;
    }
    object_ptr = FUN_00257c20(0x240, 4);
    aux_ptr = &object_ptr->u32_4;
    object_ptr->u32_14 = 0;
    object_ptr->u32_4 = 0;
    object_ptr->u32_8 = 0;
    GT_STORE_P(object_ptr->ptr_c , aux_ptr);
    GT_STORE_P(object_ptr->ptr_10 , aux_ptr);
    GT_STORE_P(value->ptr_10 , (void *) object_ptr);
    item_ptr = FUN_00421af4(object_ptr, object2);
    if ((aux_ptr == item_ptr) || ((*object2) < item_ptr->u32_10))
    {
      FUN_00272aa0(frame.slot_50);
      FUN_6c6e_0026572c(frame.slot_48, object2);
      thunk_FUN_6c6e_00272abc(frame.slot_44, frame.slot_50);
      item_ptr = FUN_00421e64(object_ptr, item_ptr, frame.slot_48);
      FUN_002579ec(frame.slot_44);
      FUN_00265d68(frame.slot_48);
      FUN_002579ec(frame.slot_50);
    }
    label_1:
    if (object3 != (((void *) item_ptr) + 0x14))
    {
      FUN_f599_00257ad8(((void *) item_ptr) + 0x14, *object3);
    }

    return;
  }
  object_ptr = FUN_fix1454fe_00421c78(GT_LOAD_P(LocalView_p2_b09_00_002760d8_tmp, value->ptr_10), object2);
  record_ptr = GT_LOAD_P(void, value->voidptr_10);
  aux_ptr = ((void *) record_ptr) + 4;
  if (aux_ptr == object_ptr)
  {
    if ((*object3) == 0)
    {
      return;
    }
    item_ptr = FUN_00421af4(record_ptr, object2);
    if ((aux_ptr == item_ptr) || ((*object2) < item_ptr->u32_10))
    {
      FUN_00272aa0(frame.slot_4c);
      FUN_6c6e_0026572c(frame.slot_40, object2);
      thunk_FUN_6c6e_00272abc(frame.slot_3c, frame.slot_4c);
      item_ptr = FUN_00421e64(record_ptr, item_ptr, frame.slot_40);
      FUN_002579ec(frame.slot_3c);
      FUN_00265d68(frame.slot_40);
      FUN_002579ec(frame.slot_4c);
    }
    goto label_1;
  }
  if ((*object3) == 0)
  {
    object_ptr = FUN_0035b444(object_ptr, aux_ptr);
    FUN_4202_002579ec(&object_ptr->s32_14);
    FUN_00265d68(&object_ptr->s32_10);
    thunk_FUN_2d65_00257c54(object_ptr, 0x18, 4);
    record_ptr->s32_14 = record_ptr->s32_14 + (-1);
  }
  else
  {
    if (object_ptr->s32_14 != 0)
    {
      node_ptr = GT_LOAD_P(void, object_ptr->voidptr_14);
      if (node_ptr == 0)
      {
        FUN_00257b7c(gen_str_004ace38);
        item_ptr = 0;
      }
      else
      {
        (void) item_ptr;
      }
      item_ptr = (void *) GT_LOAD_FN(Vcall_002760d8_1, GT_LOAD_P(Vtable_002760d8_ptr, node_ptr->ptr_0)->ptr_28)(node_ptr);
      if (item_ptr != 0)
      {
        node_ptr = GT_LOAD_P(void, object_ptr->voidptr_14);
        if (node_ptr == 0)
        {
          FUN_00257b7c(gen_str_004ace38);
          object_ptr = 0;
        }
        else
        {
          (void) object_ptr;
        }
        GT_LOAD_FN(Vcall_002760d8_2, GT_LOAD_P(Vtable_002760d8_ptr, node_ptr->ptr_0)->ptr_64)(node_ptr, object3);
        object_ptr = GT_LOAD_P(void, value->voidptr_10);
        goto label_2;
      }
    }
    if (object3 == ((void *) (((u8 *) object_ptr) + 0x14)))
    {
      object_ptr = GT_LOAD_P(void, value->voidptr_10);
      goto label_2;
    }
    FUN_f599_00257ad8((void *) (((u8 *) object_ptr) + 0x14), *object3);
  }
  object_ptr = GT_LOAD_P(void, value->voidptr_10);
  label_2:
  if (object_ptr->s32_14 != 0)
  {
    return;
  }

  value->u32_10 = 0;
  if (object_ptr == 0)
  {
    return;
  }
  FUN_00421bfc(object_ptr, object_ptr->u32_8);
  thunk_FUN_2d65_00257c54(object_ptr, 0x240, 4);
  return;
}
