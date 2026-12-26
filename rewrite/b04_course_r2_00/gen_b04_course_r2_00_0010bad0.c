/* GT PSP EBOOT 0x0010bad0 - leaf helper */
#include "b04_course_r2_00.h"
void gen_b04_course_r2_00_0010bad0(Arg0Object_a29f50 *value, void *value2, Arg2Object_ef34ac *object3, float fvalue4)
{
  Frame_0010bad0 frame;
  s32 state;
  s32 status;
  s32 mode;
  state = GT_LOAD_FN(Vcall_0010bad0_1, GT_LOAD_P(Vtable_0010bad0_object3, object3->ptr_0)->ptr_24)(object3, value2, object3, fvalue4);
  status = value->s32_80;
  value->s32_80 = state;
  if (value->s8_28 < '\0')
  {
    value->u8_28 = 0;
  }
  else
    if (state == status)
  {
    (void) state;
    goto label_1;
  }
  value->u8_28 = 0;
  value->u8_29 = 0xff;
  mode = GT_LOAD_FN(Vcall_0010bad0_1, GT_LOAD_P(Vtable_0010bad0_object3, object3->ptr_0)->ptr_60)(object3, 0, 0, 0.0f);
  if (mode != 4)
  {
    value->f32_14 = GenBitsF32((u32) 0x40a00000);
    value->f32_8 = GenBitsF32((u32) 0x3dcccccd);
    value->f32_10 = GenBitsF32((u32) 0x40a00000);
  }
  value->f32_c = GenBitsF32((u32) 0x3f800000);
  FUN_002b4720(value2, 0);
  (void) mode;
  label_1:
  GT_LOAD_FN(Vcall_0010bad0_2, GT_LOAD_P(Vtable_0010bad0_object3, object3->ptr_0)->ptr_10)(object3, frame.slot_40);

  FUN_002b4a28(value2, 0, frame.slot_40);
  GT_LOAD_FN(Vcall_0010bad0_2, GT_LOAD_P(Vtable_0010bad0_object3, object3->ptr_0)->ptr_14)(object3, frame.slot_34);
  FUN_002b4930(value2, 0, frame.slot_34);
  GT_LOAD_FN(Vcall_0010bad0_2, GT_LOAD_P(Vtable_0010bad0_object3, object3->ptr_0)->ptr_18)(object3, frame.slot_40);
  FUN_002b4a04(value2, 0, frame.slot_40);
  FUN_bd1b_002b497c(value->f32_8, value2, 0, 0);
  return;
}
