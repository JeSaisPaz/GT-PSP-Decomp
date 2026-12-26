/* GT PSP EBOOT 0x00229ed0 - leaf helper */
#include "gen_save_22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_22_00229ed0(GenObj_save_22_arg0_a31912 *object)
{
  void *handle;
  gen_callee_2c3490_00272acc(object);
  GT_STORE_P(object->f_0 , gen_tbl_004ba590);
  if (GT_LOAD_P(void, gen_ptr_004f2648) == 0)
  {
    handle = gen_callee_0c0786_0035e344(8);
    gen_callee_32e106_00306cdc(handle);
    gen_u8_004f264c = 1;
    GT_STORE_P(gen_ptr_004f2648 , handle);
  }
  return;
}
