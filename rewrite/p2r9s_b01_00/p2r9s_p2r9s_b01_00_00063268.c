/* GT PSP EBOOT 0x00063268 - leaf helper */
#include "p2r9s_b01_00.h"
void p2r9s_p2r9s_b01_00_00063268(Arg0Object_876d43 *value)
{
  Frame_00063268 frame;
  s8 state;
  LocalView_p2r9s_b01_00_00063268_ptr *object_ptr;
  u8 *cursor;
  float value_f;
  void *aux_ptr;
  u32 word;
  LocalView_p2r9s_b01_00_00063268_ptr2 *item_ptr;
  u32 *temp_ptr;
  LocalView_p2r9s_b01_00_00063268_ptr4 *node_ptr;
  GT_PTR32(GT_PTR32(u8)) *call_ptr;
  float scale_f;
  float ratio_f;
  float factor_f;
  void *data_ptr;
  if (GT_LOAD_P(LocalView_p2r9s_b01_00_NestedView_00063268_2, value->ptr_5ac) != 0)
  {
    FUN_fix706bc5_000d74f8(GT_LOAD_P(LocalView_p2r9s_b01_00_NestedView_00063268_2, value->ptr_5ac));
    if (value->u8_9c == '\0')
    {
      cursor = (void *) GT_LOAD_P(LocalView_p2r9s_b01_00_NestedView_00063268_1, value->ptr_98);
    }
    else
    {
      cursor = (void *) FUN_000ca914(((u32) ((__UINTPTR_TYPE__) value)) + ((u8 *) ((__INTPTR_TYPE__) 0x45d4)));
      if (cursor != 0)
      {
        if (gen_data_004dee10 == 0x42000)
        {
          aux_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b01_00_NestedView_00063268_1, value->ptr_98);
        }
        else
        {
          FUN_00355adc(gen_data_004dee0c);
          gen_data_004dee10 = 0;
          gen_data_004dee0c = 0;
          gen_data_004dee0c = FUN_00355ac8(0x42000);
          gen_data_004dee10 = 0x42000;
          FUN_0034ed70(gen_data_004dee0c, 0x42000, 0x10);
          aux_ptr = (void *) GT_LOAD_P(LocalView_p2r9s_b01_00_NestedView_00063268_1, value->ptr_98);
        }
        node_ptr = (void *) frame.slot_80;
        FUN_001074fc(aux_ptr);
        data_ptr = (void *) FUN_002f6a04();
        FUN_002f0df4(node_ptr, data_ptr, 0);
        item_ptr = (void *) frame.slot_12c;
        do
        {
          data_ptr = (void *) GT_LOAD_P(void, node_ptr->voidptr_4);
          value_f = GenBitsF32((u32) node_ptr->u32_8);
          word = node_ptr->u32_c;
          item_ptr->u32_0 = node_ptr->u32_0;
          node_ptr = ((void *) node_ptr) + 0x10;
          temp_ptr = ((void *) item_ptr) + 0x10;
          GT_STORE_P(item_ptr->ptr_4 , (void *) data_ptr);
          item_ptr->f32_8 = value_f;
          item_ptr->u32_c = word;
          item_ptr = (void *) temp_ptr;
        }
        while (((void *) node_ptr) != ((u32 *) (((u8 *) frame.slot_80) + 48)));
        *temp_ptr = node_ptr->u32_0;
        scale_f = (float) FUN_002cb14c(gen_data_004fbaac);
        state = value->s8_3fcc;
        if (value->s32_400c < 1)
        {
          frame.slot_170[0] = 0;
          FUN_fix26b633_0038a4e0(((u8 *) gt_ptr_from_u32((u32) (__UINTPTR_TYPE__) ((u8 *) (((void *) value) + 0x4014)) + (u32) (__UINTPTR_TYPE__) (GT_LOAD_P(void, value->voidptr_400c)))), ((void *) value) + 0x4015, frame.slot_170);
        }
        cursor = GT_LOAD_P(void, value->voidptr_4010) + 1;
        if (cursor != 0)
        {
          cursor = 0;
        }
        GT_STORE_P(value->ptr_4010 , (void *) cursor);
        value->u32_400c = 1;
        GT_LOAD_P(LocalView_p2r9s_b01_00_NestedView_00063268_1, value->ptr_98)->u32_e0 = 0;
        if (state != '\0')
        {
          FUN_002ee6c0(gen_data_004dee00, GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9s_b01_00_NestedView_00063268_1, value->ptr_98)->voidptr_0));
        }
        cursor = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9s_b01_00_NestedView_00063268_2, value->ptr_5ac)->voidptr_5c8);
        object_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00063268_1, GT_LOAD_P(Vtable_00063268_obj1, ((LocalView_p2r9s_b01_00_00063268_obj1 *) (cursor + 0x1c))->ptr_0)->ptr_c)(cursor + 0x1c, 0, 0));
        if (object_ptr == 0)
        {
          return;
        }
        cursor = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00063268_2, GT_LOAD_P(Vtable_00063268_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr));
        if (cursor == 0)
        {
          return;
        }
        cursor = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00063268_3, GT_LOAD_P(Vtable_00063268_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr, 0));
        if (cursor == 0)
        {
          return;
        }
        GT_STORE_P(frame.slot_164 , (void *) gen_tbl_004c18a8);
        GT_STORE_P(frame.slot_148 , (void *) gen_tbl_004d3168);
        frame.slot_134 = 0x42500000;
        frame.slot_144 = 0;
        frame.slot_140 = 0;
        frame.slot_13c = 0;
        frame.slot_138 = 0x3f800000;
        frame.slot_130 = 0;
        if (state == '\0')
        {
          frame.slot_14c = 0x3f800000;
          ratio_f = 1.0f;
          factor_f = 1.0f;
          data_ptr = 0;
          value_f = GenBitsF32((u32) 0);
        }
        else
        {
          frame.slot_14c = gt_fpu_bits(gen_data_004dee04);
          ratio_f = gen_data_004dedfc;
          factor_f = gen_data_004dee00;
          aux_ptr = GT_LOAD_P(void, gen_ptr_004dedf8);
          value_f = GenBitsF32((u32) gen_data_004dedf4);
        }
        frame.slot_150 = GenDivF(GenMulF(ratio_f, scale_f), factor_f);
        call_ptr = 0;
        frame.slot_158 = 0;
        frame.slot_154 = 0;
        GT_STORE_P(frame.slot_15c , (void *) gen_tbl_004d3200);
        GT_STORE_P(frame.slot_160 , (void *) cursor);
        if (scale_f != 0.0f)
        {
          ((u32 (*)(void *, u32)) ((__INTPTR_TYPE__) (*((GenCode ) ((__INTPTR_TYPE__) ((u32) GenLoadLE(gen_arru8_004d322c, 0, 4)))))))(&frame.slot_15c, 0);
          call_ptr = &frame.slot_15c;
        }
        FUN_002f90ec(value_f, gt_fpu_from_bits(gt_u32_from_ptr(aux_ptr)), ratio_f, factor_f, GenBitsF32((u32) 0x3f800000), GenBitsF32((u32) 0x3f800000), frame.slot_f8, GT_LOAD_P(LocalView_p2r9s_b01_00_00063268_ptr2, frame.slot_12c[0]), GT_LOAD_P(LocalView_p2r9s_b01_00_00063268_ptr2, frame.slot_12c[1]), 0, 0);
        GT_STORE_P(frame.slot_16c , (void *) cursor);
        GT_STORE_P(frame.slot_168 , (void *) (&frame.slot_164));
        FUN_00062b40(value, &frame.slot_16c);
        FUN_0010792c(GT_LOAD_P(LocalView_p2r9s_b01_00_NestedView_00063268_1, value->ptr_98), frame.slot_12c, call_ptr, 0);
        GT_LOAD_P(LocalView_p2r9s_b01_00_NestedView_00063268_1, value->ptr_98)->u32_30 = 0;
        FUN_0034a734(((void *) value) + 0x4290, (LocalView_p2r9s_b01_00_NestedView_00063268_1 *) (((u8 *) GT_LOAD_P(LocalView_p2r9s_b01_00_NestedView_00063268_1, value->ptr_98)) + 0x60));
        FUN_0034a734(((void *) value) + 0x4390, (LocalView_p2r9s_b01_00_NestedView_00063268_1 *) (((u8 *) GT_LOAD_P(LocalView_p2r9s_b01_00_NestedView_00063268_1, value->ptr_98)) + 0xa0));
        FUN_00063d0c(value, ((u32) ((__UINTPTR_TYPE__) value)) + ((u8 *) ((__INTPTR_TYPE__) 0x45d4)));
        cursor = (void *) FUN_000d5ccc(GT_LOAD_P(LocalView_p2r9s_b01_00_NestedView_00063268_2, value->ptr_5ac));
        if (cursor == 0)
        {
          FUN_00329be0();
        }
        FUN_002f906c(frame.slot_a0);
        FUN_002f906c(frame.slot_bc);
        FUN_002f906c(frame.slot_d8);
        FUN_002f906c(frame.slot_f4);
        GT_STORE_P(frame.slot_15c , (void *) gen_tbl_004d3310);
        FUN_002f084c(&frame.slot_15c);
        GT_STORE_P(frame.slot_148 , (void *) gen_tbl_004d3310);
        FUN_002f084c(&frame.slot_148);
        GT_STORE_P(frame.slot_164 , (void *) gen_tbl_004d3310);
        FUN_002f084c(&frame.slot_164);
        return;
      }
      cursor = (void *) GT_LOAD_P(LocalView_p2r9s_b01_00_NestedView_00063268_1, value->ptr_98);
    }
    if (cursor != 0)
    {
      FUN_001075f0(GT_LOAD_P(void, value->voidptr_98));
    }
    if (gen_data_004dee10 != 0)
    {
      FUN_00355adc(gen_data_004dee0c);
      gen_data_004dee10 = 0;
      gen_data_004dee0c = 0;
      FUN_0034ed70(0, 0, 0x10);
    }
  }
  return;
}
