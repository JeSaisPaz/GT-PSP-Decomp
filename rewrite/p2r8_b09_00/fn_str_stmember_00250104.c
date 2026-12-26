/* GT PSP EBOOT 0x00250104 - leaf helper */
#include "p2r8_b09_00.h"
void fn_str_stmember_00250104(Arg0Object_d5a46e *value, Arg1Object_5ee552 *value2, Arg2Object_4a5560 *object3)
{
  Frame_00250104 frame;
  LocalView_p2r8_b09_00_00250104_ptr *object_ptr;
  LocalView_p2r8_b09_00_00250104_tmp *item_ptr;
  s32 offset;
  s32 delta;
  LocalView_p2r8_b09_00_00250104_tmp4 *node_ptr;
  Vtable_00250104_object3 *record_ptr;
  object_ptr = GT_LOAD_P(void, object3->voidptr_0);
  if (object_ptr == 0)
  {
    node_ptr = GT_LOAD_P(LocalView_p2r8_b09_00_00250104_tmp4, value->ptr_44);
    if ((((void *) value) + 0x3c) != node_ptr)
    {
      do
      {
        item_ptr = GT_LOAD_P(void, node_ptr->voidptr_14);
        if (item_ptr == 0)
        {
          FUN_00257b7c(gen_str_004ab594);
        }
        offset = item_ptr->s32_10;
        item_ptr = GT_LOAD_P(void, value2->voidptr_1c);
        if (value2->s32_1c == 0)
        {
          if (GT_LOAD_P(LocalView_p2r8_b09_00_00250104_tmp, value2->ptr_18) == 0)
          {
            FUN_00257b7c(gen_str_004ab540);
            item_ptr = 0;
          }
          else
          {
            item_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r8_b09_00_00250104_tmp, value2->ptr_18)->voidptr_c);
          }
        }
        delta = node_ptr->s32_14;
        if (delta == 0)
        {
          FUN_70d5_00257b7c(gen_str_004ab594, 0xc);
        }
        FUN_00253b54(&frame.slot_44, delta + 0xc, &value2->ptr_18, ((void *) item_ptr) + offset);
        item_ptr = GT_LOAD_P(LocalView_p2r8_b09_00_00250104_tmp, frame.slot_44);
        if (GT_LOAD_P(LocalView_p2r8_b09_00_00250104_tmp, frame.slot_44) == 0)
        {
          FUN_6c6e_00257b7c(gen_str_004ab5e0, object3);
        }
        FUN_00252824(item_ptr, object3);
        FUN_002579ec(&frame.slot_44);
        node_ptr = thunk_FUN_0035b100(node_ptr);
      }
      while (((void *) node_ptr) != (((void *) value) + 0x3c));
    }
  }
  else
  {
    node_ptr = (void *) GT_LOAD_FN(Vcall_00250104_4, GT_LOAD_P(Vtable_00250104_ptr, object_ptr->ptr_0)->ptr_90)(object_ptr);
    if (node_ptr != 0)
    {
      object3 = GT_LOAD_P(void, object3->voidptr_0);
      if (object3 == 0)
      {
        FUN_00257b7c(gen_str_004ab520);
        node_ptr = 0;
      }
      record_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) object3)[0]);
      GT_LOAD_FN(Vcall_00250104_2, record_ptr->ptr_a8)(&frame.slot_40, object3);
      while (1)
      {
        node_ptr = (void *) GT_LOAD_P(LocalView_p2r8_b09_00_00250104_ptr, frame.slot_40);
        if (GT_LOAD_P(LocalView_p2r8_b09_00_00250104_ptr, frame.slot_40) == 0)
        {
          FUN_00257b7c(gen_str_004ab5ec);
          object_ptr = 0;
        }
        else
        {
          object_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r8_b09_00_00250104_ptr, frame.slot_40)->voidptr_14);
        }
        item_ptr = (void *) GT_LOAD_FN(Vcall_00250104_5, GT_LOAD_P(Vtable_00250104_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr);
        if (item_ptr == 0)
          break;
        GT_LOAD_FN(Vcall_00250104_1, GT_LOAD_P(Vtable_00250104_obj1, ((LocalView_p2r8_b09_00_00250104_obj1 *) GT_LOAD_P(void, node_ptr->voidptr_14))->ptr_0)->ptr_c)(((LocalView_p2r8_b09_00_00250104_obj1 *) GT_LOAD_P(void, node_ptr->voidptr_14)));
        if (GT_LOAD_P(LocalView_p2r8_b09_00_00250104_ptr, frame.slot_40) == 0)
        {
          FUN_00257b7c(gen_str_004ab5ec);
          object_ptr = 0;
        }
        else
        {
          object_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r8_b09_00_00250104_ptr, frame.slot_40)->voidptr_14);
        }
        thunk_FUN_6c6e_00272abc(frame.slot_3c, ((void *) object_ptr) + 4);
        object_ptr = (void *) GT_LOAD_P(LocalView_p2r8_b09_00_00250104_tmp4, frame.slot_3c[0]);
        if (GT_LOAD_P(LocalView_p2r8_b09_00_00250104_tmp4, frame.slot_3c[0]) == 0)
        {
          FUN_00257b7c(gen_str_004ab520);
          node_ptr = 0;
        }
        record_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r8_b09_00_00250104_tmp4, frame.slot_3c[0]))[0]);
        GT_LOAD_FN(Vcall_00250104_3, record_ptr->ptr_84)(&frame.slot_4c, object_ptr, 0);
        object_ptr = GT_LOAD_P(LocalView_p2r8_b09_00_00250104_ptr, frame.slot_4c);
        if (GT_LOAD_P(LocalView_p2r8_b09_00_00250104_ptr, frame.slot_4c) == 0)
        {
          FUN_00257b7c(gen_str_004ab520);
          node_ptr = 0;
        }
        else
        {
          record_ptr = (void *) GT_LOAD_P(Vtable_00250104_ptr, GT_LOAD_P(LocalView_p2r8_b09_00_00250104_ptr, frame.slot_4c)->ptr_0);
        }
        GT_LOAD_FN(Vcall_00250104_2, record_ptr->ptr_5c)(frame.slot_48, object_ptr);
        object_ptr = (void *) GT_LOAD_P(LocalView_p2r8_b09_00_00250104_tmp4, frame.slot_3c[0]);
        if (GT_LOAD_P(LocalView_p2r8_b09_00_00250104_tmp4, frame.slot_3c[0]) == 0)
        {
          FUN_00257b7c(gen_str_004ab520);
          node_ptr = 0;
        }
        record_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r8_b09_00_00250104_tmp4, frame.slot_3c[0]))[0]);
        GT_LOAD_FN(Vcall_00250104_3, record_ptr->ptr_84)(frame.slot_50, object_ptr, 1);
        FUN_002525c0(value2, frame.slot_48, frame.slot_50);
        FUN_002579ec(frame.slot_50);
        FUN_00265d68(frame.slot_48);
        FUN_002579ec(&frame.slot_4c);
        FUN_002579ec(frame.slot_3c);
      }

      FUN_002579ec(&frame.slot_40);
    }
  }
  return;
}
