/* GT PSP EBOOT 0x002366fc - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_23_002366fc(GenObj_save_23_arg0_352c4b *value)
{
  if (value->f_14 != 0)
  {
    gen_callee_ea7c2a_002364cc(0.0f, value);
    gen_callee_215dc6_002b892c(GT_LOAD_P(void, value->f_14_ptr));
    GT_STORE_P(value->f_14_ptr , 0);
  }
  return;
}
