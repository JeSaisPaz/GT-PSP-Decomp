/* GT PSP EBOOT 0x003591e0 - leaf helper */
#include "gen_bulk2_33_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

GenObj_33_retry_arg1_eb15ee *gen_33_retry_003591e0(GenObj_33_retry_arg1_eb15ee *object, GenObj_33_retry_arg1_eb15ee *object2)
{
  void *handle;
  void *handle2;
  gen_callee_112589_0035c85c(GT_LOAD_P(s32, object2->f_0), 1);
  handle2 = GT_LOAD_P(void, object->f_0_ptr1);
  handle = gen_callee_abcaed_0035c804(handle2, 0xffffffff);
  if (handle == ((void *) 1))
  {
    if (handle2 != 0)
    {
      gen_callee_05cbd0_00358c1c(handle2);
      gen_callee_b738e8_00360654(handle2);
      GT_STORE_P(object->f_0 , GT_LOAD_P(s32, object2->f_0));
      return object;
    }
    handle = GT_LOAD_P(s32, object2->f_0);
  }
  else
  {
    handle = GT_LOAD_P(s32, object2->f_0);
  }
  GT_STORE_P(object->f_0_ptr2 , handle);
  return object;
}
