/* GT PSP EBOOT 0x00229de4 - leaf helper */
#include "gen_save_22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_22_00229de4(void *value)
{
  void *handle;
  handle = GT_LOAD_P(void, gen_ptr_004f2648);
  if ((GT_LOAD_P(void, gen_ptr_004f2648) != 0) && (gen_u8_004f264c != '\0'))
  {
    gen_callee_c6c7f8_003057ac(GT_LOAD_P(void, gen_ptr_004f2648));
    gen_callee_b738e8_00360654(handle);
  }
  GT_STORE_P(gen_ptr_004f2648 , value);
  gen_u8_004f264c = 0;
  return;
}
