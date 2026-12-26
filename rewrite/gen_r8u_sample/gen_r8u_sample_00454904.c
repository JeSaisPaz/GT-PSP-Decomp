/* GT PSP EBOOT 0x00454904 - leaf helper */
#include "gen_r8u_sample.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void *gen_r8u_sample_00454904(GenObj_r8u_sample_arg0_343ec2 *object)
{
  return GT_LOAD_FN(GenVfn_00454904_1, GT_LOAD_P(GenVt_00454904_object, object->f_0)->f_8)(object);
}
