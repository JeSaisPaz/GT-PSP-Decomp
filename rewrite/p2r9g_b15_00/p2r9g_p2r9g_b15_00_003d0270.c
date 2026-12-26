/* GT PSP EBOOT 0x003d0270 - leaf helper */
#include "p2r9g_b15_00.h"
void p2r9g_p2r9g_b15_00_003d0270(Arg0Object_83b2ed *value, void *value2)
{
  Frame_003d0270 frame;
  u8 result;
  float value_f;
  LocalView_p2r9g_b15_00_003d0270_ptr *object_ptr;
  void *aux_ptr;
  s32 state;
  void *temp_ptr;
  void *call_ptr;
  LocalView_p2r9g_b15_00_003d0270_ptr2 *item_ptr;
  s32 call_result;
  LocalView_p2r9g_b15_00_003d0270_tmp7 *node_ptr;
  u8 *data_ptr;
  data_ptr = ((void *) value) + 0xc;
  FUN_00105b00(data_ptr, gt_u32_from_ptr(value2));
  value_f = GenBitsF32((u32) FUN_003cedc4(value2, (s32) value->s8_24));
  if (value->s32_20 == 1)
  {
    object_ptr = (void *) FUN_002ee96c(value2);
    FUN_003cf210(object_ptr, GT_LOAD_P(void, object_ptr->voidptr_0), GT_LOAD_P(u32, object_ptr->ptr_4));
    aux_ptr = (void *) FUN_003cee5c(frame.slot_90, value2, 0);
    item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d0270_ptr, value->ptr_4);
    state = FUN_001059a0(data_ptr);
    if (state != 0)
    {
      node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d0270_tmp7, item_ptr->ptr_0);
      if (state == 1)
      {
        call_result = FUN_001059fc(data_ptr, 0);
        value_f = FUN_00102304(aux_ptr, (void *) ((((u8 *) GT_LOAD_P(void, node_ptr->voidptr_30)) + (call_result * 0x30)) + 4));
        FUN_002ed0c4(value_f, object_ptr, value);
      }
      else
      {
        temp_ptr = (void *) FUN_00105a28((s32) gt_u32_from_ptr(data_ptr));
        call_ptr = (void *) FUN_00105a38((s32) gt_u32_from_ptr(data_ptr));
        GT_STORE_P(frame.slot_80 , (void *) object_ptr);
        GT_STORE_P(frame.slot_7c , (void *) value);
        frame.slot_78 = value_f;
        GT_STORE_P(frame.slot_74 , (void *) node_ptr);
        frame.slot_70 = (u32) ((__UINTPTR_TYPE__) aux_ptr);
        FUN_003cf44c(&frame.slot_50, temp_ptr, call_ptr, &frame.slot_80);
        frame.slot_6c = frame.slot_50;
        frame.slot_68 = frame.slot_4c;
        frame.slot_64 = frame.slot_48;
        frame.slot_60 = frame.slot_44;
        frame.slot_5c = frame.slot_40;
      }
    }
    FUN_002ed124(object_ptr);
    result = FUN_002ee9c4(value2);
    FUN_002ed068(object_ptr, value2, result ^ 1);
  }
  else
  {
    object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b15_00_003d0270_ptr, value->ptr_4);
    state = FUN_dd9b_001059a0((s32) gt_u32_from_ptr(data_ptr));
    if (state != 0)
    {
      state = FUN_dd9b_001059a0((s32) gt_u32_from_ptr(data_ptr));
      if (state == 1)
      {
        temp_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_0);
        aux_ptr = (void *) FUN_c4a2_001059fc((s32) gt_u32_from_ptr(data_ptr), 0);
        FUN_002f6170(temp_ptr, aux_ptr, object_ptr, gt_fpu_bits(value_f));
      }
      else
      {
        aux_ptr = (void *) FUN_00105a28((s32) gt_u32_from_ptr(data_ptr));
        temp_ptr = (void *) FUN_00105a38((s32) gt_u32_from_ptr(data_ptr));
        GT_STORE_P(frame.slot_a0 , (void *) object_ptr);
        frame.slot_9c = value_f;
        FUN_002f4904(object_ptr->u32_0, object_ptr);
        FUN_003cef8c(frame.slot_98, aux_ptr, temp_ptr, &frame.slot_a0);
        FUN_002f4434(gt_ptr_from_u32(GT_LOAD_P(LocalView_p2r9g_b15_00_NestedView_003d0270_1, frame.slot_98[0])->u32_0));
        FUN_002f4434(gt_ptr_from_u32(GT_LOAD_P(LocalView_p2r9g_b15_00_003d0270_ptr, frame.slot_a0)->u32_0));
      }
    }
  }
  return;
}
