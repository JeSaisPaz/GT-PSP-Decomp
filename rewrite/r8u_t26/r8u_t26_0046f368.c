/* GT PSP EBOOT 0x0046f368 - leaf helper */
#include "r8u_t26.h"

void *r8u_t26_0046f368(void *value, GenObj_t26_arg1_9b387e *object2, void *value3)
{
  gen_callee_00358450(value, ((void *) object2) + 0x1c);
  GT_LOAD_FN(GenVfn_0046f368_1, GT_LOAD_P(GenVt_0046f368_object2, object2->f_0)->f_8)(object2, value3);
  gen_callee_003591e0(((void *) object2) + 0x1c, value3);
  return value;
}
