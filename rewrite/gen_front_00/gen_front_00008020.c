/* GT PSP EBOOT 0x00008020 - leaf helper */
#include "gen_front_00.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_00008020(GenObj_front_arg0_854972 *value)
{
  GenFrame_00008020 frame;
  gen_callee_003304e0(gt_u32_from_ptr(value));
  gen_callee_00272aac(&frame.f_20, gen_arrs32_004f2ed8);
  if ((((void *) value) + 0x208) != (&frame.f_20))
  {
    gen_callee2_00257ad8(((void *) value) + 0x208, frame.f_20);
  }
  gen_callee2_002579ec(&frame.f_20);
  value->f_200 = 0;
  frame.f_1c = 0;
  frame.f_18 = 0;
  gen_callee_0006524c(((void *) value) + 0x30, &frame.f_1c);
  gen_callee_000651d8(((void *) value) + 0x30);
  return gen_callee2_0033057c(value);
}
