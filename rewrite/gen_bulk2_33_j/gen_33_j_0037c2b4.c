/* GT PSP EBOOT 0x0037c2b4 - leaf helper */
#include "gen_bulk2_33_j.h"

s32 gen_33_j_0037c2b4(void *value, void *value2, void *value3)
{
  GenObj_33_j_0037c2b4_tmp *entry;
  void *handle;
  entry = gen_callee_003756c4();
  if (entry->f_38 == 0)
  {
    handle = gen_callee_003756c4();
    gen_callee_00374430(handle);
  }
  handle = gen_callee_003756c4();
  return gen_callee_0037b220(handle, value, value2, value3);
}
