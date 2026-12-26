/* GT PSP EBOOT 0x000ed588 - leaf helper */
#include "p3_alclean_03.h"
#include "../include/gt_fpu.h"
void p3al_p3_alclean_03_000ed588(Arg0Object_3b1f0a *object, Arg1Object_afb907 *object2, u32 value3)
{
  Frame_000ed588 frame;
  u8 word;
  s16 offset;
  LocalView_p3_alclean_03_000ed588_ptr *object_ptr;
  u32 *aux_ptr;
  LocalView_p3_alclean_03_000ed588_tmp *item_ptr;
  s32 delta;
  s8 state;
  u8 distance;
  s32 status;
  s32 stride;
  float value_f;
  float scale_f;
  float ratio_f;
  s32 mode;
  object_ptr = FUN_c601_000d8d90(object2->u32_0, value3);
  if (object_ptr == 0)
  {
    FUN_000ecfbc(object);
    return;
  }
  stride = 0;
  aux_ptr = FUN_c601_000db13c(object2->u32_0, value3);
  object->f32_0 = gt_fpu_from_bits(*aux_ptr);
  mode = GT_LOAD_FN(Vcall_000ed588_1, GT_LOAD_P(Vtable_000ed588_ptr, object_ptr->ptr_0)->ptr_8c)(object_ptr);
  if (0 < mode)
  {
    delta = 0;
    do
    {
      status = delta + 1;
      delta = GT_LOAD_FN(Vcall_000ed588_2, GT_LOAD_P(Vtable_000ed588_ptr, object_ptr->ptr_0)->ptr_90)(object_ptr, delta);
      stride = stride + ((u32) (delta != 0));
      delta = status;
    }
    while (mode != status);
  }
  distance = '\0';
  if (mode < 1)
  {
    label_1:
    state = object->s8_3a;

  }
  else
  {
    if (mode == stride)
    {
      mode = FUN_000eb924(gt_ptr_from_u32(object2->u32_18));
      distance = '\x01';
      if (mode != 0)
      {
        distance = '\0';
      }
      goto label_1;
    }
    state = object->s8_3a;
  }
  word = 2;
  if (state == '\x01')
  {
    if (distance == '\0')
    {
      word = 0xff;
    }
    object->u8_3a = word;
  }
  else
    if (state == '\x02')
  {
    if (distance != '\0')
    {
      (void) mode;
      goto label_2;
    }
    object->u8_3a = 0xff;
  }
  else
    if (state == (-1))
  {
    object->s8_3a = distance;
  }
  else
  {
    if (distance == '\0')
    {
      (void) mode;
      goto label_2;
    }
    object->u8_3a = 1;
  }
  (void) mode;
  label_2:
  aux_ptr = (void *) GT_LOAD_FN(Vcall_000ed588_3, GT_LOAD_P(Vtable_000ed588_ptr, object_ptr->ptr_0)->ptr_3c)(object_ptr);

  ratio_f = gt_fpu_from_bits(*aux_ptr);
  item_ptr = (void *) GT_LOAD_FN(Vcall_000ed588_3, GT_LOAD_P(Vtable_000ed588_ptr, object_ptr->ptr_0)->ptr_3c)(object_ptr);
  object->f32_4 = GenBitsF32((u32) item_ptr->u32_4);
  value_f = (float) FUN_003459b8(ratio_f);
  FUN_2e56_003458ac(object->f32_4, &object->f32_8, &object->f32_c);
  object->f32_c = GenMulF(value_f, (float) object->f32_c);
  object->f32_8 = GenMulF((float) object->f32_8, GenNegF(value_f));
  FUN_000a044c(&frame.slot_40, object_ptr);
  frame.slot_38 = GenNegF(frame.slot_38);
  object->f32_10 = frame.slot_40;
  object->f32_14 = frame.slot_38;
  ratio_f = FUN_00345d7c(GenAddF(GenAddF(GenMulF(frame.slot_40, frame.slot_40), GenMulF(frame.slot_38, frame.slot_38)), GenMulF(frame.slot_3c, frame.slot_3c)));
  object->f32_18 = ratio_f;
  FUN_000a0630(object_ptr);
  object_ptr = GT_LOAD_P(LocalView_p3_alclean_03_000ed588_ptr, object2->ptr_4);
  ratio_f = GT_LOAD_FN(Vcall_000ed588_4, GT_LOAD_P(Vtable_000ed588_ptr, object_ptr->ptr_0)->ptr_14)(object_ptr);
  scale_f = object->f32_0;
  item_ptr = (void *) GT_LOAD_FN(Vcall_000ed588_5, GT_LOAD_P(Vtable_000ed588_ptr, object_ptr->ptr_0)->ptr_18)(object_ptr, 6);
  if (item_ptr == 0)
  {
    distance = object->u8_36;
  }
  else
  {
    FUN_c4f7_000c10b8(&frame.slot_40, object_ptr, 6);
    offset = FUN_000c10d4(scale_f, ratio_f, &frame.slot_40, (s32) object->s16_1c);
    mode = offset + (-1);
    object->s16_1c = offset;
    if (mode < 0)
    {
      mode = (s32) gt_fpu_bits(frame.slot_40) + (-1);
    }
    ratio_f = FUN_000ed000(scale_f, mode, object_ptr, 6);
    object->f32_20 = ratio_f;
    distance = object->u8_36;
  }
  if (distance == '\0')
  {
    distance = object->u8_37;
  }
  else
  {
    object->u8_36 = distance + (-1);
    if (distance == '\x01')
    {
      object->u16_34 = 0xffff;
      object->u16_32 = 0;
      object->u16_30 = 0;
    }
    distance = object->u8_37;
  }
  if (distance == '\0')
  {
    distance = object->u8_3c;
  }
  else
  {
    object->u8_37 = distance + (-1);
    if (distance == '\x01')
    {
      object->u16_38 = 0;
    }
    else
    {
      object->u16_38 = object->u16_38 + 1;
    }
    distance = object->u8_3c;
  }
  if (distance != '\0')
  {
    object->u8_3c = distance + (-1);
  }
  return;
}
