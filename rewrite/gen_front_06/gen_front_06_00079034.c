/* GT PSP EBOOT 0x00079034 - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_06_00079034(GenObj_front_06_arg0_9bd7fa *object)
{
  void *handle;
  handle = gen_callee_d38150_0007889c(0x3fc);
  GT_STORE_P(object->f_0_ptr1 , handle);
  if (handle != 0)
  {
    gen_callee_226e02_00078da4(handle);
  }
  GT_STORE_P(object->f_4_ptr1 , handle);
  return;
}
