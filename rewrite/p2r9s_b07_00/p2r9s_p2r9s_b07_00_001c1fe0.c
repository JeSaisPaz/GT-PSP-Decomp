/* GT PSP EBOOT 0x001c1fe0 - leaf helper */
#include "p2r9s_b07_00.h"
void p2r9s_p2r9s_b07_00_001c1fe0(Arg0Object_030ae2 *value, s32 value2, u32 value3, void *value4, void *value5, u32 value6)
{
  Frame_001c1fe0 frame;
  u32 result;
  LocalView_p2r9s_b07_00_001c1fe0_ptr *object_ptr;
  LocalView_p2r9s_b07_00_001c1fe0_tmp2 *item_ptr;
  u16 *aux_ptr;
  float value_f;
  float scale_f;
  u32 pos;
  if ((-1) < value2)
  {
    if ((value5 == 0) || (value->u8_118 == '\0'))
    {
      FUN_00350fb8(2);
      FUN_00355838();
      pos = FUN_001a4b20(value);
      scale_f = FUN_001a4bf4(value);
      FUN_0034f978(scale_f, value2, gt_ptr_from_u32(pos), value3, value4, value5, gt_ptr_from_u32(value6));
    }
    else
      if (value->s8_152 == '\x01')
    {
      frame.slot_f4 = gen_data_00488c60;
      frame.slot_f8 = gen_data_00488c5c;
      frame.slot_fc = gen_data_00488c58;
      GT_STORE_P(frame.slot_100 , (void *) GT_LOAD_P(void, gen_ptr_00488c54));
      value_f = FUN_001a4bf4(value);
      result = FUN_00160254(value_f, ((void *) value) + 0x160);
      FUN_00354874(100);
      FUN_00353744(0, 0xff000000);
      FUN_00353750(3, 1);
      FUN_00354874(0x65);
      FUN_00353820(0x65, 0, 0xff000000);
      FUN_00353820(0x65, 1, 0xff000000);
      FUN_00353820(0x65, 4, 0xffffffff);
      FUN_00353ab8(0x65, 0xd, &frame.slot_100);
      FUN_0035330c(1, 1, result & 0xff000000);
      FUN_0035330c(1, 4, result);
      FUN_003532c8(0.0f, 1);
      FUN_00354874(2);
      FUN_001a4c40(value, 0);
      FUN_001c1148(value, value2, value3, value4, value5);
      FUN_00350fb8(2);
      FUN_00353750(3, 0);
      FUN_00350fb8(0x65);
      FUN_00350fb8(100);
    }
    else
    {
      FUN_00354874(2);
      FUN_001a4c40(value, 0);
      if ((0.0f < value->f32_170) || (0.0f < value->f32_174))
      {
        object_ptr = (void *) FUN_002f6a04();
        FUN_002f74b4(&frame.slot_100);
        FUN_002f6d8c(&frame.slot_100, 0x40, 1, 2, 0, 0);
        FUN_002f65c0(&frame.slot_100, 0, 0, 0, 0, 0.0f, 0.0f, 0);
        item_ptr = (void *) FUN_002f6a78(&frame.slot_100, 0);
        item_ptr->u32_c = 0x3f800000;
        item_ptr->u32_8 = 0x3f800000;
        FUN_0034e578(item_ptr);
        aux_ptr = (void *) ((__INTPTR_TYPE__) ((u32 (*)(void *, u32, u32, u32, u32)) ((__INTPTR_TYPE__) (GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9s_b07_00_001c1fe0_tmp2, frame.slot_100)->voidptr_48))))(&frame.slot_100, 0, 0, 0, 0));
        item_ptr = 0;
        do
        {
          item_ptr = ((void *) item_ptr) + 1;
          *aux_ptr = 0xffff;
          aux_ptr = (u16 *) (((u8 *) aux_ptr) + 2);
        }
        while (item_ptr != ((void *) ((__INTPTR_TYPE__) 0x40)));
        FUN_00351b90();
        GT_LOAD_FN(Vcall_001c1fe0_1, GT_LOAD_P(Vtable_001c1fe0_ptr, object_ptr->ptr_0)->ptr_18)(object_ptr);
        FUN_00353de8(0xffffffff);
        FUN_001c0810(value, value->u32_184);
        FUN_00351aac(2, 0x8000);
        FUN_001c1394(0, 0.0f, GenBitsF32((u32) 0x42c80000), 100.0f, 0, 0.0f, GenBitsF32((u32) 0x42800000), 1.0f);
        FUN_002f70f8(&frame.slot_100, 0.0f);
      }
      else
      {
        FUN_00355838();
        pos = FUN_001a4b20(value);
        scale_f = FUN_001a4bf4(value);
        FUN_0034f978(scale_f, value2, gt_ptr_from_u32(pos), value3, value4, value5, gt_ptr_from_u32(value6));
      }
      FUN_00350fb8(2);
    }
  }
  return;
}
