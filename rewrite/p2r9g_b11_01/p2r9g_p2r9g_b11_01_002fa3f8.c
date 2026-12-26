/* GT PSP EBOOT 0x002fa3f8 - leaf helper */
#include "p2r9g_b11_01.h"
void p2r9g_p2r9g_b11_01_002fa3f8(Arg0Object_12c1f9 *value, Arg1Object_49bf41 *object2, u32 value3)
{
  u64 pair_e0;
  Frame_002fa3f8 frame;
  u32 result;
  Arg1Object_49bf41 *object_ptr;
  LocalView_p2r9g_b11_01_002fa3f8_fval2 *item_ptr;
  float value_f;
  float scale_f;
  float ratio_f;
  LocalView_p2r9g_b11_01_002fa3f8_fval6 *node_ptr;
  LocalView_p2r9g_b11_01_002fa3f8_fval6 *record_ptr;
  float *aux_ptr;
  GT_STORE_P(frame.slot_14c , (void *) FUN_00441ec0(value3));
  frame.slot_b4[3] = GT_LOAD_P(float, frame.slot_14c)[3];
  frame.slot_b4[1] = GT_LOAD_P(float, frame.slot_14c)[1];
  frame.slot_b4[2] = GT_LOAD_P(float, frame.slot_14c)[2];
  frame.slot_b4[0] = GT_LOAD_P(float, frame.slot_14c)[0];
  FUN_004420e4(frame.slot_d8, frame.slot_b4);
  result = FUN_00441d74(value->s32_d8 + 0x30);
  frame.slot_e8 = FUN_00441fa4(frame.slot_d8, result);
  frame.slot_40 = frame.slot_e8;
  frame.slot_150 = FUN_00441f9c(frame.slot_d8);
  pair_e0 = FUN_00441dac(&frame.slot_e8, &frame.slot_150);
  GT_STORE_P(frame.slot_e0 , (LocalView_p2r9g_b11_01_002fa3f8_fval2 *) gt_ptr_from_u32((u32) pair_e0));
  frame.slot_40 = pair_e0;
  object_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b11_01_002fa3f8_fval2, frame.slot_e0)->voidptr_0);
  item_ptr = (LocalView_p2r9g_b11_01_002fa3f8_fval2 *) GT_LOAD_P(void, ((GT_PTR32(void) *) GT_LOAD_P(LocalView_p2r9g_b11_01_002fa3f8_fval2, frame.slot_e0))[1]);
  if ((((void *) frame.slot_b4) == object_ptr) || (((void *) frame.slot_b4) == item_ptr))
  {
    node_ptr = (void *) (&frame.slot_6c);
    frame.slot_6c = GenAddF(GenAddF(GenAddF(GenMulF(object_ptr->f32_0, item_ptr->f32_0), 0.0f), GenMulF(object_ptr->f32_c, item_ptr->f32_4)), GenMulF(object_ptr->f32_18, item_ptr->f32_8));
    frame.slot_60 = GenAddF(GenAddF(GenAddF(GenMulF(object_ptr->f32_0, item_ptr->f32_10), 0.0f), GenMulF(object_ptr->f32_c, item_ptr->f32_14)), GenMulF(object_ptr->f32_18, item_ptr->f32_18));
    frame.slot_54 = GenAddF(GenAddF(GenAddF(GenMulF(object_ptr->f32_0, item_ptr->f32_20), 0.0f), GenMulF(object_ptr->f32_c, item_ptr->f32_24)), GenMulF(object_ptr->f32_18, item_ptr->f32_28));
    frame.slot_68 = GenAddF(GenAddF(GenAddF(GenMulF(object_ptr->f32_4, item_ptr->f32_0), 0.0f), GenMulF(object_ptr->f32_10, item_ptr->f32_4)), GenMulF(object_ptr->f32_1c, item_ptr->f32_8));
    frame.slot_5c = GenAddF(GenAddF(GenAddF(GenMulF(object_ptr->f32_4, item_ptr->f32_10), 0.0f), GenMulF(object_ptr->f32_10, item_ptr->f32_14)), GenMulF(object_ptr->f32_1c, item_ptr->f32_18));
    frame.slot_50 = GenAddF(GenAddF(GenAddF(GenMulF(object_ptr->f32_4, item_ptr->f32_20), 0.0f), GenMulF(object_ptr->f32_10, item_ptr->f32_24)), GenMulF(object_ptr->f32_1c, item_ptr->f32_28));
    frame.slot_64 = GenAddF(GenAddF(GenAddF(GenMulF(object_ptr->f32_8, item_ptr->f32_0), 0.0f), GenMulF(object_ptr->f32_14, item_ptr->f32_4)), GenMulF(object_ptr->f32_20, item_ptr->f32_8));
    frame.slot_58 = GenAddF(GenAddF(GenAddF(GenMulF(object_ptr->f32_8, item_ptr->f32_10), 0.0f), GenMulF(object_ptr->f32_14, item_ptr->f32_14)), GenMulF(object_ptr->f32_20, item_ptr->f32_18));
    frame.slot_4c[0] = GenAddF(GenAddF(GenAddF(GenMulF(object_ptr->f32_8, item_ptr->f32_20), 0.0f), GenMulF(object_ptr->f32_14, item_ptr->f32_24)), GenMulF(object_ptr->f32_20, item_ptr->f32_28));
    record_ptr = (void *) frame.slot_b4;
    do
    {
      value_f = node_ptr->f32_4;
      scale_f = node_ptr->f32_8;
      ratio_f = node_ptr->f32_c;
      record_ptr->f32_0 = node_ptr->f32_0;
      node_ptr = ((void *) node_ptr) + 0x10;
      aux_ptr = ((void *) record_ptr) + 0x10;
      record_ptr->f32_4 = value_f;
      record_ptr->f32_8 = scale_f;
      record_ptr->f32_c = ratio_f;
      record_ptr = (void *) aux_ptr;
    }
    while (((void *) node_ptr) != frame.slot_4c);
    *aux_ptr = node_ptr->f32_0;
    GT_STORE_P(frame.slot_108 , (void *) object_ptr);
    GT_STORE_P(frame.slot_104 , (void *) item_ptr);
    GT_STORE_P(frame.slot_100 , (void *) object_ptr);
    GT_STORE_P(frame.slot_fc , (void *) item_ptr);
    GT_STORE_P(frame.slot_f8 , (void *) object_ptr);
    GT_STORE_P(frame.slot_f4 , (void *) item_ptr);
    GT_STORE_P(frame.slot_f0 , (void *) object_ptr);
    GT_STORE_P(frame.slot_ec , (void *) item_ptr);
  }
  else
  {
    frame.slot_b4[0] = GenAddF(GenAddF(GenAddF(GenMulF(object_ptr->f32_0, item_ptr->f32_0), 0.0f), GenMulF(object_ptr->f32_c, item_ptr->f32_4)), GenMulF(object_ptr->f32_18, item_ptr->f32_8));
    frame.slot_b4[3] = GenAddF(GenAddF(GenAddF(GenMulF(object_ptr->f32_0, item_ptr->f32_10), 0.0f), GenMulF(object_ptr->f32_c, item_ptr->f32_14)), GenMulF(object_ptr->f32_18, item_ptr->f32_18));
    frame.slot_b4[6] = GenAddF(GenAddF(GenAddF(GenMulF(object_ptr->f32_0, item_ptr->f32_20), 0.0f), GenMulF(object_ptr->f32_c, item_ptr->f32_24)), GenMulF(object_ptr->f32_18, item_ptr->f32_28));
    frame.slot_b4[1] = GenAddF(GenAddF(GenAddF(GenMulF(object_ptr->f32_4, item_ptr->f32_0), 0.0f), GenMulF(object_ptr->f32_10, item_ptr->f32_4)), GenMulF(object_ptr->f32_1c, item_ptr->f32_8));
    frame.slot_b4[4] = GenAddF(GenAddF(GenAddF(GenMulF(object_ptr->f32_4, item_ptr->f32_10), 0.0f), GenMulF(object_ptr->f32_10, item_ptr->f32_14)), GenMulF(object_ptr->f32_1c, item_ptr->f32_18));
    frame.slot_b4[7] = GenAddF(GenAddF(GenAddF(GenMulF(object_ptr->f32_4, item_ptr->f32_20), 0.0f), GenMulF(object_ptr->f32_10, item_ptr->f32_24)), GenMulF(object_ptr->f32_1c, item_ptr->f32_28));
    frame.slot_b4[2] = GenAddF(GenAddF(GenAddF(GenMulF(object_ptr->f32_8, item_ptr->f32_0), 0.0f), GenMulF(object_ptr->f32_14, item_ptr->f32_4)), GenMulF(object_ptr->f32_20, item_ptr->f32_8));
    frame.slot_b4[5] = GenAddF(GenAddF(GenAddF(GenMulF(object_ptr->f32_8, item_ptr->f32_10), 0.0f), GenMulF(object_ptr->f32_14, item_ptr->f32_14)), GenMulF(object_ptr->f32_20, item_ptr->f32_18));
    frame.slot_94 = GenAddF(GenAddF(GenAddF(GenMulF(object_ptr->f32_8, item_ptr->f32_20), 0.0f), GenMulF(object_ptr->f32_14, item_ptr->f32_24)), GenMulF(object_ptr->f32_20, item_ptr->f32_28));
    GT_STORE_P(frame.slot_128 , (void *) object_ptr);
    GT_STORE_P(frame.slot_124 , (void *) item_ptr);
    GT_STORE_P(frame.slot_120 , (void *) object_ptr);
    GT_STORE_P(frame.slot_11c , (void *) item_ptr);
    GT_STORE_P(frame.slot_118 , (void *) object_ptr);
    GT_STORE_P(frame.slot_114 , (void *) item_ptr);
    GT_STORE_P(frame.slot_110 , (void *) object_ptr);
    GT_STORE_P(frame.slot_10c , (void *) item_ptr);
  }
  FUN_004427dc(&frame.slot_90, *((u32 *) ((__INTPTR_TYPE__) (pair_e0 >> 0x20))));
  object2->f32_0 = GenAddF(GenAddF(GenAddF(GenMulF(frame.slot_b4[0], frame.slot_90), 0.0f), GenMulF(frame.slot_b4[3], frame.slot_8c)), GenMulF(frame.slot_b4[6], frame.slot_88));
  object2->f32_20 = GenAddF(GenAddF(GenAddF(GenMulF(frame.slot_b4[2], frame.slot_78), 0.0f), GenMulF(frame.slot_b4[5], frame.slot_74)), GenMulF(frame.slot_94, frame.slot_70));
  object2->f32_c = GenAddF(GenAddF(GenAddF(GenMulF(frame.slot_b4[0], frame.slot_84), 0.0f), GenMulF(frame.slot_b4[3], frame.slot_80)), GenMulF(frame.slot_b4[6], frame.slot_7c));
  object2->f32_18 = GenAddF(GenAddF(GenAddF(GenMulF(frame.slot_b4[0], frame.slot_78), 0.0f), GenMulF(frame.slot_b4[3], frame.slot_74)), GenMulF(frame.slot_b4[6], frame.slot_70));
  object2->f32_4 = GenAddF(GenAddF(GenAddF(GenMulF(frame.slot_b4[1], frame.slot_90), 0.0f), GenMulF(frame.slot_b4[4], frame.slot_8c)), GenMulF(frame.slot_b4[7], frame.slot_88));
  object2->f32_10 = GenAddF(GenAddF(GenAddF(GenMulF(frame.slot_b4[1], frame.slot_84), 0.0f), GenMulF(frame.slot_b4[4], frame.slot_80)), GenMulF(frame.slot_b4[7], frame.slot_7c));
  object2->f32_1c = GenAddF(GenAddF(GenAddF(GenMulF(frame.slot_b4[1], frame.slot_78), 0.0f), GenMulF(frame.slot_b4[4], frame.slot_74)), GenMulF(frame.slot_b4[7], frame.slot_70));
  object2->f32_8 = GenAddF(GenAddF(GenAddF(GenMulF(frame.slot_b4[2], frame.slot_90), 0.0f), GenMulF(frame.slot_b4[5], frame.slot_8c)), GenMulF(frame.slot_94, frame.slot_88));
  object2->f32_14 = GenAddF(GenAddF(GenAddF(GenMulF(frame.slot_b4[2], frame.slot_84), 0.0f), GenMulF(frame.slot_b4[5], frame.slot_80)), GenMulF(frame.slot_94, frame.slot_7c));
  return;
}
