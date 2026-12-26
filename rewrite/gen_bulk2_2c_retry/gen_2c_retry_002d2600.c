/* GT PSP EBOOT 0x002d2600 - leaf helper */
#include "gen_bulk2_2c_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_2c_retry_002d2600(u32 value, GenObj_2c_retry_arg1_cd63f9 *object2, u32 value3, u32 value4)
{
  GenFrame_002d2600 frame;
  volatile u8 gt_stack_pad[8];
  (void) gt_stack_pad[0];
  s32 state;
  (void) value;
  (void) value3;
  object2->f_0 = 0;
  state = gen_callee_38de3c_002b8430(value4, &frame.f_20, frame.f_1c);
  if (state != 0)
  {
    object2->f_4 = (frame.f_1c[0] << 1) | 1;
    object2->f_0 = frame.f_20;
  }
  return (u8) (state != 0);
}
