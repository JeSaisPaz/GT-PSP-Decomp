/* GT PSP EBOOT 0x0022a6d4 - leaf helper */
#include "gen_save_22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_22_0022a6d4(u32 value, u32 value2, s32 value3, u32 value4)
{
  GenFrame_0022a6d4 frame;
  void *handle;
  (void) value;
  (void) value2;
  if (0 < value3)
  {
    gen_callee_539597_002409b8(frame.f_20, value4);
    handle = gen_callee_9adaf2_0030580c(GT_LOAD_P(void, gen_ptr_004f2648));
    if (GT_LOAD_P(GenObj_save_22_GenObjNest_0022a6d4_1, frame.f_20[0]) == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a8380);
    }
    gen_callee_cd8f43_003049bc(handle, GT_LOAD_P(GenObj_save_22_GenObjNest_0022a6d4_1, frame.f_20[0])->f_14);
    gen_callee_3403e7_002579ec(frame.f_20);
  }
  return;
}
