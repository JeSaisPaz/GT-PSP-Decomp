/* GT PSP EBOOT 0x00256d68 - leaf helper */
#include "p2_b09_00.h"
void *fn_str_strecord_00256d68(void *value, Arg1Object_60e249 *value2, Arg2Object_5d06aa *value3)
{
  Frame_00256d68 frame;
  u32 result;
  u32 call_result;
  void *aux_ptr;
  s32 out_value;
  s32 offset;
  LocalView_p2_b09_00_00256d68_obj2 *object_ptr;
  u32 *temp_ptr;
  u32 delta;
  Vtable_00256d68_ptr *item_ptr;
  if (value2->u8_40 == '\0')
  {
    FUN_00294c1c(&frame.slot_34, value2->u32_3c);
    if (value2->s32_3c != 0)
    {
      delta = 0;
      object_ptr = GT_LOAD_P(LocalView_p2_b09_00_00256d68_obj2, value2->ptr_38);
      while (1)
      {
        if (object_ptr == 0)
        {
          FUN_00257b7c(gen_str_004abb04);
          offset = 0;
        }
        else
        {
          offset = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_00256d68_ptr, object_ptr->ptr_0);
        }
        out_value = GT_LOAD_FN(Vcall_00256d68_1, GT_LOAD_P(Vtable_00256d68_ptr, *((GT_PTR32(void) *) (void *) (object_ptr)))->ptr_120)(object_ptr);
        offset = value3->s32_1c;
        if (value3->s32_1c == 0)
        {
          if (GT_LOAD_P(LocalView_p2_b09_00_NestedView_00256d68_1, value3->ptr_18) == 0)
          {
            FUN_00257b7c(gen_str_004abb0c);
            offset = 0;
          }
          else
          {
            offset = GT_LOAD_P(LocalView_p2_b09_00_NestedView_00256d68_1, value3->ptr_18)->s32_c;
          }
        }
        temp_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_p2_b09_00_NestedView_00256d68_2, frame.slot_34)->voidptr_14) + (delta * 4);
        FUN_7a4f_00253b54(&frame.slot_4c, &value2->ptr_38, &value3->ptr_18, offset + (delta * out_value));
        object_ptr = GT_LOAD_P(LocalView_p2_b09_00_00256d68_obj2, frame.slot_4c);
        if (GT_LOAD_P(LocalView_p2_b09_00_00256d68_obj2, frame.slot_4c) == 0)
        {
          FUN_00257b7c(gen_str_004abbb4);
        }
        item_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) (GT_LOAD_P(LocalView_p2_b09_00_00256d68_obj2, frame.slot_4c)))[0]);
        GT_LOAD_FN(Vcall_00256d68_2, item_ptr->ptr_f0)(&frame.slot_48, object_ptr);
        if (temp_ptr != (&frame.slot_48))
        {
          FUN_00257ad8(temp_ptr, frame.slot_48);
        }
        FUN_002579ec(&frame.slot_48);
        FUN_002579ec(&frame.slot_4c);
        delta = delta + 1;
        if (value2->u32_3c <= delta)
          break;
        object_ptr = GT_LOAD_P(LocalView_p2_b09_00_00256d68_obj2, value2->ptr_38);
      }

    }
    thunk_FUN_00257a78(value, &frame.slot_34);
    FUN_002579ec(&frame.slot_34);
  }
  else
  {
    offset = value3->s32_1c;
    if (value3->s32_1c == 0)
    {
      if (GT_LOAD_P(LocalView_p2_b09_00_NestedView_00256d68_1, value3->ptr_18) == 0)
      {
        FUN_00257b7c(gen_str_004abb0c);
        offset = 0;
      }
      else
      {
        offset = GT_LOAD_P(LocalView_p2_b09_00_NestedView_00256d68_1, value3->ptr_18)->s32_c;
      }
    }
    object_ptr = GT_LOAD_P(LocalView_p2_b09_00_00256d68_obj2, value3->ptr_14);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004abb04);
      out_value = 0;
    }
    else
    {
      out_value = (s32) (__UINTPTR_TYPE__) GT_LOAD_P(Vtable_00256d68_ptr, object_ptr->ptr_0);
    }
    result = GT_LOAD_FN(Vcall_00256d68_1, GT_LOAD_P(Vtable_00256d68_ptr, object_ptr->ptr_0)->ptr_120)(object_ptr);
    FUN_d97a_002910d0(&frame.slot_3c, offset, result, 0x10);
    object_ptr = GT_LOAD_P(LocalView_p2_b09_00_00256d68_obj2, frame.slot_3c);
    if (GT_LOAD_P(LocalView_p2_b09_00_00256d68_obj2, frame.slot_3c) == 0)
    {
      FUN_00257b7c(gen_str_004abbc0);
    }
    item_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) (GT_LOAD_P(LocalView_p2_b09_00_00256d68_obj2, frame.slot_3c)))[0]);
    result = GT_LOAD_FN(Vcall_00256d68_3, item_ptr->ptr_dc)(object_ptr, 0);
    if (GT_LOAD_P(LocalView_p2_b09_00_00256d68_obj2, frame.slot_3c) == 0)
    {
      FUN_00257b7c(gen_str_004abbc0);
    }
    call_result = GT_LOAD_FN(Vcall_00256d68_1, GT_LOAD_P(Vtable_00256d68_obj1, ((LocalView_p2_b09_00_00256d68_obj1 *) GT_LOAD_P(LocalView_p2_b09_00_00256d68_obj2, frame.slot_3c))->ptr_0)->ptr_d8)(GT_LOAD_P(LocalView_p2_b09_00_00256d68_obj2, frame.slot_3c));
    aux_ptr = FUN_00257c20(0x18, 4);
    FUN_00252018(aux_ptr, result, call_result, 0, 0);
    GT_STORE_P(frame.slot_50 , aux_ptr);
    FUN_6c6e_00257ab8(frame.slot_38, &frame.slot_50);
    GT_STORE_P(frame.slot_40 , value2);
    thunk_FUN_00257ab8(&frame.slot_34, &frame.slot_40);
    FUN_7a4f_00253b54(&frame.slot_44, &frame.slot_34, frame.slot_38, result);
    if (frame.slot_44 == 0)
    {
      FUN_00257b7c(gen_str_004abbb4);
    }
    FUN_5ca4_00252974(frame.slot_44);
    FUN_4202_002579ec(&frame.slot_44);
    thunk_FUN_00257a78(value, &frame.slot_3c);
    FUN_002579ec(&frame.slot_34);
    FUN_002579ec(frame.slot_38);
    FUN_002579ec(&frame.slot_3c);
  }
  return value;
}
