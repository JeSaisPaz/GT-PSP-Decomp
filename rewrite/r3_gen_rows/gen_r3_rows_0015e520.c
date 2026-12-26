/* GT PSP EBOOT 0x0015e520 - leaf helper */
#include "r3_gen_rows.h"

void gen_r3_rows_0015e520(GenObj_r3_rows_arg0_8d5dec *object)
{
  s32 state;
  GenObj_r3_rows_0015e520_tmp2 *entry;
  void *handle;
  void *handle2;
  entry = GT_LOAD_P(GenObj_r3_rows_0015e520_tmp2, object->f_0);
  handle = ((void *) entry) + 0x6c;
  if (entry != 0)
  {
    gen_callee_00330888(handle);
    state = gen_callee_003291a8(((void *) entry) + 8);
    if (state != entry->f_68)
    {
      gen_callee_00330b2c(handle);
    }
    gen_callee_00330b24(handle);
  }
  entry = GT_LOAD_P(GenObj_r3_rows_0015e520_tmp2, object->f_8);
  handle2 = ((void *) entry) + 0x40;
  if (entry == 0)
  {
    return;
  }
  gen_callee_00330888(handle2);
  state = gen_callee_003dfb38(((void *) entry) + 8, 0x80);
  if (state != entry->f_3c)
  {
    gen_callee_00330b2c(handle2);
  }
  gen_callee_00330b24(handle2);
  return;
}
