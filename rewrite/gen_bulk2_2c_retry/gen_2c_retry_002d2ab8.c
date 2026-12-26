/* GT PSP EBOOT 0x002d2ab8 - leaf helper */
#include "gen_bulk2_2c_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_2c_retry_002d2ab8(GenObj_2c_retry_arg0_1309ff *object, u32 value2, u16 value3)
{
  GenFrame_002d2ab8 frame;
  volatile u8 gt_stack_pad[16];
  (void) gt_stack_pad[0];
  s32 offset;
  s32 offset2;
  object->f_6 = value3;
  object->f_0 = GenBitsF32((u32) 0x3f800000);
  object->f_4 = (s16) value2;
  gen_callee_c534b9_002d2854(((void *) object) + 8, 0x38, value2);
  object->f_34 = 0;
  object->f_38 = 0;
  object->f_3c = 0;
  if (0x1fffffff < value2)
  {
    gen_callee_dcacf4_003569c8();
  }
  offset2 = value2 * 8;
  offset = gen_callee_be4eff_0035e344(offset2);
  object->f_3c = offset + offset2;
  object->f_34 = offset;
  object->f_38 = offset;
  frame.f_24 = 0;
  frame.f_28 = 0;
  gen_callee_4d2513_0043a1cc(offset, value2, &frame.f_28, frame.f_30);
  object->f_38 = offset2 + object->f_34;
  gen_callee_129745_00326e10(((void *) object) + 0x40, value2);
  gen_callee_129745_00326e10(((void *) object) + 0x50, value2);
  gen_callee_129745_00326e10(((void *) object) + 0x60, value2);
  gen_callee_129745_00326e10(((void *) object) + 0x70, value2);
  gen_callee_129745_00326e10(((void *) object) + 0x80, value2);
  gen_callee_66cdb3_00326e10(((void *) object) + 144, value2);
  return;
}
