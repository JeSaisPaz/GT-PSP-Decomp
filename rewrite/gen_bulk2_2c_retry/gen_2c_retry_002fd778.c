/* GT PSP EBOOT 0x002fd778 - leaf helper */
#include "gen_bulk2_2c_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_2c_retry_002fd778(GenObj_2c_retry_arg0_d08c66 *object, s32 value2)
{
  GenFrame_002fd778 frame;
  void *handle;
  GenObj_2c_retry_002fd778_tmp2 *entry;
  entry = ((void *) GT_LOAD_P(GenObj_2c_retry_002fd778_tmp2, object->f_0)) + (value2 * 0xf0);
  if ((entry->f_e2 & 0x80) == 0)
  {
    frame.f_20[0] = value2;
    handle = gen_callee_905cc2_00442e38(GT_LOAD_P(s16, object->f_2c), GT_LOAD_P(s16, object->f_30), frame.f_20);
    if (handle != GT_LOAD_P(s16, object->f_30))
    {
      gen_callee_eefefc_00442ddc(&object->f_2c, handle);
    }
    entry->f_e2 = entry->f_e2 | 0x80;
  }
  return;
}
