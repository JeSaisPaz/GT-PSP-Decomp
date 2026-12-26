/* GT PSP EBOOT 0x0023d8cc - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void *gen_save_23_0023d8cc(void *value, s32 value2, GenObj_save_23_arg2_56104f *object3)
{
  GenFrame_0023d8cc frame;
  s32 offset;
  s32 state;
  GenObj_save_23_0023d8cc_ptr *entry;
  entry = GT_LOAD_P(GenObj_save_23_0023d8cc_ptr, object3->f_0);
  if (entry == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004a9b98);
  }
  GT_LOAD_FN(GenVfn_0023d8cc_1, GT_LOAD_P(GenVt_0023d8cc_ptr, entry->f_0)->f_c)(frame.f_28, entry);
  offset = gen_callee_02063f_00417d3c(value2 + 0x14, frame.f_28);
  if (((GT_LOAD_P(u8, frame.f_28[0]) + (-0xc)) != gen_arru8_00570fd0) && ((state = gen_callee_fd4175_0035c804(GT_LOAD_P(u8, frame.f_28[0]) + (-4), 0xffffffff), state < 1)))
  {
    gen_callee_dfb6e0_0038142c(GT_LOAD_P(u8, frame.f_28[0]) + (-0xc), frame.f_30);
  }
  if (offset == (value2 + 0x18))
  {
    gen_callee_5f4ee6_0023cc34(frame.f_2c, gen_arrs32_004f2ed8);
    gen_callee_fdebd6_00272abc(value, frame.f_2c);
    gen_callee_3403e7_002579ec(frame.f_2c);
  }
  else
  {
    gen_callee_861a84_00272abc(value, offset + 0x14);
  }
  return value;
}
