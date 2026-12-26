/* GT PSP EBOOT 0x00311ebc - leaf helper */
#include "gen_bulk2_2c_k.h"

s32 *gen_2c_k_00311ebc(u32 value)
{
  GenObj_2c_k_00311ebc_ptr *entry;
  s32 state;
  s32 *handle;
  entry = gen_callee_0035e344(0x138);
  gen_callee_00311c84(entry);
  state = gen_callee2_0030aa48(entry, value);
  handle = (void *) entry;
  if (state == 0)
  {
    if (entry != 0)
    {
      handle = 0;
      GT_LOAD_FN(GenVfn_00311ebc_1, GT_LOAD_P(GenVt_00311ebc_ptr, entry->f_0)->f_4)(entry);
    }
  }
  else
  {
    entry->f_30 = (s32) gt_u32_from_ptr((const void *)gen_func_00311ac8);
    entry->f_68 = 1;
    entry->f_34 = 0;
  }
  return handle;
}
