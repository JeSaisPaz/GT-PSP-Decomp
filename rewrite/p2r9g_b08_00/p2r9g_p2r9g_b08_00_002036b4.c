/* GT PSP EBOOT 0x002036b4 - leaf helper */
#include "p2r9g_b08_00.h"
void p2r9g_p2r9g_b08_00_002036b4(float fvalue, Arg1Object_ef5530 *value2, s32 *object3, void *value4, void *value5)
{
  Frame_002036b4 frame;
  u8 word;
  u8 *cursor;
  s32 offset;
  LocalView_p2r9g_b08_00_002036b4_ptr2 *object_ptr;
  LocalView_p2r9g_b08_00_002036b4_ptr3 *item_ptr;
  LocalView_p2r9g_b08_00_002036b4_fval *node_ptr;
  s32 *aux_ptr;
  s32 *temp_ptr;
  LocalView_p2r9g_b08_00_002036b4_fval3 *record_ptr;
  LocalView_p2r9g_b08_00_002036b4_fval3 *owner_ptr;
  float value_f;
  float scale_f;
  float ratio_f;
  float factor_f;
  float weight_f;
  float delta_f;
  float time_f;
  float *scan_ptr;
  u8 *call_ptr;
  u8 *data_ptr;
  GT_STORE_P(frame.slot_6c , (void *) object3);
  FUN_0016635c(value2, 0, 0, &frame.slot_7e0, &frame.slot_7dc);
  GT_LOAD_FN(Vcall_002036b4_1, GT_LOAD_P(Vtable_002036b4_obj1, GT_LOAD_P(LocalView_p2r9g_b08_00_002036b4_obj1, frame.slot_6c)->ptr_0)->ptr_108)(GT_LOAD_P(LocalView_p2r9g_b08_00_002036b4_obj1, frame.slot_6c), value4);
  FUN_001a5654(frame.slot_7e0, frame.slot_7dc, value2->f32_11c, GT_LOAD_P(LocalView_p2r9g_b08_00_002036b4_obj1, frame.slot_6c), 0, 0);
  value_f = GenMulF(frame.slot_7e0, 0.5f);
  if (GenMulF(frame.slot_7dc, 0.5f) <= value_f)
  {
    value_f = GenMulF(frame.slot_7dc, 0.5f);
  }
  time_f = value2->f32_11c;
  if (value_f <= value2->f32_11c)
  {
    time_f = value_f;
  }
  fvalue = GenAddF(time_f, fvalue);
  frame.slot_7ac = GenSubF(fvalue, time_f);
  if (0.0f < fvalue)
  {
    value_f = GenSubF(frame.slot_7e0, time_f);
    delta_f = GenSubF(frame.slot_7dc, time_f);
    frame.slot_78c = GenAddF(frame.slot_7dc, frame.slot_7ac);
    frame.slot_7a0 = GenAddF(frame.slot_7e0, frame.slot_7ac);
    frame.slot_7ac = GenNegF(frame.slot_7ac);
    frame.slot_778 = 0;
    frame.slot_7b4 = 0;
    frame.slot_7a8 = frame.slot_7e0;
    frame.slot_794 = frame.slot_7dc;
    frame.slot_788 = 0;
    frame.slot_7b8 = time_f;
    frame.slot_7b0 = time_f;
    frame.slot_7a4 = time_f;
    frame.slot_79c = time_f;
    frame.slot_798 = value_f;
    frame.slot_790 = value_f;
    frame.slot_784 = delta_f;
    frame.slot_780 = frame.slot_7ac;
    frame.slot_77c = delta_f;
    frame.slot_774 = time_f;
    frame.slot_770 = frame.slot_7ac;
    frame.slot_76c = time_f;
    if ((gen_u8_004f1f70 == '\0') && ((offset = FUN_0036041c(gen_arrs8_004f1f70), offset != 0)))
    {
      offset = 6;
      do
      {
        word = offset != (-1);
        offset = offset + (-1);
      }
      while (word);
      FUN_00360494(gen_arru8_004f1f70);
    }
    if ((gen_u8_004f1f68 == '\0') && ((offset = FUN_0036041c(gen_arrs8_004f1f68), offset != 0)))
    {
      item_ptr = (void *) gen_arru32_004f1f7c;
      weight_f = 0.0f;
      do
      {
        scale_f = FUN_00362524(weight_f);
        factor_f = GenAddF(weight_f, 0.1963495f);
        ratio_f = FUN_003622c4(weight_f);
        item_ptr->f32_0 = ratio_f;
        item_ptr->f32_4 = scale_f;
        item_ptr = ((void *) item_ptr) + 8;
        weight_f = factor_f;
      }
      while (((void *) item_ptr) != ((void *) (gen_arru32_004f1f7c + 16)));
      GT_STORE_P(gen_ptr_004f1f78 , (void *) gen_arru8_004f1f7c);
      FUN_00360494(gen_arru8_004f1f68);
    }
    offset = 0x48;
    do
    {
      word = offset != (-1);
      offset = offset + (-1);
    }
    while (word);
    frame.slot_510[3] = 0x3f800000;
    object_ptr = (void *) frame.slot_510;
    while (1)
    {
      object_ptr->s32_8 = 0x3f800000;
      object_ptr->s32_4 = 0x3f800000;
      object_ptr->s32_0 = 0x3f800000;
      if ((((void *) object_ptr) + 0x10) == (&frame.slot_70))
        break;
      object_ptr->s32_1c = 0x3f800000;
      object_ptr = ((void *) object_ptr) + 0x10;
    }

    owner_ptr = (void *) gen_arrfloat_004dab50;
    scan_ptr = &frame.slot_7b0;
    call_ptr = (void *) frame.slot_6e0;
    data_ptr = (void *) frame.slot_400;
    record_ptr = (void *) frame.slot_7d8;
    object_ptr = (void *) frame.slot_510;
    frame.slot_70 = 0;
    frame.slot_7d8[0] = time_f;
    frame.slot_7d8[1] = time_f;
    frame.slot_7d8[2] = value_f;
    frame.slot_7d8[3] = time_f;
    frame.slot_7d8[4] = value_f;
    frame.slot_7c4 = delta_f;
    frame.slot_7c0 = time_f;
    frame.slot_7bc = delta_f;
    do
    {
      offset = 0;
      node_ptr = (LocalView_p2r9g_b08_00_002036b4_fval *) (((u8 *) frame.slot_768) + (frame.slot_70 * 8));
      temp_ptr = (s32 *) (((u8 *) frame.slot_510) + (frame.slot_70 * 16));
      aux_ptr = ((void *) object_ptr) + 0x10;
      do
      {
        FUN_001601c4(temp_ptr, value4);
        value_f = ((float *) (((u8 *) GT_LOAD_P(void, gen_ptr_004f1f78)) + offset))[1];
        delta_f = *((float *) (((u8 *) GT_LOAD_P(void, gen_ptr_004f1f78)) + offset));
        factor_f = GenSubF(GenMulF(delta_f, owner_ptr->f32_0), GenMulF(value_f, owner_ptr->f32_4));
        delta_f = GenAddF(GenMulF(delta_f, owner_ptr->f32_4), GenMulF(owner_ptr->f32_0, value_f));
        offset = offset + 8;
        weight_f = GenAddF(record_ptr->f32_0, GenMulF(fvalue, factor_f));
        temp_ptr = (s32 *) (((u8 *) temp_ptr) + 32);
        node_ptr->f32_0 = GenAddF(GenMulF(time_f, factor_f), record_ptr->f32_0);
        value_f = GenAddF(record_ptr->f32_4, GenMulF(fvalue, delta_f));
        node_ptr->f32_4 = GenAddF(GenMulF(time_f, delta_f), record_ptr->f32_4);
        FUN_001601c4(aux_ptr, value5);
        node_ptr->f32_8 = weight_f;
        node_ptr->f32_c = value_f;
        node_ptr = ((void *) node_ptr) + 0x10;
        aux_ptr = (s32 *) (((u8 *) aux_ptr) + 32);
      }
      while (offset != 0x40);
      offset = frame.slot_70 + 0x10;
      FUN_001601c4((s32 *) (((u8 *) frame.slot_510) + (offset * 16)), value4);
      node_ptr = (void *) scan_ptr;
      frame.slot_768[offset * 2] = scan_ptr[-2];
      cursor = data_ptr;
      object_ptr = ((void *) object_ptr) + 0x120;
      owner_ptr = (LocalView_p2r9g_b08_00_002036b4_fval3 *) (((u8 *) owner_ptr) + 8);
      call_ptr = call_ptr + 0x90;
      frame.slot_70 = frame.slot_70 + 0x12;
      record_ptr = (LocalView_p2r9g_b08_00_002036b4_fval3 *) (((u8 *) record_ptr) + 8);
      frame.slot_768[(offset * 2) + 1] = ((float *) node_ptr)[-1];
      FUN_001601c4(cursor, value5);
      cursor = call_ptr;
      data_ptr = data_ptr + 0x120;
      *((float *) (call_ptr + (-0x90))) = *scan_ptr;
      node_ptr = (LocalView_p2r9g_b08_00_002036b4_fval *) (((u8 *) scan_ptr) + 4);
      scan_ptr = (float *) (((u8 *) scan_ptr) + 16);
      *((float *) (cursor + (-0x8c))) = node_ptr->f32_0;
    }
    while (frame.slot_70 != 0x48);
    FUN_001601c4(frame.slot_90, value4);
    frame.slot_528 = frame.slot_778;
    frame.slot_524 = frame.slot_774;
    FUN_001601c4(frame.slot_80, value5);
    frame.slot_520 = frame.slot_770;
    frame.slot_51c = frame.slot_76c;
    GT_LOAD_FN(Vcall_002036b4_2, GT_LOAD_P(Vtable_002036b4_obj1, GT_LOAD_P(LocalView_p2r9g_b08_00_002036b4_obj1, frame.slot_6c)->ptr_0)->ptr_10c)(GT_LOAD_P(LocalView_p2r9g_b08_00_002036b4_obj1, frame.slot_6c), gen_data_00488c14, 0x4a, frame.slot_768, 0, frame.slot_510);
  }
  return;
}
