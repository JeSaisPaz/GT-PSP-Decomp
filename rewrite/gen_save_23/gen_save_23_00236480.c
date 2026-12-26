/* GT PSP EBOOT 0x00236480 - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_23_00236480(float fvalue, GenObj_save_23_arg0_6eb385 *value)
{
  void *handle;
  handle = (void *) GT_LOAD_P(void, value->f_18_ptr);
  if (handle == 0)
  {
    return;
  }
  value->f_18 = 0;
  gen_callee_111a15_002b8c48(handle, fvalue, 0.0f);
  return;
}
