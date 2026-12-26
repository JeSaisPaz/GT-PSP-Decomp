/* GT PSP EBOOT 0x002fb62c - leaf helper */
#include "p2r9g_b11_01.h"
#include "../include/gt_fpu.h"
void p2r9g_p2r9g_b11_01_002fb62c(float fvalue, Arg1Object_998445 *value2, u32 value3)
{
  u32 value = gt_fpu_bits(fvalue);
  Frame_002fb62c frame;
  LocalView_p2r9g_b11_01_002fb62c_ptr *object_ptr;
  LocalView_p2r9g_b11_01_002fb62c_tmp *item_ptr;
  float value_f;
  u64 result;
  value_f = GT_LOAD_P(LocalView_p2r9g_b11_01_NestedView_002fb62c_1, value2->ptr_d8)->f32_60;
  if (value_f != 0.0f)
  {
    frame.slot_90 = FUN_00441e40(value_f, &value2->u32_80);
    frame.slot_50 = frame.slot_90;
    frame.slot_88 = FUN_00441fb8(&frame.slot_90, value3);
    frame.slot_50 = frame.slot_88;
    frame.slot_80 = FUN_00441dc0(gt_fpu_from_bits(value), &frame.slot_88);
    object_ptr = (LocalView_p2r9g_b11_01_002fb62c_ptr *) ((__INTPTR_TYPE__) (((u64) frame.slot_80) >> 0x20));
    item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b11_01_002fb62c_tmp, object_ptr->ptr_0);
    frame.slot_50 = frame.slot_80;
    FUN_6769_00442718(frame.slot_60, item_ptr, GT_LOAD_P(void, item_ptr->voidptr_4));
    FUN_6769_003aa2fc(frame.slot_6c, frame.slot_60, GT_LOAD_P(void, object_ptr->voidptr_4));
    FUN_b23f_00442718(frame.slot_78, &frame.slot_80, frame.slot_6c);
    FUN_00442508(((void *) value2) + 0x38, frame.slot_78);
    frame.slot_98 = FUN_2f08_00441e40(gt_fpu_from_bits(value), &value2->u32_8c);
    frame.slot_50 = frame.slot_98;
    FUN_c4f7_00442718(frame.slot_60, &frame.slot_98, (s32) (((u64) frame.slot_98) >> 0x20));
    FUN_00442508(((void *) value2) + 0x44, frame.slot_60);
    result = FUN_00441e2c(((void *) value2) + 0x5c, ((void *) value2) + 0x44);
    frame.slot_50 = result;
    FUN_2d65_004428e4((Arg1Object_998445 *) (((u8 *) value2) + 0x50), (s32) result, (s32) (((u64) result) >> 0x20));
    value2->u32_80 = 0;
    value2->u32_88 = 0;
    value2->u32_84 = 0;
    value2->u32_8c = 0;
    value2->u32_94 = 0;
    value2->u32_90 = 0;
  }
  return;
}
