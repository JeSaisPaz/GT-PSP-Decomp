/* GT PSP EBOOT 0x00233510 - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_23_00233510(u32 value, u32 value2, s32 value3, GenObj_save_23_arg3_638425 *object4)
{
  GenFrame_00233510 frame;
  s32 state;
  GenObj_save_23_00233510_ptr *entry;
  (void) value;
  (void) value2;
  if (0 < value3)
  {
    gen_callee_432c7e_00232fd0(frame.f_28, gt_ptr_from_u32(value2));
    if (frame.f_28[0] == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a90cc);
    }
    entry = GT_LOAD_P(GenObj_save_23_00233510_ptr, object4->f_0);
    if (entry == 0)
    {
      gen_callee_c7890d_00257b7c(gen_str_004a90c4);
    }
    GT_LOAD_FN(GenVfn_00233510_1, GT_LOAD_P(GenVt_00233510_ptr, entry->f_0)->f_c)(&frame.f_2c, entry);
    gen_callee_754f58_00232e44(frame.f_28[0], &frame.f_2c);
    if (((GT_LOAD_P(u8, frame.f_2c) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_2c) + (-4), 0xffffffff), state < 1)))
    {
      gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_2c) + (-0xc), frame.f_30);
    }
    gen_callee_5725f3_002579ec(frame.f_28);
  }
  return;
}
