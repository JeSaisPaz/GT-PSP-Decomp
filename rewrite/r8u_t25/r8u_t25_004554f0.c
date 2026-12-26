/* GT PSP EBOOT 0x004554f0 - leaf helper */
#include "r8u_t25.h"

void *r8u_t25_004554f0(GenObj_t25_arg0_2b4bd9 *object)
{
  return GT_LOAD_FN(GenVfn_004554f0_1, GT_LOAD_P(GenVt_004554f0_object, object->f_0)->f_c)(object);
}
