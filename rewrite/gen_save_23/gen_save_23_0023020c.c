/* GT PSP EBOOT 0x0023020c - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_23_0023020c(GenObj_save_23_arg0_4d9e03 *value)
{
  void *handle;
  handle = GT_LOAD_P(void, value->f_14);
  if (handle == 0)
  {
    gen_callee_7a4516_002301a4(value);
    handle = GT_LOAD_P(void, value->f_14);
  }
  gen_callee_b83e64_0032a214(handle);
  return;
}
