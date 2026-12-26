/* GT PSP EBOOT 0x0037431c - leaf helper */
#include "gen_bulk2_33_i.h"

s32 gen_33_i_0037431c(GenObj_33_i_arg0_73a2c4 *value)
{
  s16 word;
  GenObj_33_i_0037431c_tmp *entry;
  void *handle;
  entry = gen_callee_003756c4();
  if (entry->f_38 == 0)
  {
    handle = gen_callee_003756c4();
    gen_callee_00374430(handle);
    word = value->f_e;
  }
  else
  {
    word = value->f_e;
  }
  return (s32) word;
}
