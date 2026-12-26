/* GT PSP EBOOT 0x0033c6a0 - leaf helper */
#include "gen_bulk2_2c_u_nt.h"

u32 gen_2c_u_nt_0033c6a0(GenObj_2c_u_nt_arg0_f5b0fc *value, u32 value2, u32 value3, u32 value4, u32 value5, float fvalue6, float fvalue7)
{
  (void) value3;
  (void) value4;
  s32 state;
  GenObj_2c_u_nt_0033c6a0_ptr *entry;
  u32 word;
  word = 0;
  entry = GT_LOAD_P(GenObj_2c_u_nt_0033c6a0_ptr, value->f_b0);
  if ((entry != 0) && (value->f_c0 < 0))
  {
    value->f_b8 = 0;
    state = GT_LOAD_FN(GenVfn_0033c6a0_1, GT_LOAD_P(GenVt_0033c6a0_ptr, entry->f_0)->f_44)(entry, value2, 1, 0, value5, fvalue6, fvalue7);
    word = 0;
    if (state < 0)
    {
      value->f_b8 = 1;
    }
    else
    {
      word = 1;
      value->f_c0 = state;
      value->f_ba = 0;
      value->f_b6 = 0;
    }
  }
  return word;
}
