/* GT PSP EBOOT 0x0031a998 - leaf helper */
#include "gen_sg2_chunk6.h"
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
#pragma GCC diagnostic ignored "-Wstrict-aliasing"

void gen_sg2_chunk6_0031a998(GenObj_sg2_chunk6_arg0_caa8fc *object)
{
  if (object->f_8 != 0)
  {
    gen_callee_f5e29f_0035dfc0(object->f_8);
  }
  object = (void *) GT_LOAD_P(void, object->f_0_ptr1);
  if (object == 0)
  {
    return;
  }
  GT_LOAD_FN(GenVfn_0031a998_1, GT_LOAD_P(GenVt_0031a998_object, object->f_0)->f_4)(object);
  return;
}
