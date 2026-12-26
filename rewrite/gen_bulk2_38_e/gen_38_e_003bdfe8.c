/* GT PSP EBOOT 0x003bdfe8 - leaf helper */
#include "gen_bulk2_38_e.h"

void gen_38_e_003bdfe8(GenObj_38_e_arg0_9c1d7e *value)
{
  s32 state;
  GenObj_38_e_003bdfe8_tmp2 *entry;
  u32 result;
  void *handle;
  entry = GT_LOAD_P(GenObj_38_e_003bdfe8_tmp2, value->f_10);
  result = value->f_c;
  handle = ((void *) entry) + 0x6c;
  gen_callee_00330888(handle);
  gen_callee_00328e7c(((void *) entry) + 8, result);
  state = gen_callee_003291a8(((void *) entry) + 8);
  if (state == entry->f_68)
  {
    gen_callee_00330ca0(handle);
  }
  gen_callee_00330b24(handle);
  gen_callee_003baa18(((void *) GT_LOAD_P(GenObj_38_e_003bdfe8_tmp2, value->f_10)) + 0x98, entry);
  return;
}
