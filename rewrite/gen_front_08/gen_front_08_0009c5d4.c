/* GT PSP EBOOT 0x0009c5d4 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_0009c5d4(GenObj_front_08_arg0_1dbbe4 *value, GenObj_front_08_arg1_dcc0bc *object2)
{
  GenFrame_0009c5d4 frame;
  gen_callee_b045d0_0034bc34(value->f_14, &frame.f_20, GT_LOAD_P(void, value->f_8), GT_LOAD_P(void, value->f_c));
  object2->f_4 = GenBitsF32((u32) frame.f_1c);
  object2->f_0 = GenBitsF32((u32) frame.f_20);
  object2->f_c = GenBitsF32((u32) frame.f_14);
  object2->f_8 = GenBitsF32((u32) frame.f_18);
  return;
}
