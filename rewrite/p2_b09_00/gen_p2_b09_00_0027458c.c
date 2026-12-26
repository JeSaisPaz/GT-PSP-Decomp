/* GT PSP EBOOT 0x0027458c - leaf helper */
#include "p2_b09_00.h"
u32 gen_p2_b09_00_0027458c(u32 *object, Arg1Object_db95c4 *object2, s32 value3, Arg3Object_1075bd *object4)
{
  Frame_0027458c frame;
  LocalView_p2_b09_00_0027458c_tmp *object_ptr;
  u32 state;
  u32 status;
  LocalView_p2_b09_00_0027458c_ptr *item_ptr;
  LocalView_p2_b09_00_0027458c_ptr2 *node_ptr;
  GT_PTR32(s32) *aux_ptr;
  GT_PTR32(s32) *temp_ptr;
  GT_PTR32(s32) *call_ptr;
  u32 word;
  s32 mode;
  Vtable_0027458c_ptr *record_ptr;
  mode = GT_LOAD_P(LocalView_p2_b09_00_NestedView_0027458c_1, object2->ptr_0)->s32_8;
  if (value3 == 1)
  {
    if (((void *) GT_LOAD_P(LocalView_p2_b09_00_0027458c_ptr, object4->ptr_0)) == 0)
    {
      return 0;
    }
    object_ptr = (void *) GT_LOAD_FN(Vcall_0027458c_1, GT_LOAD_P(Vtable_0027458c_obj1, ((LocalView_p2_b09_00_0027458c_obj1 *) GT_LOAD_P(LocalView_p2_b09_00_0027458c_ptr, object4->ptr_0))->ptr_0)->ptr_24)(((LocalView_p2_b09_00_0027458c_obj1 *) GT_LOAD_P(LocalView_p2_b09_00_0027458c_ptr, object4->ptr_0)));
    if (object_ptr != 0)
    {
      while (1)
      {
        item_ptr = (void *) (GT_LOAD_P(s32, *((GT_PTR32(s32) *) (((u8 *) (((void *) object_ptr) + (mode * 4))) + 0x3c))));
        if (item_ptr == 0)
        {
          object_ptr = GT_LOAD_P(LocalView_p2_b09_00_0027458c_tmp, object_ptr->ptr_38);
        }
        else
        {
          if (item_ptr->s32_4 != 0)
          {
            GT_LOAD_FN(Vcall_0027458c_2, GT_LOAD_P(Vtable_0027458c_ptr, item_ptr->ptr_0)->ptr_2c)(item_ptr, object, 1, object4);
            return 1;
          }
          object_ptr = GT_LOAD_P(LocalView_p2_b09_00_0027458c_tmp, object_ptr->ptr_38);
        }
        if (object_ptr == 0)
          break;
        if (object_ptr->s32_4 == 0)
        {
          return 0;
        }
      }

      return 0;
    }
  }
  else
  {
    item_ptr = GT_LOAD_P(LocalView_p2_b09_00_0027458c_ptr, object4->ptr_0);
    if ((item_ptr == 0) || ((node_ptr = (void *) (&object4->u32_4), object4->u32_4 == 0)))
    {
      if (mode == 4)
      {
        node_ptr = (void *) (&frame.slot_48);
        FUN_00293a6c(node_ptr, ((void *) item_ptr) == GT_LOAD_P(void, object4->voidptr_4));
        if (((void *) object) != node_ptr)
        {
          FUN_00257ad8(object, frame.slot_48);
        }
      }
      else
      {
        if (mode != 0xd)
        {
          return 0;
        }
        node_ptr = (void *) (&frame.slot_4c);
        FUN_00293a6c(node_ptr, ((void *) item_ptr) != GT_LOAD_P(void, object4->voidptr_4));
        if (((void *) object) != node_ptr)
        {
          FUN_00257ad8(object, frame.slot_4c);
        }
      }
      FUN_002579ec(node_ptr);
      return 1;
    }
    state = GT_LOAD_FN(Vcall_0027458c_2, GT_LOAD_P(Vtable_0027458c_ptr, item_ptr->ptr_0)->ptr_2c)(item_ptr, 0, 0, 0);
    item_ptr = GT_LOAD_P(void, object4->voidptr_4);
    if (item_ptr == 0)
    {
      FUN_00257b7c(gen_str_004ace38);
    }
    status = GT_LOAD_FN(Vcall_0027458c_2, GT_LOAD_P(Vtable_0027458c_ptr, item_ptr->ptr_0)->ptr_2c)(item_ptr, 0, 0, 0);
    if (state < status)
    {
      call_ptr = (void *) frame.pad_tail;
      temp_ptr = (void *) (&frame.slot_44);
      do
      {
        aux_ptr = (GT_PTR32(s32) *) (((u8 *) temp_ptr) + 4);
        FUN_00272aa0(temp_ptr);
        temp_ptr = aux_ptr;
      }
      while (call_ptr != aux_ptr);
      item_ptr = GT_LOAD_P(void, node_ptr->voidptr_0);
      if (item_ptr == 0)
      {
        FUN_00257b7c(gen_str_004ace38);
        object_ptr = 0;
      }
      record_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) item_ptr)[0]);
      GT_LOAD_FN(Vcall_0027458c_3, record_ptr->ptr_68)(&frame.slot_50, item_ptr, object4);
      if (((void *) (&frame.slot_44)) != (&frame.slot_50))
      {
        FUN_6c6e_00257ad8(&frame.slot_44, GT_LOAD_P(s32, frame.slot_50));
      }
      FUN_002579ec(&frame.slot_50);
      if (GT_LOAD_P(LocalView_p2_b09_00_0027458c_tmp, frame.slot_44) == 0)
      {
        word = 0;
        label_1:
        do
        {
          call_ptr = (GT_PTR32(s32) *) (((u8 *) call_ptr) + (-4));
          FUN_002579ec(call_ptr);
        }
        while (((void *) call_ptr) != (&frame.slot_44));

        return word;
      }
      if (((void *) (&frame.slot_40)) != node_ptr)
      {
        FUN_00257ad8(&frame.slot_40, node_ptr->u32_0);
      }
      if (GT_LOAD_P(LocalView_p2_b09_00_0027458c_tmp, frame.slot_44) == 0)
      {
        FUN_00257b7c(gen_str_004ace38);
        object_ptr = 0;
      }
      record_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2_b09_00_0027458c_tmp, frame.slot_44))[0]);
      object_ptr = (void *) GT_LOAD_FN(Vcall_0027458c_4, record_ptr->ptr_24)(GT_LOAD_P(LocalView_p2_b09_00_0027458c_tmp, frame.slot_44));
      if (object_ptr != 0)
      {
        do
        {
          item_ptr = (void *) (GT_LOAD_P(s32, *((GT_PTR32(s32) *) (((u8 *) (((void *) object_ptr) + (mode * 4))) + 0x3c))));
          if (item_ptr == 0)
          {
            object_ptr = GT_LOAD_P(LocalView_p2_b09_00_0027458c_tmp, object_ptr->ptr_38);
          }
          else
          {
            if (item_ptr->s32_4 != 0)
            {
              word = 1;
              GT_LOAD_FN(Vcall_0027458c_2, GT_LOAD_P(Vtable_0027458c_ptr, item_ptr->ptr_0)->ptr_2c)(item_ptr, object, value3, &frame.slot_44);
              goto label_1;
            }
            object_ptr = GT_LOAD_P(LocalView_p2_b09_00_0027458c_tmp, object_ptr->ptr_38);
          }
        }
        while ((object_ptr != 0) && (object_ptr->s32_4 != 0));
      }
      do
      {
        call_ptr = (GT_PTR32(s32) *) (((u8 *) call_ptr) + (-4));
        FUN_002579ec(call_ptr);
      }
      while (((void *) call_ptr) != (&frame.slot_44));
      return 0;
    }
    item_ptr = GT_LOAD_P(LocalView_p2_b09_00_0027458c_ptr, object4->ptr_0);
    if (item_ptr == 0)
    {
      FUN_00257b7c(gen_str_004ace38);
      object_ptr = 0;
    }
    record_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) item_ptr)[0]);
    object_ptr = (void *) GT_LOAD_FN(Vcall_0027458c_4, record_ptr->ptr_24)(item_ptr);
    if (object_ptr != 0)
    {
      while (1)
      {
        item_ptr = (void *) (GT_LOAD_P(s32, *((GT_PTR32(s32) *) (((u8 *) (((void *) object_ptr) + (mode * 4))) + 0x3c))));
        if (item_ptr == 0)
        {
          object_ptr = GT_LOAD_P(LocalView_p2_b09_00_0027458c_tmp, object_ptr->ptr_38);
        }
        else
        {
          if (item_ptr->s32_4 != 0)
          {
            GT_LOAD_FN(Vcall_0027458c_2, GT_LOAD_P(Vtable_0027458c_ptr, item_ptr->ptr_0)->ptr_2c)(item_ptr, object, value3, object4);
            return 1;
          }
          object_ptr = GT_LOAD_P(LocalView_p2_b09_00_0027458c_tmp, object_ptr->ptr_38);
        }
        if (object_ptr == 0)
          break;
        if (object_ptr->s32_4 == 0)
        {
          return 0;
        }
      }

      return 0;
    }
  }
  return 0;
}
