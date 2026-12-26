/* GT PSP EBOOT 0x0035a1dc - leaf helper */
#include "gen_bulk2_33_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_33_retry_0035a1dc(GenObj_33_retry_arg0_9eba0d *object)
{
  u32 result;
  GT_STORE_P(object->f_0 , 0);
  gen_callee_3ca7ad_00359e48();
  gen_data_0056a134 = gen_callee_e87c0d_00476888();
  gen_callee_112589_0035c85c(GT_LOAD_P(void, gen_ptr_0056a120), 1);
  result = gen_data_0056a134;
  GT_STORE_P(object->f_0 , GT_LOAD_P(void, gen_ptr_0056a120));
  gen_callee_718ede_004768a8(result);
  return;
}
