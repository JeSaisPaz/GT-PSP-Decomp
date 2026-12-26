/* GT PSP EBOOT 0x00166540 - leaf helper */
#include "b05_ui_r2_00.h"
void gen_b05_ui_r2_00_00166540(Arg0Object_ba4df3 *value)
{
  Frame_00166540 frame;
  LocalView_b05_ui_r2_00_00166540_tmp *object_ptr;
  u32 word;
  u32 data_word;
  void *aux_ptr;
  LocalView_b05_ui_r2_00_00166540_ptr *item_ptr;
  s32 state;
  FUN_001b71e8(value);
  state = FUN_00161bd4(value);
  if (state == 0)
  {
    aux_ptr = (void *) 1;
    if ((value->u32_e0 & 0x1000) == 0)
    {
      aux_ptr = (void *) 2;
    }
    FUN_6c6e_00162040(value, aux_ptr);
  }
  state = FUN_00164c84(value);
  if ((state != 0) && (GT_LOAD_P(LocalView_b05_ui_r2_00_00166540_tmp, value->ptr_d0) == 0))
  {
    aux_ptr = FUN_00164fe4();
    GT_STORE_P(value->ptr_d0 , aux_ptr);
  }
  FUN_1fdc_00166254(value, 0);
  state = FUN_00161bd4(value);
  if (state != 2)
  {
    if (state != 1)
    {
      word = value->u32_e4;
      goto label_1;
    }
    state = FUN_73c9_00161ce0(value);
    if (state == 0)
    {
      word = value->u32_e4;
      goto label_1;
    }
  }
  FUN_b940_0016635c(value, 0, 0, &frame.slot_20, frame.slot_1c);
  object_ptr = GT_LOAD_P(LocalView_b05_ui_r2_00_00166540_tmp, value->ptr_d0);
  if (object_ptr == 0)
  {
    word = value->u32_e4;
  }
  else
  {
    word = object_ptr->u32_28;
    if ((word & 1) != 0)
    {
      object_ptr->u32_28 = word & 0xfffffffe;
      if (0.0f < frame.slot_20)
      {
        GT_LOAD_P(LocalView_b05_ui_r2_00_00166540_tmp, value->ptr_d0)->f32_0 = GenDivF(GT_LOAD_P(LocalView_b05_ui_r2_00_00166540_tmp, value->ptr_d0)->f32_0, frame.slot_20);
        GT_LOAD_P(LocalView_b05_ui_r2_00_00166540_tmp, value->ptr_d0)->f32_8 = GenDivF(GT_LOAD_P(LocalView_b05_ui_r2_00_00166540_tmp, value->ptr_d0)->f32_8, frame.slot_20);
      }
      if (0.0f < frame.slot_1c[0])
      {
        GT_LOAD_P(LocalView_b05_ui_r2_00_00166540_tmp, value->ptr_d0)->f32_4 = GenDivF(GT_LOAD_P(LocalView_b05_ui_r2_00_00166540_tmp, value->ptr_d0)->f32_4, frame.slot_1c[0]);
        GT_LOAD_P(LocalView_b05_ui_r2_00_00166540_tmp, value->ptr_d0)->f32_c = GenDivF(GT_LOAD_P(LocalView_b05_ui_r2_00_00166540_tmp, value->ptr_d0)->f32_c, frame.slot_1c[0]);
        object_ptr = GT_LOAD_P(LocalView_b05_ui_r2_00_00166540_tmp, value->ptr_d0);
      }
      else
      {
        object_ptr = GT_LOAD_P(LocalView_b05_ui_r2_00_00166540_tmp, value->ptr_d0);
      }
      word = object_ptr->u32_28;
    }
    if ((word & 2) == 0)
    {
      word = value->u32_e4;
    }
    else
    {
      object_ptr->u32_28 = word & 0xfffffffd;
      if (0.0f < frame.slot_20)
      {
        *((float *) (((u8 *) GT_LOAD_P(LocalView_b05_ui_r2_00_00166540_tmp, value->ptr_d0)) + 0x10)) = GenDivF(*((float *) (((u8 *) GT_LOAD_P(LocalView_b05_ui_r2_00_00166540_tmp, value->ptr_d0)) + 0x10)), frame.slot_20);
        *((float *) (((u8 *) GT_LOAD_P(LocalView_b05_ui_r2_00_00166540_tmp, value->ptr_d0)) + 0x18)) = GenDivF(*((float *) (((u8 *) GT_LOAD_P(LocalView_b05_ui_r2_00_00166540_tmp, value->ptr_d0)) + 0x18)), frame.slot_20);
      }
      if (0.0f < frame.slot_1c[0])
      {
        *((float *) (((u8 *) GT_LOAD_P(LocalView_b05_ui_r2_00_00166540_tmp, value->ptr_d0)) + 0x14)) = GenDivF(*((float *) (((u8 *) GT_LOAD_P(LocalView_b05_ui_r2_00_00166540_tmp, value->ptr_d0)) + 0x14)), frame.slot_1c[0]);
        *((float *) (((u8 *) GT_LOAD_P(LocalView_b05_ui_r2_00_00166540_tmp, value->ptr_d0)) + 0x1c)) = GenDivF(*((float *) (((u8 *) GT_LOAD_P(LocalView_b05_ui_r2_00_00166540_tmp, value->ptr_d0)) + 0x1c)), frame.slot_1c[0]);
        word = value->u32_e4;
      }
      else
      {
        word = value->u32_e4;
      }
    }
  }
  label_1:
  if ((word & 0x20) != 0)
  {
    data_word = value->u32_e0;
    value->u32_e4 = word & 0xffffffdf;
    if ((data_word & 0xff0) == 0)
    {
      value->u32_e0 = data_word & 0xffffbfff;
    }
    else
      if ((((data_word & 0xff) >> 4) & (~((data_word & 0xfff) >> 8))) != 0)
    {
      value->u32_e0 = (data_word & 0xfffff00f) | 0x4000;
    }
  }

  FUN_001664e0(value);
  item_ptr = GT_LOAD_P(LocalView_b05_ui_r2_00_00166540_ptr, value->ptr_90);
  if (item_ptr != 0)
  {
    object_ptr = (void *) GT_LOAD_P(Vtable_00166540_ptr, item_ptr->ptr_0);
    while (1)
    {
      GT_LOAD_FN(Vcall_00166540_1, GT_LOAD_P(Vtable_00166540_ptr, item_ptr->ptr_0)->ptr_12c)(item_ptr);
      item_ptr = GT_LOAD_P(LocalView_b05_ui_r2_00_00166540_ptr, item_ptr->ptr_54);
      if (item_ptr == 0)
        break;
      object_ptr = (void *) GT_LOAD_P(Vtable_00166540_ptr, item_ptr->ptr_0);
    }

  }
  return;
}
