/* GT PSP EBOOT 0x0026596c - leaf helper */
#include "r5_up22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

u32 r5_up22_0026596c(GenObj_up22_arg0_ada31b *value)
{
  GenFrame_0026596c frame;
  frame.f_20[0] = 0;
  return (u8) (gen_callee_dbcced_fix554a7e_0029bb90(gt_ptr_from_u32(GT_LOAD_P(GenObj_up22_GenObjNest_0026596c_1, value->f_14)->f_4), frame.f_20));
}
