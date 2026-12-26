/* GT PSP EBOOT 0x0013d06c - leaf helper */
#include "p2r9g_b04_00.h"
#include "../include/gt_fpu.h"
u32 p2r9g_p2r9g_b04_00_0013d06c(float fvalue, float fvalue2, float value3_f, float value4_f, Arg4Object_ccb4da *object5, u32 value6, u32 value7, u32 value8, s32 value9)
{
  u32 value3 = gt_fpu_bits(value3_f);
  u32 value4 = gt_fpu_bits(value4_f);
  Frame_0013d06c frame;
  u8 result;
  LocalView_p2r9g_b04_00_0013d06c_fval *object_ptr;
  LocalView_p2r9g_b04_00_0013d06c_fval2 *item_ptr;
  void *aux_ptr;
  LocalView_p2r9g_b04_00_0013d06c_ptr *node_ptr;
  LocalView_p2r9g_b04_00_0013d06c_ptr2 *record_ptr;
  LocalView_p2r9g_b04_00_0013d06c_fval3 *owner_ptr;
  LocalView_p2r9g_b04_00_0013d06c_tmp2 *target_ptr;
  s8 offset;
  s8 delta;
  LocalView_p2r9g_b04_00_0013d06c_tmp3 *slot_ptr;
  float value_f;
  float scale_f;
  float ratio_f;
  float factor_f;
  float weight_f;
  s32 call_result;
  (void) value6;
  slot_ptr = (void *) GT_LOAD_P(void, object5->voidptr_0);
  record_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b04_00_0013d06c_ptr2, object5->ptr_8);
  owner_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b04_00_0013d06c_fval3, object5->ptr_c);
  FUN_001505bc(&frame.slot_a8);
  if (value9 == 2)
  {
    weight_f = owner_ptr->f32_0;
  }
  else
  {
    if (value9 != 1)
      goto label_1;
    weight_f = GenNegF(owner_ptr->f32_70);
  }
  FUN_003458ac(gt_fpu_from_bits(value4), &frame.slot_b0, &frame.slot_ac);
  fvalue = GenAddF(fvalue, GenMulF(weight_f, frame.slot_b0));
  fvalue2 = GenSubF(fvalue2, GenMulF(weight_f, frame.slot_ac));
  label_1:
  frame.slot_a0 = GenNegF(fvalue2);

  node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b04_00_0013d06c_ptr, slot_ptr->ptr_14);
  frame.slot_a8 = fvalue;
  frame.slot_a4 = value3;
  frame.slot_78 = value7;
  frame.slot_74 = value8;
  if (node_ptr != 0)
  {
    GT_LOAD_FN(Vcall_0013d06c_1, GT_LOAD_P(Vtable_0013d06c_ptr, node_ptr->ptr_0)->ptr_8)(node_ptr, &frame.slot_a8);
  }
  GT_STORE_P(frame.slot_70 , (void *) (&record_ptr->f32_6fc));
  record_ptr->f32_10 = fvalue;
  target_ptr = 0;
  delta = '\0';
  GT_STORE_P(frame.slot_5c , (void *) (((void *) record_ptr) + 0x1c));
  offset = '\0';
  GT_STORE_P(frame.slot_64 , (void *) (((void *) record_ptr) + 0x34));
  record_ptr->u32_690 = gt_fpu_bits(GenBitsF32((u32) frame.slot_78));
  GT_STORE_P(frame.slot_60 , (void *) (((void *) record_ptr) + 0x28));
  record_ptr->u32_694 = gt_fpu_bits(GenBitsF32((u32) frame.slot_74));
  GT_STORE_P(frame.slot_68 , (void *) (&record_ptr->u32_700));
  GT_STORE_P(frame.slot_6c , (void *) (&record_ptr->u32_704));
  record_ptr->f32_14 = fvalue2;
  weight_f = owner_ptr->f32_5c;
  record_ptr->u32_704 = value4;
  record_ptr->f32_6fc = GenBitsF32((u32) 0);
  record_ptr->f32_18 = GenAddF(frame.slot_9c, weight_f);
  record_ptr->u32_700 = 0;
  FUN_001383e4(GT_LOAD_P(u8, frame.slot_5c), GT_LOAD_P(u8, frame.slot_60), GT_LOAD_P(u8, frame.slot_64), GT_LOAD_P(u8, frame.slot_70), GT_LOAD_P(u8, frame.slot_68), GT_LOAD_P(u8, frame.slot_6c));
  FUN_00150870(object5);
  do
  {
    object_ptr = (void *) FUN_00151300(object5, target_ptr);
    item_ptr = (void *) FUN_00138780(object5, target_ptr);
    ratio_f = object_ptr->f32_4;
    weight_f = record_ptr->f32_14;
    value_f = record_ptr->f32_10;
    factor_f = object_ptr->f32_0;
    item_ptr->f32_4 = GenAddF(record_ptr->f32_18, object_ptr->f32_8);
    item_ptr->f32_0 = GenAddF(value_f, factor_f);
    item_ptr->f32_8 = GenNegF(GenAddF(weight_f, ratio_f));
    weight_f = record_ptr->f32_694;
    item_ptr->f32_30 = record_ptr->f32_690;
    item_ptr->f32_34 = weight_f;
    node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b04_00_0013d06c_ptr, slot_ptr->ptr_14);
    if (node_ptr != 0)
    {
      GT_LOAD_FN(Vcall_0013d06c_1, GT_LOAD_P(Vtable_0013d06c_ptr, node_ptr->ptr_0)->ptr_8)(node_ptr, item_ptr);
    }
    object_ptr->f32_d0 = 1.0f;
    if (item_ptr->s8_2c == '\0')
    {
      object_ptr->f32_bc = item_ptr->f32_c;
      result = FUN_00150618(item_ptr);
      object_ptr->u8_e9 = result;
      object_ptr->u8_ea = item_ptr->u8_2e;
      object_ptr->u8_eb = item_ptr->u8_2f;
      offset = offset + (item_ptr->u8_2f & 1);
      aux_ptr = (void *) FUN_00150670(item_ptr);
      if (aux_ptr == 0)
      {
        object_ptr->u8_ed = 0;
      }
      else
      {
        delta = delta + '\x01';
        object_ptr->u8_ed = 1;
      }
      aux_ptr = (void *) FUN_00150688(item_ptr, object_ptr->u8_e9);
      if (aux_ptr == 0)
      {
        object_ptr->u8_ec = 1;
      }
      else
      {
        object_ptr->u8_ec = 0;
      }
    }
    else
    {
      object_ptr->u8_ed = 0;
      object_ptr->u8_e9 = 0;
      object_ptr->f32_bc = GenAddF(frame.slot_9c, object_ptr->f32_8);
      object_ptr->u8_ea = 0;
      object_ptr->u8_eb = 0;
      object_ptr->u8_ec = 0;
    }
    target_ptr = (LocalView_p2r9g_b04_00_0013d06c_tmp2 *) (((u8 *) target_ptr) + 1);
  }
  while (target_ptr != ((void *) ((__INTPTR_TYPE__) 4)));
  record_ptr->u8_69d = delta;
  record_ptr->u8_c = record_ptr->u8_c & 0xef;
  record_ptr->u8_69e = offset;
  call_result = 0;
  do
  {
    target_ptr = (void *) FUN_f2d4_00151300(object5, call_result);
    aux_ptr = (void *) ((__INTPTR_TYPE__) (call_result >> 1));
    weight_f = GenBitsF32((u32) ((u32 *) owner_ptr)[(__UINTPTR_TYPE__) ((void *) (((u8 *) aux_ptr) + 0x4f4))]);
    value_f = GenBitsF32((u32) ((u32 *) owner_ptr)[(((s32) ((__INTPTR_TYPE__) aux_ptr)) * 0x1d) + 0xe9]);
    target_ptr->u8_10c = 0;
    value_f = GenAddF(GenMulF(weight_f, 0.5f), value_f);
    target_ptr->f32_58 = value_f;
    target_ptr->f32_54 = value_f;
    target_ptr->f32_cc = GenBitsF32((u32) ((u32 *) owner_ptr)[(((s32) ((__INTPTR_TYPE__) aux_ptr)) * 0x1d) + 0xdc]);
    scale_f = FUN_0014a9b4(owner_ptr, call_result, 0.0f);
    target_ptr->f32_10 = scale_f;
    target_ptr->f32_14 = GenBitsF32((u32) 0);
    target_ptr->u32_18 = 0;
    aux_ptr = (void *) FUN_0014a714();
    if (aux_ptr == ((void *) ((__INTPTR_TYPE__) 2)))
    {
      target_ptr->u32_18 = 0;
      target_ptr->f32_14 = target_ptr->f32_10;
    }
    scale_f = FUN_001390f4(0, 0, owner_ptr, call_result);
    target_ptr->f32_1c = scale_f;
    aux_ptr = (LocalView_p2r9g_b04_00_0013d06c_tmp3 *) ((__INTPTR_TYPE__) (((u32) call_result) + 1));
    scale_f = FUN_00139064(0.0f, 0.0f, owner_ptr, call_result);
    target_ptr->f32_c = scale_f;
    call_result = (s32) (__INTPTR_TYPE__) aux_ptr;
  }
  while (aux_ptr != ((void *) ((__INTPTR_TYPE__) 4)));
  FUN_00141f6c(object5, 1);
  value_f = record_ptr->f32_708;
  record_ptr->f32_6fc = value_f;
  record_ptr->u32_700 = record_ptr->u32_70c;
  weight_f = (float) FUN_00346430(GenSubF(owner_ptr->f32_60, owner_ptr->f32_64), owner_ptr->f32_18);
  record_ptr->f32_6fc = GenAddF(value_f, weight_f);
  FUN_001383e4(GT_LOAD_P(u8, frame.slot_5c), GT_LOAD_P(u8, frame.slot_60), GT_LOAD_P(u8, frame.slot_64), GT_LOAD_P(u8, frame.slot_70), GT_LOAD_P(u8, frame.slot_68), GT_LOAD_P(u8, frame.slot_6c));
  record_ptr->f32_18 = GenAddF(record_ptr->f32_48, GenDivF(owner_ptr->f32_5c, record_ptr->f32_3c));
  FUN_00150870(object5);
  record_ptr->u32_770 = record_ptr->u32_690;
  record_ptr->u32_774 = record_ptr->u32_694;
  record_ptr->u32_764 = record_ptr->u32_40;
  record_ptr->u32_768 = record_ptr->u32_44;
  record_ptr->u32_76c = record_ptr->u32_48;
  if (record_ptr->u8_3 != '\x04')
  {
    FUN_00156004(object5->s32_0, record_ptr->u8_0);
  }
  return 0;
}
