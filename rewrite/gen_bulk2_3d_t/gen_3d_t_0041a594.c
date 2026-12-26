/* GT PSP EBOOT 0x0041a594 - leaf helper */
#include "gen_bulk2_3d_t.h"

u32 gen_3d_t_0041a594(GenObj_3d_t_arg0_907199 *value)
{
  u32 state;
  GenObj_3d_t_0041a594_ptr *entry;
  u32 state2;
  entry = GT_LOAD_P(GenObj_3d_t_0041a594_ptr, value->f_8);
  state2 = value->f_10;
  if (entry == 0)
  {
    gen_callee_00257b7c(gen_str_004abb14);
  }
  state = GT_LOAD_FN(GenVfn_0041a594_1, GT_LOAD_P(GenVt_0041a594_ptr, entry->f_0)->f_7c)(entry);
  return (u8) (state2 < state);
}
