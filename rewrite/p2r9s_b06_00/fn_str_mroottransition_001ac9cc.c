/* GT PSP EBOOT 0x001ac9cc - leaf helper */
#include "p2r9s_b06_00.h"
void fn_str_mroottransition_001ac9cc(Arg1Object_b87568 *object2, float fvalue)
{
  Frame_001ac9cc frame;
  s8 state;
  u8 word;
  LocalView_p2r9s_b06_00_001ac9cc_tmp *object_ptr;
  void *aux_ptr;
  void *temp_ptr;
  LocalView_p2r9s_b06_00_001ac9cc_ptr *item_ptr;
  LocalView_p2r9s_b06_00_001ac9cc_ptr2 *node_ptr;
  LocalView_p2r9s_b06_00_001ac9cc_tmp4 *record_ptr;
  s32 *call_ptr;
  void *data_ptr;
  void *work_ptr;
  item_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b06_00_001ac9cc_ptr, object2->ptr_b0);
  object2->s32_110 = gt_fpu_bits(fvalue);
  object2->s32_b4 = 0;
  item_ptr->u32_0 = 0;
  item_ptr->u32_4 = 0;
  item_ptr->u32_8 = gt_fpu_bits(gen_data_004da764);
  temp_ptr = GT_LOAD_P(void, gen_ptr_004da760);
  item_ptr->u32_10 = 0x3f800000;
  GT_STORE_P(item_ptr->ptr_c , (void *) temp_ptr);
  item_ptr->u32_30 = 0x3f800000;
  item_ptr->u32_1c = 0;
  item_ptr->u32_28 = 0;
  item_ptr->u32_14 = 0;
  item_ptr->u32_20 = 0x3f800000;
  item_ptr->u32_2c = 0;
  item_ptr->u32_18 = 0;
  item_ptr->u32_24 = 0;
  item_ptr->u32_34 = 0x3f800000;
  if (((((s8) object2->s32_fc) != '\0') && (((s8) object2->s32_f8) == '\0')) && (((u8) object2->s8_f9) == '\0'))
  {
    if (GT_LOAD_P(LocalView_p2r9s_b06_00_001ac9cc_tmp, object2->ptr_4c) == 0)
    {
      GT_STORE_P(object2->ptr_4c , 0);
    }
    else
    {
      FUN_00257930(GT_LOAD_P(void, object2->ptr_4c));
      GT_STORE_P(object2->ptr_4c , 0);
    }
  }
  FUN_001a6658(&frame.slot_30, object2);
  if (frame.slot_30 == 0)
  {
    FUN_00257b7c(gen_str_004a10ac);
  }
  object_ptr = (void *) FUN_001a317c(frame.slot_30);
  FUN_002579ec(&frame.slot_30);
  call_ptr = (void *) GT_LOAD_P(void, object2->voidptr_28);
  for (node_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b06_00_001ac9cc_ptr2, object2->ptr_24); ((void *) node_ptr) != call_ptr; node_ptr = ((void *) node_ptr) + 4)
  {
    if (object_ptr == 0)
    {
      record_ptr = (void *) GT_LOAD_P(void, node_ptr->voidptr_0);
    }
    else
    {
      record_ptr = (void *) GT_LOAD_P(void, node_ptr->voidptr_0);
      if (object_ptr->s32_134 < record_ptr->s32_134)
        goto label_1;
    }
    FUN_001a49a0(object2, record_ptr);
  }

  word = 0;
  if (object_ptr != 0)
  {
    label_1:
    if (((void *) node_ptr) != call_ptr)
    {
      FUN_001a8200(object2);
      word = 1;
    }
    else
    {
      word = 0;
    }

  }
  for (; ((void *) call_ptr) != node_ptr; node_ptr = ((void *) node_ptr) + 4)
  {
    FUN_70d5_001a49a0(object2, node_ptr->s32_0);
  }

  object_ptr = (void *) FUN_001a70c8(object2);
  if (object_ptr != 0)
  {
    record_ptr = (void *) FUN_001b94dc(object_ptr);
    aux_ptr = (void *) FUN_001a6c8c(object2);
    if (record_ptr == aux_ptr)
    {
      object_ptr->u32_e0 = object_ptr->u32_e0 | 0x4000;
      FUN_00165f64(object_ptr, 0);
      temp_ptr = (void *) FUN_001a4a68(object2);
      FUN_001a92f8(object2, temp_ptr);
      FUN_001a49a0(object2, object_ptr);
      FUN_001a4eb0(object2);
      FUN_00166254(object_ptr, 0);
      object_ptr->u32_e0 = object_ptr->u32_e0 & 0xffffbfff;
    }
  }
  work_ptr = (void *) FUN_001a64e8(object2);
  if (work_ptr == 0)
  {
    if (((s8) object2->s32_f8) == '\0')
    {
      if (((u8) object2->s8_f9) == '\0')
      {
        object2->u8_fd = 1;
        object_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b06_00_001ac9cc_tmp, object2->ptr_c0);
      }
      else
      {
        object_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b06_00_001ac9cc_tmp, object2->ptr_c0);
      }
    }
    else
    {
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b06_00_001ac9cc_tmp, object2->ptr_c0);
    }
  }
  else
  {
    temp_ptr = (void *) FUN_001a64e8(object2);
    FUN_001a6d34(object2, temp_ptr);
    if (object2->s8_fd == '\0')
    {
      object_ptr = (void *) FUN_001a648c(object2);
      record_ptr = (void *) FUN_001a7068(object2);
      if (((void *) object_ptr) == record_ptr)
      {
        FUN_003304e0(gen_arru8_004f0a2c);
        object2->s32_78 = 0;
        object2->s32_7c = object2->s32_e4;
        object2->s32_84 = 0;
        object2->s32_88 = object2->s32_e8;
        object2->s32_74 = 0;
        object2->s32_94 = object2->s32_ec;
        object2->s32_90 = 0;
        object2->s32_80 = 0;
        object2->u8_fd = 1;
        object2->s32_8c = 0;
        FUN_0033057c(gen_arru8_004f0a2c);
        object_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b06_00_001ac9cc_tmp, object2->ptr_c0);
      }
      else
      {
        object_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b06_00_001ac9cc_tmp, object2->ptr_c0);
      }
    }
    else
    {
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b06_00_001ac9cc_tmp, object2->ptr_c0);
    }
  }
  if (object_ptr == 0)
  {
    object_ptr = (void *) GT_LOAD_P(Vtable_001ac9cc_object2, object2->ptr_0);
  }
  else
    if (((s8) object2->s32_fc) == '\0')
  {
    object_ptr = (void *) GT_LOAD_P(Vtable_001ac9cc_object2, object2->ptr_0);
  }
  else
    if (object2->s8_fd == '\0')
  {
    object_ptr = (void *) GT_LOAD_P(Vtable_001ac9cc_object2, object2->ptr_0);
  }
  else
  {
    work_ptr = (void *) FUN_001a6c8c(object2);
    if (work_ptr != 0)
    {
      if ((object2->s8_6d == '\0') && (object2->s8_fb != '\0'))
      {
        FUN_001dbac0(GT_LOAD_P(LocalView_p2r9s_b06_00_001ac9cc_tmp, object2->ptr_c0), frame.slot_28, &frame.slot_2c);
        record_ptr = (LocalView_p2r9s_b06_00_001ac9cc_tmp4 *) (((u8 *) GT_LOAD_P(void, object2->voidptr_f0)) - frame.slot_28[0]);
        work_ptr = gt_ptr_from_u32(gt_u32_from_ptr(GT_LOAD_P(void, object2->voidptr_f4)) - (u32) ((s32) ((__INTPTR_TYPE__) GT_LOAD_P(void, frame.slot_2c))));
        if ((object2->s32_f0 == frame.slot_28[0]) && (GT_LOAD_P(void, object2->voidptr_f4) == GT_LOAD_P(void, frame.slot_2c)))
        {
          object2->u8_fb = 0;
        }
        else
        {
          if (((s32) ((__UINTPTR_TYPE__) record_ptr)) < 0)
          {
            frame.slot_28[0] = frame.slot_28[0] + (-1);
          }
          else
            if (record_ptr != 0)
          {
            frame.slot_28[0] = frame.slot_28[0] + 1;
          }
          if (((s32) ((__UINTPTR_TYPE__) work_ptr)) < 0)
          {
            GT_STORE_P(frame.slot_2c , (void *) (GT_LOAD_P(void, frame.slot_2c) + (-1)));
          }
          else
            if (work_ptr != 0)
          {
            GT_STORE_P(frame.slot_2c , (void *) (GT_LOAD_P(void, frame.slot_2c) + 1));
          }
          FUN_001dc270(GT_LOAD_P(LocalView_p2r9s_b06_00_001ac9cc_tmp, object2->ptr_c0), (u32) frame.slot_28[0], gt_u32_from_ptr(GT_LOAD_P(void, frame.slot_2c)));
        }
      }
      object_ptr = (void *) FUN_001a65a0(object2);
      if (object_ptr == 0)
      {
        GT_LOAD_P(LocalView_p2r9s_b06_00_001ac9cc_tmp, object2->ptr_c0)->u32_e0 = GT_LOAD_P(LocalView_p2r9s_b06_00_001ac9cc_tmp, object2->ptr_c0)->u32_e0 & 0xfffffff0;
      }
      else
      {
        GT_LOAD_P(LocalView_p2r9s_b06_00_001ac9cc_tmp, object2->ptr_c0)->u32_e0 = (GT_LOAD_P(LocalView_p2r9s_b06_00_001ac9cc_tmp, object2->ptr_c0)->u32_e0 & 0xfffffff0) | (object_ptr->u32_e0 & 0xf);
      }
      FUN_0016455c(0.0f, GT_LOAD_P(LocalView_p2r9s_b06_00_001ac9cc_tmp, object2->ptr_c0));
      FUN_00163510(gt_fpu_from_bits(object2->s32_94), GT_LOAD_P(LocalView_p2r9s_b06_00_001ac9cc_tmp, object2->ptr_c0));
      FUN_001679cc(GenBitsF32((u32) 0xbf000000), GT_LOAD_P(LocalView_p2r9s_b06_00_001ac9cc_tmp, object2->ptr_c0));
      FUN_003304e0(gen_arru8_004f0a2c);
      GT_STORE_P(frame.slot_2c , (void *) GT_LOAD_P(void, object2->voidptr_88));
      frame.slot_28[0] = object2->s32_7c;
      FUN_00165d2c(GT_LOAD_P(LocalView_p2r9s_b06_00_001ac9cc_tmp, object2->ptr_c0), frame.slot_28, &frame.slot_2c, 0, 0);
      FUN_0033057c(gen_arru8_004f0a2c);
      FUN_001a4978(object2, GT_LOAD_P(LocalView_p2r9s_b06_00_001ac9cc_tmp, object2->ptr_c0));
      FUN_001a49a0(object2, GT_LOAD_P(LocalView_p2r9s_b06_00_001ac9cc_tmp, object2->ptr_c0));
    }
    object_ptr = (void *) GT_LOAD_P(Vtable_001ac9cc_object2, object2->ptr_0);
  }
  GT_LOAD_FN(Vcall_001ac9cc_1, GT_LOAD_P(Vtable_001ac9cc_object2, object2->ptr_0)->ptr_180)(object2);
  if (word)
  {
    state = (s8) object2->s32_fc;
  }
  else
  {
    FUN_001a8200(object2);
    state = (s8) object2->s32_fc;
  }
  if (((state != '\0') && (((s8) object2->s32_f8) == '\0')) && (((u8) object2->s8_f9) == '\0'))
  {
    if ((GT_LOAD_P(LocalView_p2r9s_b06_00_001ac9cc_tmp, object2->ptr_4c) == 0) || (GT_LOAD_P(LocalView_p2r9s_b06_00_001ac9cc_tmp, object2->ptr_4c)->s32_4 == 0))
    {
      object_ptr = 0;
    }
    else
    {
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b06_00_001ac9cc_tmp, object2->ptr_4c);
    }
    FUN_001ac8e4(object2, object_ptr);
  }
  return;
}
