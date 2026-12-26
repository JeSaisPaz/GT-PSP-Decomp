/* GT PSP EBOOT 0x0022a840 - leaf helper */
#include "gen_save_22.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_save_22_0022a840(GenObj_save_22_arg0_a31912 *object)
{
  void *handle;
  GT_STORE_P(object->f_0 , gen_tbl_004ba590);
  handle = GT_LOAD_P(void, gen_ptr_004f2648);
  if ((GT_LOAD_P(void, gen_ptr_004f2648) != 0) && (gen_u8_004f264c != '\0'))
  {
    gen_callee_c6c7f8_003057ac(GT_LOAD_P(void, gen_ptr_004f2648));
    gen_callee_b738e8_00360654(handle);
    GT_STORE_P(gen_ptr_004f2648 , 0);
    gen_u8_004f264c = '\0';
  }
  gen_callee_cf9bd4_002740b0(object);
  return gen_callee_5f5d22_00257c54(object, 0x14, 4);
}
