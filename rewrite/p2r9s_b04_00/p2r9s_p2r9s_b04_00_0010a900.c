/* GT PSP EBOOT 0x0010a900 - leaf helper */
#include "p2r9s_b04_00.h"
void p2r9s_p2r9s_b04_00_0010a900(void *value, void *value2)
{
  Frame_0010a900 frame;
  u32 *aux_ptr;
  LocalView_p2r9s_b04_00_0010a900_ptr2 *object_ptr;
  s32 word;
  u32 data_word;
  u32 result;
  u32 field_value;
  LocalView_p2r9s_b04_00_0010a900_ptr3 *item_ptr;
  LocalView_p2r9s_b04_00_0010a900_ptr4 *node_ptr;
  u32 *temp_ptr;
  LocalView_p2r9s_b04_00_0010a900_ptr6 *record_ptr;
  float *call_ptr;
  GT_PTR32(u32) *data_ptr;
  s32 offset;
  s32 width;
  s32 half;
  s32 quarter;
  s32 eighth;
  s32 side;
  float *work_ptr;
  s32 delta;
  float factor_f;
  float weight_f;
  float delta_f;
  float time_f;
  float rate_f;
  float level_f;
  float offset_f;
  GT_STORE_P(frame.slot_68 , (void *) value);
  GT_STORE_P(frame.slot_64 , (void *) value2);
  object_ptr = (void *) FUN_002ee834(value2);
  width = object_ptr->s32_18;
  offset = object_ptr->s32_1c;
  record_ptr = (void *) frame.slot_380;
  do
  {
    FUN_002f74b4(record_ptr);
    record_ptr = ((void *) record_ptr) + 0xd4;
  }
  while (((void *) (&frame.slot_104)) != record_ptr);
  half = width / 2;
  FUN_002f6d8c(frame.slot_380, half, offset / 2, 0, 0, 0);
  delta = offset + 3;
  if ((-1) < offset)
  {
    delta = offset;
  }
  quarter = width + 3;
  if ((-1) < width)
  {
    quarter = width;
  }
  FUN_8c65_002f6d8c(&frame.slot_2ac, quarter >> 2, delta >> 2, 0, 0, 0);
  word = offset + 7;
  if ((-1) < offset)
  {
    word = offset;
  }
  eighth = width + 7;
  if ((-1) < width)
  {
    eighth = width;
  }
  eighth = eighth >> 3;
  FUN_002f6d8c(&frame.slot_1d8, eighth, word >> 3, 0, 0, 0);
  if (((((GT_LOAD_P(LocalView_p2r9s_b04_00_0010a900_ptr6, frame.slot_380[1]) == 0) || (GT_LOAD_P(LocalView_p2r9s_b04_00_0010a900_ptr6, frame.slot_380[2]) == 0)) || (frame.slot_2a8 == 0)) || ((frame.slot_2a4 == 0) || (frame.slot_1d4 == 0))) || (frame.slot_1d0 == 0))
  {
    data_ptr = (void *) (&frame.slot_1d8);
    record_ptr = (void *) (&frame.slot_104);
    while (1)
    {
      record_ptr = ((void *) record_ptr) + (-212);
      data_ptr = (GT_PTR32(u32) *) (((u8 *) data_ptr) + (-212));
      ((u32 (*)(void *)) ((__INTPTR_TYPE__) (*((GenCode ) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9s_b04_00_NestedView_0010a900_1, frame.slot_1d8)->voidptr_0)))))(record_ptr);
      if (((void *) record_ptr) == frame.slot_380)
        break;
      GT_STORE_P(frame.slot_1d8 , (void *) (GT_LOAD_P(u32, *data_ptr)));
    }

  }
  else
  {
    FUN_002f7f3c();
    FUN_00354874(0x6d);
    GT_LOAD_FN(Vcall_0010a900_1, GT_LOAD_P(Vtable_0010a900_ptr2, object_ptr->ptr_0)->ptr_24)(frame.slot_100, object_ptr);
    aux_ptr = (void *) frame.slot_408;
    temp_ptr = (void *) frame.slot_100;
    do
    {
      node_ptr = (void *) temp_ptr;
      item_ptr = (void *) aux_ptr;
      data_word = node_ptr->u32_4;
      result = node_ptr->u32_8;
      field_value = node_ptr->u32_c;
      item_ptr->u32_0 = node_ptr->u32_0;
      temp_ptr = ((void *) node_ptr) + 0x10;
      item_ptr->u32_4 = data_word;
      item_ptr->u32_8 = result;
      item_ptr->u32_c = field_value;
      aux_ptr = &item_ptr->u32_10;
    }
    while (temp_ptr != ((u32 *) (((u8 *) frame.slot_100) + 128)));
    data_word = *temp_ptr;
    item_ptr->u32_14 = node_ptr->u32_14;
    offset_f = 0.5f;
    item_ptr->u32_10 = data_word;
    weight_f = (float) (offset / 2);
    FUN_0034e578(frame.slot_408);
    FUN_00354874(2);
    level_f = gt_fpu_cvt_s_w(offset);
    offset = 0;
    rate_f = (float) (quarter >> 2);
    FUN_00356838(1.0f, 1.0f, 1.0f, 1.0f);
    delta_f = (float) (delta >> 2);
    ((u32 (*)(void *)) ((__INTPTR_TYPE__) (GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9s_b04_00_0010a900_ptr6, frame.slot_380[0])->voidptr_18))))(frame.slot_380);
    FUN_0010a7dc(0, 0.0f, (float) half, weight_f, 0, 0.0f, (float) width, level_f);
    GT_STORE_P(frame.slot_60 , (void *) frame.slot_380);
    ((u32 (*)(void *, u32, u32)) ((__INTPTR_TYPE__) (GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9s_b04_00_0010a900_ptr6, frame.slot_380[0])->voidptr_3c))))(frame.slot_380, 0, 0);
    ((u32 (*)(void *)) ((__INTPTR_TYPE__) (GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9s_b04_00_NestedView_0010a900_2, frame.slot_2ac)->voidptr_18))))(&frame.slot_2ac);
    FUN_0010a7dc(0, 0.0f, rate_f, delta_f, 0, 0.0f, (float) half, weight_f);
    ((u32 (*)(void *, u32, u32)) ((__INTPTR_TYPE__) (GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9s_b04_00_NestedView_0010a900_2, frame.slot_2ac)->voidptr_3c))))(&frame.slot_2ac, 0, 0);
    ((u32 (*)(void *)) ((__INTPTR_TYPE__) (*((GenCode ) ((__INTPTR_TYPE__) GT_LOAD_P(LocalView_p2r9s_b04_00_NestedView_0010a900_1, frame.slot_1d8)[6].u32_0)))))(&frame.slot_1d8);
    FUN_0010a7dc(0, 0.0f, (float) eighth, (float) (word >> 3), 0, 0.0f, rate_f, delta_f);
    FUN_00352a00(1);
    FUN_003527f4(frame.slot_448);
    delta_f = GT_LOAD_P(LocalView_p2r9s_b04_00_NestedView_0010a900_4, frame.slot_68)->f32_8;
    time_f = GenDivF(GT_LOAD_P(LocalView_p2r9s_b04_00_NestedView_0010a900_4, frame.slot_68)->f32_c, level_f);
    weight_f = GenMulF(GenMulF(GT_LOAD_P(LocalView_p2r9s_b04_00_NestedView_0010a900_4, frame.slot_68)->f32_c, frame.slot_434), 0.5f);
    weight_f = GenDivF(GenMulF(weight_f, delta_f), GenAddF(weight_f, delta_f));
    rate_f = GenMulF(weight_f, weight_f);
    GT_LOAD_FN(Vcall_0010a900_2, GT_LOAD_P(Vtable_0010a900_ptr2, object_ptr->ptr_0)->ptr_18)(object_ptr);
    FUN_00354874(0x70);
    FUN_00354874(0x6d);
    FUN_00354a74(0);
    data_word = gen_data_004d97f4;
    work_ptr = (void *) gen_arrfloat_004865e4;
    record_ptr = (void *) frame.slot_380;
    do
    {
      delta = 0;
      do
      {
        side = 0;
        factor_f = GenMulF(GenMulF(GenMulF(time_f, GenSubF(GenAddF(*work_ptr, gt_fpu_cvt_s_w(delta)), 1.0f)), *((float *) (((u8 *) GT_LOAD_P(LocalView_p2r9s_b04_00_NestedView_0010a900_4, frame.slot_68)) + 16))), GenSubF(weight_f, *((float *) (((u8 *) GT_LOAD_P(LocalView_p2r9s_b04_00_NestedView_0010a900_4, frame.slot_68)) + 8))));
        frame.slot_470[1] = GenDivF(GenMulF(delta_f, rate_f), GenAddF(rate_f, factor_f));
        frame.slot_470[0] = GenDivF(GenMulF(delta_f, rate_f), GenSubF(rate_f, factor_f));
        GT_LOAD_FN(Vcall_0010a900_3, GT_LOAD_P(Vtable_0010a900_ptr6, record_ptr->ptr_0)->ptr_3c)((LocalView_p2r9s_b04_00_NestedView_0010a900_2 *) (((u8 *) frame.slot_380) + ((offset * 0x35) * 4)), 0, 0);
        call_ptr = (void *) frame.slot_470;
        do
        {
          if (0.0f <= (*call_ptr))
          {
            frame.slot_470[2] = GenBitsF32(data_word);
            frame.slot_470[3] = (float) gen_f32_004d97f8;
            frame.slot_45c = gen_data_004d9800;
            frame.slot_460 = GenNegF(*call_ptr);
            FUN_003567f0(frame.slot_458, (float *) (((u8 *) frame.slot_470) + 8));
            if ((GenNegF(frame.slot_44c) <= frame.slot_450) && (frame.slot_450 <= frame.slot_44c))
            {
              FUN_00351570(gt_fpu_trunc_w(GenMulF(GenAddF(GenMulF(GenDivF(frame.slot_450, frame.slot_44c), offset_f), offset_f), 65535.0f)));
              result = 6;
              if (side != 0)
              {
                result = 4;
              }
              FUN_003547a8(result);
              if (offset == 0)
              {
                FUN_00354874(0x8002);
                FUN_00354444(0x302, 0x303);
                FUN_00356838(1.0f, 1.0f, 1.0f, 0.5f);
              }
              else
              {
                FUN_00350fb8(0x8002);
                FUN_00356838(1.0f, 1.0f, 1.0f, 1.0f);
              }
              FUN_0010a7dc(0, 0.0f, (float) width, level_f, 0, 0.0f, (float) GT_LOAD_P(s32, frame.slot_60)[1], (float) GT_LOAD_P(s32, frame.slot_60)[2]);
            }
          }
          side = side + 1;
          call_ptr = (float *) (((u8 *) call_ptr) + 4);
        }
        while (side != 2);
        delta = delta + 1;
      }
      while (delta != 2);
      offset = offset + 1;
      work_ptr = (float *) (((u8 *) work_ptr) + 4);
      GT_STORE_P(frame.slot_60 , (s32 *) (((u8 *) GT_LOAD_P(s32, frame.slot_60)) + 212));
      record_ptr = ((void *) record_ptr) + 0xd4;
    }
    while (offset != 3);
    FUN_003547a8(5);
    FUN_00354a74(1);
    FUN_00350fb8(0x70);
    FUN_00352a00(0);
    FUN_00354874(0x6d);
    data_ptr = (void *) (&frame.slot_1d8);
    record_ptr = (void *) (&frame.slot_104);
    FUN_4202_002ee864(GT_LOAD_P(void, frame.slot_64));
    while (1)
    {
      record_ptr = ((void *) record_ptr) + (-212);
      data_ptr = (GT_PTR32(u32) *) (((u8 *) data_ptr) + (-212));
      ((u32 (*)(void *)) ((__INTPTR_TYPE__) (*((GenCode ) ((__INTPTR_TYPE__) (GT_LOAD_P(LocalView_p2r9s_b04_00_NestedView_0010a900_1, frame.slot_1d8)->u32_0))))))(record_ptr);
      if (((void *) record_ptr) == frame.slot_380)
        break;
      GT_STORE_P(frame.slot_1d8 , (void *) (GT_LOAD_P(u32, *data_ptr)));
    }

  }
  return;
}
