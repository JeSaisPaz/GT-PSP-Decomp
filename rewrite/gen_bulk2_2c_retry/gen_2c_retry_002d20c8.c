/* GT PSP EBOOT 0x002d20c8 - leaf helper */
#include "gen_bulk2_2c_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_2c_retry_002d20c8(GenObj_2c_retry_arg0_881958 *value)
{
  if (value->f_24 != 0)
  {
    gen_callee_150412_002b5cb0();
    gen_callee_e93e03_002b75f0(GT_LOAD_P(void, value->f_24_ptr));
    gen_callee_e50d24_002b5cfc();
    GT_STORE_P(value->f_24_ptr , 0);
  }
  return;
}
