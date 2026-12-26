/* GT PSP EBOOT 0x0005a764 - leaf helper */
#include "gen_sg2_b3.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wreturn-type"

void *gen_sg2_b3_0005a764(GenObj_sg2_b3_arg0_9eba0d *object)
{
  return GT_LOAD_FN(GenVfn_0005a764_1, GT_LOAD_P(GenVt_0005a764_obj1, ((GenObj_sg2_b3_0005a764_obj1 *) ((void *) GT_LOAD_P(void, object->f_0)))->f_0)->f_24)(gt_ptr_from_u32(*((u32 *) (((void *) object) + 0x0))));
}
