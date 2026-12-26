/* GT PSP EBOOT 0x001b5794 - leaf helper */
#include "gen_c2r3_sample.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

u32 fn_str_mnodegroup_001b5794(u32 *object, void *object2)
{
  GenFrame_001b5794 frame;
  gen_callee_001b5660(frame.f_28, object2);
  if (GT_LOAD_P(GenObj_c2r3_sample_GenObjNest_001b5794_1, frame.f_28[0]) == 0)
  {
    gen_callee_00257b7c(gen_str_004a1b6c);
  }
  frame.f_30 = GT_LOAD_P(GenObj_c2r3_sample_GenObjNest_001b5794_1, frame.f_28[0])->f_70;
  gen_callee_00272aac(&frame.f_2c, &frame.f_30);
  if (object != (&frame.f_2c))
  {
    gen_callee3_00257ad8(object, frame.f_2c);
  }
  gen_callee_002579ec(&frame.f_2c);
  return gen_callee_002579ec(frame.f_28);
}
