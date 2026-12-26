/* GT PSP EBOOT 0x00230f08 - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_save_23_00230f08(GenObj_save_23_arg0_6216ce *value)
{
  s32 state;
  state = value->f_18;
  if (state == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a8ec8);
  }
  return (u8) (gen_callee_5d3216_00236788(gt_ptr_from_u32(state)));
}
