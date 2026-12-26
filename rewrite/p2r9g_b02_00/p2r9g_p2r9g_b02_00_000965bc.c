/* GT PSP EBOOT 0x000965bc - leaf helper */
#include "p2r9g_b02_00.h"
void p2r9g_p2r9g_b02_00_000965bc(Arg0Object_daf665 *value, Arg1Object_9fcb31 *object2)
{
  Frame_000965bc frame;
  s32 state;
  LocalView_p2r9g_b02_00_000965bc_tmp2 *object_ptr;
  void *aux_ptr;
  s32 status;
  LocalView_p2r9g_b02_00_000965bc_fval2 *item_ptr;
  LocalView_p2r9g_b02_00_000965bc_fval2 *node_ptr;
  LocalView_p2r9g_b02_00_000965bc_ptr *record_ptr;
  LocalView_p2r9g_b02_00_000965bc_fval2 *owner_ptr;
  s32 *temp_ptr;
  s32 offset;
  LocalView_p2r9g_b02_00_000965bc_ptr3 *target_ptr;
  float value_f;
  float scale_f;
  float ratio_f;
  float factor_f;
  float weight_f;
  float delta_f;
  float time_f;
  float rate_f;
  u64 pair;
  GT_STORE_P(value->ptr_b04 , (void *) object2);
  GT_LOAD_FN(Vcall_000965bc_1, GT_LOAD_P(Vtable_000965bc_object2, object2->ptr_0)->ptr_10)(object2, &frame.slot_88);
  GT_LOAD_FN(Vcall_000965bc_1, GT_LOAD_P(Vtable_000965bc_object2, object2->ptr_0)->ptr_14)(object2, frame.slot_64);
  FUN_00347114(gt_fpu_from_bits(frame.slot_88), gt_fpu_from_bits(frame.slot_84), gt_fpu_from_bits(frame.slot_80), frame.slot_64, ((void *) value) + 0x460);
  value->u8_b08 = 0;
  state = GT_LOAD_FN(Vcall_000965bc_2, GT_LOAD_P(Vtable_000965bc_object2, object2->ptr_0)->ptr_100)(object2);
  if (GT_LOAD_P(LocalView_p2r9g_b02_00_000965bc_tmp2, value->ptr_20) != 0)
  {
    object_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b02_00_000965bc_tmp2, value->ptr_20)->voidptr_8);
    if (object_ptr == 0)
    {
      object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b02_00_000965bc_tmp2, value->ptr_30);
      goto label_1;
    }
    FUN_002f4ff0(GT_LOAD_P(u32, object_ptr->ptr_68), state);
  }
  object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b02_00_000965bc_tmp2, value->ptr_30);
  label_1:
  if ((object_ptr != 0) && ((object_ptr = (void *) FUN_fix706bc5_002f523c(GT_LOAD_P(LocalView_p2r9g_b02_00_000965bc_tmp2, value->ptr_30)), ((s32) (__INTPTR_TYPE__) state) < ((s32) (__INTPTR_TYPE__) object_ptr))))
  {
    aux_ptr = 0;
    if (GT_LOAD_P(LocalView_p2r9g_b02_00_000965bc_tmp2, value->ptr_30) != 0)
    {
      aux_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b02_00_000965bc_tmp2, value->ptr_30)->voidptr_68);
    }
    FUN_002f4ff0(aux_ptr, state);
  }

  if (GT_LOAD_P(LocalView_p2r9g_b02_00_NestedView_000965bc_2, value->ptr_68) == 0)
  {
    state = GT_LOAD_P(Vtable_000965bc_object2, object2->ptr_0);
  }
  else
  {
    object_ptr = (void *) FUN_fix706bc5_002f523c(GT_LOAD_P(LocalView_p2r9g_b02_00_NestedView_000965bc_2, value->ptr_68));
    if (((s32) (__INTPTR_TYPE__) state) < ((s32) (__INTPTR_TYPE__) object_ptr))
    {
      aux_ptr = 0;
      if (GT_LOAD_P(LocalView_p2r9g_b02_00_NestedView_000965bc_2, value->ptr_68) != 0)
      {
        aux_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b02_00_NestedView_000965bc_2, value->ptr_68)->voidptr_68);
      }
      FUN_002f4ff0(aux_ptr, state);
      state = GT_LOAD_P(Vtable_000965bc_object2, object2->ptr_0);
    }
    else
    {
      state = GT_LOAD_P(Vtable_000965bc_object2, object2->ptr_0);
    }
  }
  target_ptr = (void *) (&value->s32_8e0);
  frame.slot_a4 = GT_LOAD_FN(Vcall_000965bc_3, GT_LOAD_P(Vtable_000965bc_object2, object2->ptr_0)->ptr_f4)(object2);
  frame.slot_a8 = (value->s32_8e4 - value->s32_8e0) >> 5;
  temp_ptr = &frame.slot_a8;
  if (frame.slot_a4 <= frame.slot_a8)
  {
    temp_ptr = &frame.slot_a4;
  }
  state = *temp_ptr;
  if (state != 0)
  {
    GT_STORE_P(frame.slot_b0 , (void *) frame.slot_64);
    aux_ptr = (void *) FUN_003a81d0(&frame.slot_b0);
    GT_STORE_P(frame.slot_ac , (void *) FUN_003a8230(aux_ptr));
    frame.slot_54 = GenNegF(GT_LOAD_P(LocalView_p2r9g_b02_00_NestedView_000965bc_4, frame.slot_ac)->f32_0);
    frame.slot_50 = GenNegF(GT_LOAD_P(LocalView_p2r9g_b02_00_NestedView_000965bc_4, frame.slot_ac)->f32_4);
    frame.slot_4c = GenNegF(GT_LOAD_P(LocalView_p2r9g_b02_00_NestedView_000965bc_4, frame.slot_ac)->f32_8);
    frame.slot_48 = GT_LOAD_P(LocalView_p2r9g_b02_00_NestedView_000965bc_4, frame.slot_ac)->f32_c;
    frame.slot_7c = frame.slot_88;
    frame.slot_74 = frame.slot_80;
    frame.slot_78 = frame.slot_84;
    if (0 < state)
    {
      offset = 0;
      object_ptr = (void *) GT_LOAD_P(void, target_ptr->voidptr_0);
      while (1)
      {
        object_ptr = ((void *) object_ptr) + (offset * 0x20);
        status = GT_LOAD_FN(Vcall_000965bc_4, GT_LOAD_P(Vtable_000965bc_object2, object2->ptr_0)->ptr_f8)(object2, offset, object_ptr, ((void *) object_ptr) + 0x10);
        offset = offset + 1;
        object_ptr->s8_1c = (s8) status;
        if (status != 0)
        {
          item_ptr = (void *) FUN_003a81d8(object_ptr);
          aux_ptr = (void *) FUN_003a81e0(((void *) object_ptr) + 0x10);
          /* pairs of pointers, the second in the upper half */
          frame.slot_98 = FUN_003a8270(aux_ptr, &frame.slot_7c);
          pair = FUN_003a825c(&frame.slot_54, &frame.slot_98);
          record_ptr = gt_ptr_from_u32((u32) (pair >> 32));
          FUN_003a8428(frame.slot_70, GT_LOAD_P(void, record_ptr->voidptr_0), GT_LOAD_P(void, record_ptr->voidptr_4));
          FUN_003a8284(aux_ptr, (u32) pair, frame.slot_70);
          pair = FUN_003a8248(&frame.slot_54, item_ptr);
          owner_ptr = gt_ptr_from_u32((u32) (pair >> 32));
          node_ptr = gt_ptr_from_u32((u32) pair);
          time_f = node_ptr->f32_c;
          factor_f = owner_ptr->f32_c;
          scale_f = node_ptr->f32_0;
          value_f = node_ptr->f32_4;
          ratio_f = node_ptr->f32_8;
          delta_f = owner_ptr->f32_0;
          weight_f = owner_ptr->f32_4;
          rate_f = owner_ptr->f32_8;
          item_ptr->f32_0 = GenAddF(GenAddF(GenSubF(GenMulF(value_f, rate_f), GenMulF(ratio_f, weight_f)), GenMulF(scale_f, factor_f)), GenMulF(time_f, delta_f));
          item_ptr->f32_c = GenSubF(GenSubF(GenSubF(GenMulF(time_f, factor_f), GenMulF(scale_f, delta_f)), GenMulF(value_f, weight_f)), GenMulF(ratio_f, rate_f));
          item_ptr->f32_4 = GenAddF(GenAddF(GenSubF(GenMulF(ratio_f, delta_f), GenMulF(scale_f, rate_f)), GenMulF(value_f, factor_f)), GenMulF(time_f, weight_f));
          item_ptr->f32_8 = GenAddF(GenAddF(GenSubF(GenMulF(scale_f, weight_f), GenMulF(value_f, delta_f)), GenMulF(ratio_f, factor_f)), GenMulF(time_f, rate_f));
        }
        if (state == offset)
          break;
        object_ptr = (void *) GT_LOAD_P(void, target_ptr->voidptr_0);
      }

    }
    aux_ptr = 0;
    if (GT_LOAD_P(LocalView_p2r9g_b02_00_000965bc_tmp2, value->ptr_20) != 0)
    {
      aux_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b02_00_000965bc_tmp2, value->ptr_20)->voidptr_8);
    }
    FUN_002f21a4(aux_ptr, target_ptr->s32_0, target_ptr->s32_0, 0, 0);
  }
  return;
}
