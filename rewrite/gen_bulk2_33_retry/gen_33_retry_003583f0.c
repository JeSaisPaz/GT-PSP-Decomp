/* GT PSP EBOOT 0x003583f0 - leaf helper */
#include "gen_bulk2_33_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_33_retry_003583f0(GenObj_33_retry_arg1_8b3fb7 *object, GenObj_33_retry_arg1_8b3fb7 *object2)
{
  void *handle;
  handle = GT_LOAD_P(void, object2->f_0);
  GT_STORE_P(object->f_0_ptr1 , handle);
  return gen_callee_112589_0035c85c(handle, 1);
}
