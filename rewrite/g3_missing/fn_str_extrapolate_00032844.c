/* GT PSP EBOOT 0x00032844 - leaf helper */
#include "g3_missing.h"
void fn_str_extrapolate_00032844(u32 value, s32 value2, Arg2Object_ac64c5 *object3)
{
  Frame_00032844 frame;
  u8 result;
  u32 call_result;
  LocalView_g3_missing_00032844_tmp2 *object_ptr;
  LocalView_g3_missing_00032844_tmp3 *item_ptr;
  LocalView_g3_missing_00032844_ptr *node_ptr;
  s32 offset;
  LocalView_g3_missing_00032844_ptr2 *record_ptr;
  u32 out_value;
  Vtable_00032844_tmp2 *owner_ptr;
  Vtable_00032844_ptr *target_ptr;
  void *aux_ptr;
  void *temp_ptr;
  (void) value;
  if (3 < value2)
  {
    item_ptr = (void *) GT_LOAD_P(LocalView_g3_missing_00032844_ptr, object3->ptr_4);
    if (item_ptr == 0)
    {
      FUN_00257b7c(gen_str_00497798);
    }
    call_result = thunk_FUN_00281448();
    item_ptr = (void *) FUN_00272f20(item_ptr, call_result);
    if (item_ptr != 0)
    {
      node_ptr = (void *) GT_LOAD_P(LocalView_g3_missing_00032844_ptr, object3->ptr_0);
      if (node_ptr == 0)
      {
        FUN_00257b7c(gen_str_00497798);
        item_ptr = GT_LOAD_P(void, gen_ptr_00000000);
      }
      target_ptr = GT_LOAD_P(void, ((GT_PTR32(void) *) node_ptr)[0]);
      item_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00032844_2, target_ptr->ptr_3c)(node_ptr));
      node_ptr = (void *) GT_LOAD_P(LocalView_g3_missing_00032844_ptr, object3->ptr_4);
      if (node_ptr == 0)
      {
        FUN_00257b7c(gen_str_00497798);
      }
      temp_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00032844_2, GT_LOAD_P(Vtable_00032844_ptr, node_ptr->ptr_0)->ptr_3c)(node_ptr));
      thunk_FUN_00257a78(&frame.slot_6c, ((void *) object3) + 8);
      FUN_6c6e_00294674(&frame.slot_68, ((void *) object3) + 0xc);
      record_ptr = (LocalView_g3_missing_00032844_ptr2 *) ((gen_arru8_004e6190 + (((s32) ((__INTPTR_TYPE__) temp_ptr)) * 0x288)) + (((s32) ((__INTPTR_TYPE__) item_ptr)) * 0x798));
      FUN_00272aa0(&frame.slot_64);
      item_ptr = (void *) GT_LOAD_P(LocalView_g3_missing_00032844_tmp3, frame.slot_6c);
      if (GT_LOAD_P(LocalView_g3_missing_00032844_tmp3, frame.slot_6c) == 0)
      {
        FUN_00257b7c(gen_str_00497798);
      }
      FUN_00265b3c(frame.slot_70, gen_arrs8_00497990);
      item_ptr = (void *) FUN_002734b0(item_ptr, &frame.slot_64, frame.slot_70);
      FUN_00265d68(frame.slot_70);
      node_ptr = (void *) GT_LOAD_P(LocalView_g3_missing_00032844_tmp3, frame.slot_64);
      if (item_ptr != 0)
      {
        if (GT_LOAD_P(LocalView_g3_missing_00032844_tmp3, frame.slot_64) == 0)
        {
          FUN_00257b7c(gen_str_00497798);
          target_ptr = GT_LOAD_P(void, gen_ptr_00000000);
        }
        else
        {
          target_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_g3_missing_00032844_tmp3, frame.slot_64)->voidptr_0);
        }
        result = GT_LOAD_FN(Vcall_00032844_2, target_ptr->ptr_3c)(node_ptr);
        record_ptr->u8_f = result;
      }
      item_ptr = (void *) GT_LOAD_P(LocalView_g3_missing_00032844_tmp3, frame.slot_6c);
      if (GT_LOAD_P(LocalView_g3_missing_00032844_tmp3, frame.slot_6c) == 0)
      {
        FUN_00257b7c(gen_str_00497798);
      }
      FUN_00265b3c(frame.slot_74, gen_arrs8_00497998);
      item_ptr = (void *) FUN_002734b0(item_ptr, &frame.slot_64, frame.slot_74);
      FUN_00265d68(frame.slot_74);
      node_ptr = (void *) GT_LOAD_P(LocalView_g3_missing_00032844_tmp3, frame.slot_64);
      if (item_ptr != 0)
      {
        if (GT_LOAD_P(LocalView_g3_missing_00032844_tmp3, frame.slot_64) == 0)
        {
          FUN_00257b7c(gen_str_00497798);
          target_ptr = GT_LOAD_P(void, gen_ptr_00000000);
        }
        else
        {
          target_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_g3_missing_00032844_tmp3, frame.slot_64)->voidptr_0);
        }
        GT_LOAD_FN(Vcall_00032844_3, target_ptr->ptr_c)(&frame.slot_78, node_ptr);
        FUN_00378830(record_ptr, GT_LOAD_P(LocalView_g3_missing_00032844_tmp3, frame.slot_78), 0xe);
        if (((void *) (((void *) GT_LOAD_P(LocalView_g3_missing_00032844_tmp3, frame.slot_78)) + (-0xc))) == gen_arru8_00570fd0)
        {
          record_ptr->u8_e = 0;
        }
        else
        {
          if (gt_gen_xadd_0035c804(((void *) GT_LOAD_P(LocalView_g3_missing_00032844_tmp3, frame.slot_78)) + (-4), 0xffffffff) < 1)
          {
            FUN_0038142c(((void *) GT_LOAD_P(LocalView_g3_missing_00032844_tmp3, frame.slot_78)) + (-0xc), frame.slot_a0);
            record_ptr->u8_e = 0;
          }
          else
          {
            record_ptr->u8_e = 0;
          }
        }
      }
      item_ptr = (void *) GT_LOAD_P(LocalView_g3_missing_00032844_tmp3, frame.slot_6c);
      if (GT_LOAD_P(LocalView_g3_missing_00032844_tmp3, frame.slot_6c) == 0)
      {
        FUN_00257b7c(gen_str_00497798);
      }
      FUN_00265b3c(frame.slot_7c, gen_arrs8_004979a0);
      temp_ptr = (void *) FUN_002734b0(item_ptr, &frame.slot_64, frame.slot_7c);
      FUN_00265d68(frame.slot_7c);
      node_ptr = (void *) GT_LOAD_P(LocalView_g3_missing_00032844_tmp3, frame.slot_64);
      item_ptr = (void *) GT_LOAD_P(LocalView_g3_missing_00032844_tmp3, frame.slot_6c);
      if (temp_ptr != 0)
      {
        if (GT_LOAD_P(LocalView_g3_missing_00032844_tmp3, frame.slot_64) == 0)
        {
          FUN_00257b7c(gen_str_00497798);
          target_ptr = GT_LOAD_P(void, gen_ptr_00000000);
        }
        else
        {
          target_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_g3_missing_00032844_tmp3, frame.slot_64)->voidptr_0);
        }
        call_result = gt_fpu_bits(GT_LOAD_FN(Vcall_00032844_2_f, target_ptr->ptr_54)(node_ptr));
        record_ptr->u32_18 = call_result;
        item_ptr = (void *) GT_LOAD_P(LocalView_g3_missing_00032844_tmp3, frame.slot_6c);
      }
      if (item_ptr == 0)
      {
        FUN_00257b7c(gen_str_00497798);
      }
      FUN_3e18_00265b3c(frame.slot_80, gen_str_004979a8);
      item_ptr = (void *) FUN_002734b0(item_ptr, &frame.slot_64, frame.slot_80);
      FUN_00265d68(frame.slot_80);
      if (item_ptr != 0)
      {
        if (GT_LOAD_P(LocalView_g3_missing_00032844_tmp3, frame.slot_64) == 0)
        {
          FUN_00257b7c(gen_str_00497798);
          target_ptr = GT_LOAD_P(void, gen_ptr_00000000);
        }
        else
        {
          target_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_g3_missing_00032844_tmp3, frame.slot_64)->voidptr_0);
        }
        call_result = gt_fpu_bits(GT_LOAD_FN(Vcall_00032844_2_f, target_ptr->ptr_54)(GT_LOAD_P(LocalView_g3_missing_00032844_tmp3, frame.slot_64)));
        record_ptr->u32_1c = call_result;
      }
      item_ptr = (void *) GT_LOAD_P(LocalView_g3_missing_00032844_tmp2, frame.slot_68);
      if (GT_LOAD_P(LocalView_g3_missing_00032844_tmp2, frame.slot_68) == 0)
      {
        FUN_00257b7c(gen_str_004977f0);
        temp_ptr = 0;
      }
      object_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_g3_missing_00032844_tmp2, frame.slot_68)->voidptr_14);
      frame.slot_84 = (GT_LOAD_P(u8, item_ptr->ptr_18) - ((u8 *) object_ptr)) >> 2;
      node_ptr = (void *) (&frame.slot_88);
      if (frame.slot_84 < 9)
      {
        node_ptr = (void *) (&frame.slot_84);
      }
      frame.slot_88 = 8;
      GT_STORE_P(frame.slot_50 , (void *) GT_LOAD_P(void, node_ptr->voidptr_0));
      if (GT_LOAD_P(void, frame.slot_50) != 0)
      {
        record_ptr = ((void *) record_ptr) + 0x20;
        item_ptr = 0;
        do
        {
          thunk_FUN_b3b3_00272abc(&frame.slot_60, GT_LOAD_P(void, GT_LOAD_P(LocalView_g3_missing_00032844_tmp2, frame.slot_68)->voidptr_14) + (((s32) ((__INTPTR_TYPE__) item_ptr)) * 4));
          FUN_00272aa0(&frame.slot_5c);
          temp_ptr = (void *) ((__INTPTR_TYPE__) frame.slot_60);
          if (frame.slot_60 == 0)
          {
            FUN_00257b7c(gen_str_00497798);
          }
          FUN_00265b3c(frame.slot_8c, gen_arrs8_00497990);
          temp_ptr = (void *) FUN_e1a3_002734b0(temp_ptr, &frame.slot_5c, frame.slot_8c);
          FUN_00265d68(frame.slot_8c);
          node_ptr = (void *) GT_LOAD_P(LocalView_g3_missing_00032844_ptr, frame.slot_5c);
          if (temp_ptr != 0)
          {
            if (GT_LOAD_P(LocalView_g3_missing_00032844_ptr, frame.slot_5c) == 0)
            {
              FUN_00257b7c(gen_str_00497798);
              owner_ptr = GT_LOAD_P(void, gen_ptr_00000000);
            }
            else
            {
              owner_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_g3_missing_00032844_ptr, frame.slot_5c)->voidptr_0);
            }
            result = GT_LOAD_FN(Vcall_00032844_1, owner_ptr->ptr_3c)(node_ptr);
            record_ptr->u8_46 = result;
          }
          temp_ptr = (void *) ((__INTPTR_TYPE__) frame.slot_60);
          if (frame.slot_60 == 0)
          {
            FUN_00257b7c(gen_str_00497798);
          }
          FUN_3e18_00265b3c(frame.slot_90, gen_str_004979b0);
          temp_ptr = (void *) FUN_e1a3_002734b0(temp_ptr, &frame.slot_5c, frame.slot_90);
          FUN_00265d68(frame.slot_90);
          node_ptr = (void *) GT_LOAD_P(LocalView_g3_missing_00032844_ptr, frame.slot_5c);
          if (temp_ptr != 0)
          {
            if (GT_LOAD_P(LocalView_g3_missing_00032844_ptr, frame.slot_5c) == 0)
            {
              FUN_00257b7c(gen_str_00497798);
              owner_ptr = GT_LOAD_P(void, gen_ptr_00000000);
            }
            else
            {
              owner_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_g3_missing_00032844_ptr, frame.slot_5c)->voidptr_0);
            }
            result = GT_LOAD_FN(Vcall_00032844_1, owner_ptr->ptr_3c)(node_ptr);
            record_ptr->u8_47 = result;
          }
          temp_ptr = (void *) ((__INTPTR_TYPE__) frame.slot_60);
          if (frame.slot_60 == 0)
          {
            FUN_00257b7c(gen_str_00497798);
          }
          FUN_3e18_00265b3c(frame.slot_94, gen_str_004979bc);
          temp_ptr = (void *) FUN_e1a3_002734b0(temp_ptr, &frame.slot_5c, frame.slot_94);
          FUN_00265d68(frame.slot_94);
          node_ptr = (void *) GT_LOAD_P(LocalView_g3_missing_00032844_ptr, frame.slot_5c);
          if (temp_ptr != 0)
          {
            if (GT_LOAD_P(LocalView_g3_missing_00032844_ptr, frame.slot_5c) == 0)
            {
              FUN_00257b7c(gen_str_00497798);
              owner_ptr = GT_LOAD_P(void, gen_ptr_00000000);
            }
            else
            {
              owner_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_g3_missing_00032844_ptr, frame.slot_5c)->voidptr_0);
            }
            result = GT_LOAD_FN(Vcall_00032844_1, owner_ptr->ptr_3c)(node_ptr);
            record_ptr->u8_48 = result;
          }
          temp_ptr = (void *) ((__INTPTR_TYPE__) frame.slot_60);
          if (frame.slot_60 == 0)
          {
            FUN_00257b7c(gen_str_00497798);
          }
          FUN_3e18_00265b3c(frame.slot_98, gen_str_004979c4);
          temp_ptr = (void *) FUN_e1a3_002734b0(temp_ptr, &frame.slot_5c, frame.slot_98);
          FUN_00265d68(frame.slot_98);
          node_ptr = (void *) GT_LOAD_P(LocalView_g3_missing_00032844_ptr, frame.slot_5c);
          if (temp_ptr != 0)
          {
            if (GT_LOAD_P(LocalView_g3_missing_00032844_ptr, frame.slot_5c) == 0)
            {
              FUN_00257b7c(gen_str_00497798);
              owner_ptr = GT_LOAD_P(void, gen_ptr_00000000);
            }
            else
            {
              owner_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_g3_missing_00032844_ptr, frame.slot_5c)->voidptr_0);
            }
            result = GT_LOAD_FN(Vcall_00032844_1, owner_ptr->ptr_3c)(node_ptr);
            record_ptr->u8_49 = result;
          }
          temp_ptr = (void *) ((__INTPTR_TYPE__) frame.slot_60);
          if (frame.slot_60 == 0)
          {
            FUN_00257b7c(gen_str_00497798);
          }
          FUN_3e18_00265b3c(frame.slot_9c, gen_str_004979cc);
          temp_ptr = (void *) FUN_e1a3_002734b0(temp_ptr, &frame.slot_5c, frame.slot_9c);
          FUN_00265d68(frame.slot_9c);
          if (temp_ptr != 0)
          {
            FUN_6c6e_00294674(&frame.slot_58, &frame.slot_5c);
            object_ptr = (void *) GT_LOAD_P(LocalView_g3_missing_00032844_tmp2, frame.slot_58);
            if (GT_LOAD_P(LocalView_g3_missing_00032844_tmp2, frame.slot_58) == 0)
            {
              FUN_00257b7c(gen_str_004977f0);
            }
            offset = 0;
            record_ptr->u8_44 = ((s8) ((object_ptr->s32_18 - object_ptr->s32_14) >> 2)) + (-1);
            while (1)
            {
              object_ptr = (void *) GT_LOAD_P(LocalView_g3_missing_00032844_tmp2, frame.slot_58);
              if (GT_LOAD_P(LocalView_g3_missing_00032844_tmp2, frame.slot_58) == 0)
              {
                FUN_00257b7c(gen_str_004977f0);
              }
              if (((object_ptr->s32_18 - object_ptr->s32_14) >> 2) <= offset)
                break;
              FUN_00294674(&frame.slot_54, (offset * 4) + GT_LOAD_P(LocalView_g3_missing_00032844_tmp2, frame.slot_58)->s32_14);
              node_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_g3_missing_NestedView_00032844_5, GT_LOAD_P(LocalView_g3_missing_00032844_ptr, frame.slot_54)->ptr_14)->voidptr_0);
              if (node_ptr == 0)
              {
                FUN_00257b7c(gen_str_00497798);
              }
              call_result = gt_fpu_bits(GT_LOAD_FN(Vcall_00032844_2_f, GT_LOAD_P(Vtable_00032844_ptr, node_ptr->ptr_0)->ptr_54)(node_ptr));
              node_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_g3_missing_NestedView_00032844_5, GT_LOAD_P(LocalView_g3_missing_00032844_ptr, frame.slot_54)->ptr_14)->voidptr_4);
              if (node_ptr == 0)
              {
                FUN_00257b7c(gen_str_00497798);
              }
              out_value = gt_fpu_bits(GT_LOAD_FN(Vcall_00032844_2_f, GT_LOAD_P(Vtable_00032844_ptr, node_ptr->ptr_0)->ptr_54)(node_ptr));
              temp_ptr = (void *) ((__INTPTR_TYPE__) (offset * 0x10));
              *((u32 *) (((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) temp_ptr) + (u32) (__UINTPTR_TYPE__) (GT_LOAD_P(void, record_ptr->voidptr_40)))))) = call_result;
              offset = offset + 1;
              *((u32 *) ((__INTPTR_TYPE__) (((u32) (((u32) ((__UINTPTR_TYPE__) temp_ptr)) + ((u32) ((__UINTPTR_TYPE__) GT_LOAD_P(void, record_ptr->voidptr_40))))) + 4))) = out_value;
              FUN_002579ec(&frame.slot_54);
            }

            FUN_002579ec(&frame.slot_58);
          }
          FUN_0010c864(record_ptr);
          FUN_002579ec(&frame.slot_5c);
          FUN_4202_002579ec(&frame.slot_60);
          item_ptr = ((void *) item_ptr) + 1;
          record_ptr = ((void *) record_ptr) + 0x4c;
        }
        while (GT_LOAD_P(void, frame.slot_50) != item_ptr);
      }
      FUN_002579ec(&frame.slot_64);
      FUN_002579ec(&frame.slot_68);
      FUN_002579ec(&frame.slot_6c);
    }
  }
  return;
}
