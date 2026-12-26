/* GT PSP EBOOT 0x00025604 - leaf helper */
#include "gen_front_02.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front02_00025604(void *value)
{
  gen_callee_003304e0(gen_arru8_004deb64);
  if (value != 0)
  {
    gen_callee2_00257a08(value);
  }
  if (GT_LOAD_P(void, gen_ptr_004deb5c) != 0)
  {
    gen_callee2_00257930(GT_LOAD_P(void, gen_ptr_004deb5c));
  }
  GT_STORE_P(gen_ptr_004deb5c , value);
  gen_callee_0033057c(gen_arru8_004deb64);
  return;
}
