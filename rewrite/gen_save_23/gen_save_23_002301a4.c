/* GT PSP EBOOT 0x002301a4 - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_23_002301a4(GenObj_save_23_arg0_8995a3 *value)
{
  GenFrame_002301a4 frame;
  void *handle;
  if (GT_LOAD_P(u32, value->f_14) != 0)
  {
    gen_callee_ae27dd_0032a28c(GT_LOAD_P(u32, value->f_14));
  }
  frame.f_1c = value->f_18;
  frame.f_14 = value->f_1c;
  GT_STORE_P(frame.f_20 , (void *) gen_func_002300dc);
  frame.f_18 = 0;
  handle = gen_callee_8b0036_0032a7dc(&frame.f_20, &frame.f_18, value->f_20);
  GT_STORE_P(value->f_14_ptr1 , handle);
  return;
}
