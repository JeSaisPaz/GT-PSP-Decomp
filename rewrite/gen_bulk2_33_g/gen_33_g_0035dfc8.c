/* GT PSP EBOOT 0x0035dfc8 - leaf helper */
#include "gen_bulk2_33_g.h"

void gen_33_g_0035dfc8(GenObj_33_g_arg0_fbe721 *object)
{
  GenObj_33_g_0035dfc8_tmp *entry;
  void *handle;
  if (object == 0)
  {
    return;
  }
  entry = GT_LOAD_P(GenObj_33_g_0035dfc8_tmp, object->f_0);
  while (entry != 0)
  {
    handle = GT_LOAD_P(void, entry->f_10);
    gen_callee_0036f3f0(((void *) entry) + 0x30);
    entry = handle;
  }

  gen_callee2_00331254(object);
  return;
}
