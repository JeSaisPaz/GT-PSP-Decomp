/* GT PSP EBOOT 0x003aaebc - leaf helper */
#include "gen_bulk2_38_c_nt.h"

u32 gen_38_c_nt_003aaebc(GenObj_38_c_nt_arg0_a1a4e3 *value)
{
  s32 state;
  GenObj_38_c_nt_003aaebc_tmp2 *entry;
  u32 result;
  void *handle;
  entry = GT_LOAD_P(GenObj_38_c_nt_003aaebc_tmp2, value->f_10);
  result = value->f_c;
  handle = ((void *) entry) + 0x6c;
  gen_callee_00330888(handle);
  gen_callee_00328e7c(((void *) entry) + 8, result);
  state = gen_callee_003291a8(((void *) entry) + 8);
  if (state == entry->f_68)
  {
    gen_callee_00330ca0(handle);
  }
  return gen_callee_00330b24(handle);
}
