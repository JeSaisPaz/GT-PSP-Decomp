/* GT PSP EBOOT 0x002d2950 - leaf helper */
#include "gen_bulk2_2c_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_2c_retry_002d2950(GenObj_2c_retry_arg0_df295f *value)
{
  s32 state;
  if (value->f_94 == 0)
  {
    state = value->f_84;
  }
  else
  {
    gen_callee_d555aa_00360654(gt_ptr_from_u32(value->f_94));
    state = value->f_84;
  }
  if (state == 0)
  {
    state = value->f_74;
  }
  else
  {
    gen_callee_d555aa_00360654(gt_ptr_from_u32(state));
    state = value->f_74;
  }
  if (state == 0)
  {
    state = value->f_64;
  }
  else
  {
    gen_callee_d555aa_00360654(gt_ptr_from_u32(state));
    state = value->f_64;
  }
  if (state == 0)
  {
    state = value->f_54;
  }
  else
  {
    gen_callee_d555aa_00360654(gt_ptr_from_u32(state));
    state = value->f_54;
  }
  if (state == 0)
  {
    state = value->f_44;
  }
  else
  {
    gen_callee_d555aa_00360654(gt_ptr_from_u32(state));
    state = value->f_44;
  }
  if (state == 0)
  {
    state = value->f_34;
  }
  else
  {
    gen_callee_d555aa_00360654(gt_ptr_from_u32(state));
    state = value->f_34;
  }
  if (state != 0)
  {
    gen_callee_d555aa_00360654(gt_ptr_from_u32(state));
  }
  gen_callee_7b17bc_002d290c(((void *) value) + 8);
  return;
}
