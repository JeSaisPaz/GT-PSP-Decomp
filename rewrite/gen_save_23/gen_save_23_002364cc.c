/* GT PSP EBOOT 0x002364cc - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_23_002364cc(float fvalue, GenObj_save_23_arg1_a4e771 *value2)
{
  void *handle;
  if (!((0.0f) < (fvalue)))
  {
    handle = (void *) GT_LOAD_P(void, value2->f_18_ptr);
    if (handle != 0)
    {
      value2->f_18 = 0;
      gen_callee_fec78a_002b8c1c(handle);
    }
    value2->f_2c = 0;
    return;
  }
  gen_callee_82b1bf_00236480(fvalue, value2);
  return;
}
