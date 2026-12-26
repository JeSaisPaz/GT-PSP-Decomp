/* GT PSP EBOOT 0x00275dd4 - leaf helper */
#include "p2r4_b09_00.h"
void gen_p2r4_b09_00_00275dd4(Arg0Object_204433 *value, s32 *object2, u32 *object3, Arg3Object_029a93 *object4)
{
  Frame_00275dd4 frame;
  LocalView_p2r4_b09_00_00275dd4_tmp *object_ptr;
  LocalView_p2r4_b09_00_00275dd4_tmp2 *item_ptr;
  LocalView_p2r4_b09_00_00275dd4_ptr *node_ptr;
  if (value->s32_10 == 0)
  {
    node_ptr = (void *) (&frame.slot_38);
    FUN_00272aa0(node_ptr);
    if (((void *) object2) != node_ptr)
    {
      FUN_56a5_00257ad8(object2, frame.slot_38);
    }
  }
  else
  {
    object_ptr = FUN_00421c78(value->s32_10, object3);
    if (((void *) (((u8 *) GT_LOAD_P(void, value->voidptr_10)) + 4)) != object_ptr)
    {
      if (object_ptr->s32_14 != 0)
      {
        node_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_14);
        if (node_ptr == 0)
        {
          FUN_00257b7c(gen_str_004ace38);
          item_ptr = 0;
        }
        else
        {
          (void) item_ptr;
        }
        item_ptr = (void *) GT_LOAD_FN(Vcall_00275dd4_1, GT_LOAD_P(Vtable_00275dd4_ptr, node_ptr->ptr_0)->ptr_28)(node_ptr);
        if (item_ptr != 0)
        {
          node_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_14);
          if (node_ptr == 0)
          {
            FUN_00257b7c(gen_str_004ace38);
            object_ptr = 0;
          }
          else
          {
            (void) object_ptr;
          }
          GT_LOAD_FN(Vcall_00275dd4_2, GT_LOAD_P(Vtable_00275dd4_ptr, node_ptr->ptr_0)->ptr_60)(&frame.slot_30, node_ptr);
          if (object2 != (&frame.slot_30))
          {
            FUN_56a5_00257ad8(object2, frame.slot_30);
          }
          FUN_4202_002579ec(&frame.slot_30);
          goto label_1;
        }
      }
      if (object2 != (&object_ptr->s32_14))
      {
        FUN_56a5_00257ad8(object2, object_ptr->u32_14);
      }
      goto label_1;
    }
    node_ptr = (void *) (&frame.slot_34);
    FUN_00272aa0(node_ptr);
    if (((void *) object2) != node_ptr)
    {
      FUN_56a5_00257ad8(object2, frame.slot_34);
    }
  }
  FUN_002579ec(node_ptr);
  label_1:
  object_ptr = (void *) GT_LOAD_P(void, *((GT_PTR32(void) *) (void *) object2));
  if ((object_ptr == 0) && ((node_ptr = GT_LOAD_P(LocalView_p2r4_b09_00_00275dd4_ptr, object4->ptr_0), node_ptr != 0)))
  {
    if (value->s32_10 == 0)
    {
      object_ptr = FUN_00257c20(0x240, 4);
      GT_STORE_P(object_ptr->ptr_10 , (void *) (&object_ptr->u32_4));
      object_ptr->u32_14 = 0;
      object_ptr->u32_4 = 0;
      object_ptr->u32_8 = 0;
      GT_STORE_P(object_ptr->ptr_c , (void *) (&object_ptr->u32_4));
      GT_STORE_P(value->ptr_10 , (void *) ((void *) object_ptr));
      node_ptr = GT_LOAD_P(LocalView_p2r4_b09_00_00275dd4_ptr, object4->ptr_0);
    }
    if (node_ptr == 0)
    {
      FUN_00257b7c(gen_str_004ace38);
      object_ptr = 0;
    }
    else
    {
      (void) object_ptr;
    }
    object_ptr = (void *) GT_LOAD_FN(Vcall_00275dd4_1, GT_LOAD_P(Vtable_00275dd4_ptr, node_ptr->ptr_0)->ptr_c8)(node_ptr);
    node_ptr = GT_LOAD_P(LocalView_p2r4_b09_00_00275dd4_ptr, object4->ptr_0);
    if (object_ptr == 0)
    {
      if (node_ptr == 0)
      {
        FUN_00257b7c(gen_str_004ace38);
        object_ptr = 0;
      }
      else
      {
        (void) object_ptr;
      }
      GT_LOAD_FN(Vcall_00275dd4_2, GT_LOAD_P(Vtable_00275dd4_ptr, node_ptr->ptr_0)->ptr_60)(&frame.slot_3c, node_ptr);
      if (object2 != (&frame.slot_3c))
      {
        FUN_56a5_00257ad8(object2, frame.slot_3c);
      }
      FUN_4202_002579ec(&frame.slot_3c);
      object_ptr = (void *) GT_LOAD_P(void, value->voidptr_10);
    }
    else
    {
      if (node_ptr == 0)
      {
        FUN_00257b7c(gen_str_004ace38);
        object_ptr = 0;
      }
      else
      {
        (void) object_ptr;
      }
      GT_LOAD_FN(Vcall_00275dd4_3, GT_LOAD_P(Vtable_00275dd4_ptr, node_ptr->ptr_0)->ptr_cc)(node_ptr, object2, 0, 0);
      object_ptr = (void *) GT_LOAD_P(void, value->voidptr_10);
    }
    item_ptr = FUN_00421af4(object_ptr, object3);
    if ((((void *) (&object_ptr->u32_4)) == item_ptr) || ((*object3) < item_ptr->u32_10))
    {
      FUN_00272aa0(frame.slot_40);
      FUN_6c6e_0026572c(frame.slot_2c, object3);
      thunk_FUN_6c6e_00272abc(frame.slot_28, frame.slot_40);
      item_ptr = FUN_00421e64(object_ptr, item_ptr, frame.slot_2c);
      FUN_002579ec(frame.slot_28);
      FUN_00265d68(frame.slot_2c);
      FUN_002579ec(frame.slot_40);
    }
    if ((((void *) item_ptr) + 0x14) != object2)
    {
      FUN_f599_00257ad8(((void *) item_ptr) + 0x14, *object2);
    }
  }

  return;
}
