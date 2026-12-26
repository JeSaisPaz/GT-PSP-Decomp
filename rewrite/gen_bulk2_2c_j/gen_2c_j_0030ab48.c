/* GT PSP EBOOT 0x0030ab48 - leaf helper */
#include "gen_bulk2_2c_j.h"

u32 gen_2c_j_0030ab48(u32 value, u32 value2, u32 value3)
{
  GenFrame_0030ab48 frame;
  GenObj_2c_j_0030ab48_ptr *entry;
  u32 result;
  gen_callee_0030a0cc(frame.f_110);
  entry = gen_callee_0030aa48(frame.f_110, value);
  result = 0;
  if (entry != 0)
  {
    result = gen_callee_00309d50(entry, value2, value3);
    GT_LOAD_FN(GenVfn_0030ab48_1, GT_LOAD_P(GenVt_0030ab48_ptr, entry->f_0)->f_c)(entry, 1);
    GT_LOAD_FN(GenVfn_0030ab48_2, GT_LOAD_P(GenVt_0030ab48_ptr, entry->f_0)->f_10)(entry);
    gen_callee_0030aa58(entry);
  }
  gen_callee_00309df0(frame.f_110);
  return result;
}
