/* GT PSP EBOOT 0x002503c8 - leaf helper */
#include "p2r8_b09_00.h"
void fn_str_stmember_002503c8(void *value, Arg1Object_8a13c2 *object2, Arg2Object_c69dde *object3)
{
  Frame_002503c8 frame;
  LocalView_p2r8_b09_00_002503c8_tmp *object_ptr;
  LocalView_p2r8_b09_00_002503c8_tmp2 *item_ptr;
  u32 result;
  u32 call_result;
  LocalView_p2r8_b09_00_002503c8_obj2 *node_ptr;
  s32 offset;
  FnPtr_002503c8_ptr2 word;
  Vtable_002503c8_ptr *record_ptr;
  node_ptr = GT_LOAD_P(LocalView_p2r8_b09_00_002503c8_obj2, object3->ptr_0);
  if (node_ptr == 0)
  {
    FUN_00257b7c(gen_str_004ab520);
  }
  object_ptr = (void *) GT_LOAD_FN(Vcall_002503c8_2, GT_LOAD_P(Vtable_002503c8_ptr, node_ptr->ptr_0)->ptr_90)(node_ptr);
  node_ptr = GT_LOAD_P(LocalView_p2r8_b09_00_002503c8_obj2, object3->ptr_0);
  if (object_ptr == 0)
  {
    if (node_ptr == 0)
    {
      FUN_00257b7c(gen_str_004ab520);
    }
    /* lw v1,(s0): slot 0xd4 of the node's own vtable */
    record_ptr = GT_LOAD_P(Vtable_002503c8_ptr, node_ptr->ptr_0);
    object_ptr = (void *) GT_LOAD_FN(Vcall_002503c8_2, record_ptr->ptr_d4)(node_ptr);
    if (object_ptr != 0)
    {
      node_ptr = GT_LOAD_P(LocalView_p2r8_b09_00_002503c8_obj2, object3->ptr_0);
      word = GT_LOAD_FN(FnPtr_002503c8_ptr2, GT_LOAD_P(Vtable_002503c8_object2, object2->ptr_0)->ptr_e0);
      if (node_ptr == 0)
      {
        FUN_00257b7c(gen_str_004ab520);
      }
      result = GT_LOAD_FN(Vcall_002503c8_3, GT_LOAD_P(Vtable_002503c8_ptr, node_ptr->ptr_0)->ptr_dc)(node_ptr, 0);
      node_ptr = GT_LOAD_P(LocalView_p2r8_b09_00_002503c8_obj2, object3->ptr_0);
      if (node_ptr == 0)
      {
        FUN_00257b7c(gen_str_004ab520);
      }
      call_result = GT_LOAD_FN(Vcall_002503c8_4, GT_LOAD_P(Vtable_002503c8_ptr, node_ptr->ptr_0)->ptr_d8)(node_ptr);
      (*word)(object2, 0, result, call_result);
    }
  }
  else
  {
    if (node_ptr == 0)
    {
      FUN_00257b7c(gen_str_004ab520);
    }
    /* lw v1,(node): the call reads the object's own vtable */
    record_ptr = GT_LOAD_P(Vtable_002503c8_ptr, node_ptr->ptr_0);
    GT_LOAD_FN(Vcall_002503c8_5, record_ptr->ptr_a8)(&frame.slot_48, node_ptr);
    while (1)
    {
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r8_b09_00_002503c8_obj2, frame.slot_48);
      if (GT_LOAD_P(LocalView_p2r8_b09_00_002503c8_obj2, frame.slot_48) == 0)
      {
        FUN_00257b7c(gen_str_004ab5ec);
        node_ptr = 0;
      }
      else
      {
        node_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r8_b09_00_002503c8_obj2, frame.slot_48)->voidptr_14);
      }
      item_ptr = (void *) GT_LOAD_FN(Vcall_002503c8_6, GT_LOAD_P(Vtable_002503c8_ptr, node_ptr->ptr_0)->ptr_8)(node_ptr);
      if (item_ptr == 0)
        break;
      GT_LOAD_FN(Vcall_002503c8_1, GT_LOAD_P(Vtable_002503c8_obj1, ((LocalView_p2r8_b09_00_002503c8_obj1 *) GT_LOAD_P(LocalView_p2r8_b09_00_002503c8_tmp, object_ptr->ptr_14))->ptr_0)->ptr_c)(((LocalView_p2r8_b09_00_002503c8_obj1 *) GT_LOAD_P(LocalView_p2r8_b09_00_002503c8_tmp, object_ptr->ptr_14)));
      if (GT_LOAD_P(LocalView_p2r8_b09_00_002503c8_obj2, frame.slot_48) == 0)
      {
        FUN_00257b7c(gen_str_004ab5ec);
        node_ptr = 0;
      }
      else
      {
        node_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r8_b09_00_002503c8_obj2, frame.slot_48)->voidptr_14);
      }
      thunk_FUN_6c6e_00272abc(&frame.slot_44, ((void *) node_ptr) + 4);
      node_ptr = GT_LOAD_P(LocalView_p2r8_b09_00_002503c8_obj2, frame.slot_44);
      if (GT_LOAD_P(LocalView_p2r8_b09_00_002503c8_obj2, frame.slot_44) == 0)
      {
        FUN_00257b7c(gen_str_004ab520);
        object_ptr = 0;
      }
      else
      {
        record_ptr = (void *) GT_LOAD_P(Vtable_002503c8_ptr, GT_LOAD_P(LocalView_p2r8_b09_00_002503c8_obj2, frame.slot_44)->ptr_0);
      }
      GT_LOAD_FN(Vcall_002503c8_7, record_ptr->ptr_84)(&frame.slot_4c, node_ptr, 0);
      node_ptr = GT_LOAD_P(LocalView_p2r8_b09_00_002503c8_obj2, frame.slot_4c);
      if (GT_LOAD_P(LocalView_p2r8_b09_00_002503c8_obj2, frame.slot_4c) == 0)
      {
        FUN_00257b7c(gen_str_004ab520);
        object_ptr = 0;
      }
      else
      {
        record_ptr = (void *) GT_LOAD_P(Vtable_002503c8_ptr, GT_LOAD_P(LocalView_p2r8_b09_00_002503c8_obj2, frame.slot_4c)->ptr_0);
      }
      GT_LOAD_FN(Vcall_002503c8_5, record_ptr->ptr_5c)(frame.slot_40, node_ptr);
      FUN_002579ec(&frame.slot_4c);
      node_ptr = GT_LOAD_P(LocalView_p2r8_b09_00_002503c8_obj2, frame.slot_44);
      if (GT_LOAD_P(LocalView_p2r8_b09_00_002503c8_obj2, frame.slot_44) == 0)
      {
        FUN_00257b7c(gen_str_004ab520);
        object_ptr = 0;
      }
      else
      {
        record_ptr = (void *) GT_LOAD_P(Vtable_002503c8_ptr, GT_LOAD_P(LocalView_p2r8_b09_00_002503c8_obj2, frame.slot_44)->ptr_0);
      }
      GT_LOAD_FN(Vcall_002503c8_7, record_ptr->ptr_84)(frame.slot_3c, node_ptr, 1);
      object_ptr = FUN_004191ac(value + 0x38, frame.slot_40);
      if (object_ptr != (value + 0x3c))
      {
        item_ptr = (void *) GT_LOAD_P(LocalView_p2r8_b09_00_002503c8_tmp, object_ptr->ptr_14);
        if (item_ptr == 0)
        {
          FUN_00257b7c(gen_str_004ab594);
        }
        offset = item_ptr->s32_10;
        item_ptr = GT_LOAD_P(void, object2->voidptr_1c);
        if (object2->s32_1c == 0)
        {
          if (GT_LOAD_P(LocalView_p2r8_b09_00_002503c8_tmp2, object2->ptr_18) == 0)
          {
            FUN_00257b7c(gen_str_004ab540);
            item_ptr = 0;
          }
          else
          {
            item_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r8_b09_00_002503c8_tmp2, object2->ptr_18)->voidptr_c);
          }
        }
        object_ptr = GT_LOAD_P(LocalView_p2r8_b09_00_002503c8_tmp, object_ptr->ptr_14);
        if (object_ptr == 0)
        {
          FUN_70d5_00257b7c(gen_str_004ab594, 0xc);
        }
        FUN_02f4_00253b54(&frame.slot_50, ((void *) object_ptr) + 0xc, &object2->ptr_18, ((void *) item_ptr) + offset);
        node_ptr = GT_LOAD_P(LocalView_p2r8_b09_00_002503c8_obj2, frame.slot_50);
        if (GT_LOAD_P(LocalView_p2r8_b09_00_002503c8_obj2, frame.slot_50) == 0)
        {
          FUN_00257b7c(gen_str_004ab5e0);
          object_ptr = 0;
        }
        else
        {
          record_ptr = (void *) GT_LOAD_P(Vtable_002503c8_ptr, GT_LOAD_P(LocalView_p2r8_b09_00_002503c8_obj2, frame.slot_50)->ptr_0);
        }
        GT_LOAD_FN(Vcall_002503c8_5, record_ptr->ptr_f4)(node_ptr, frame.slot_3c);
        FUN_002579ec(&frame.slot_50);
      }
      FUN_002579ec(frame.slot_3c);
      FUN_00265d68(frame.slot_40);
      FUN_002579ec(&frame.slot_44);
    }

    FUN_002579ec(&frame.slot_48);
  }
  return;
}
