/* GT PSP EBOOT 0x0028f500 - leaf helper */
#include "r5_up39.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"

GenObj_up39_arg0_9eba0d *fn_str_no_file_0028f500(GenObj_up39_arg0_9eba0d *object, GenObj_up39_arg1_bdc212 *value2)
{
  s32 offset;
  offset = GT_LOAD_P(GenObj_up39_GenObjNest_0028f500_1, value2->f_4)->f_30;
  if (offset == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004ae04c);
  }
  gen_callee_5dc774_00384f44(object, offset + 0x28);
  if ((*((s32 *) ((void *) (((u8 *) GT_LOAD_P(void, object->f_0)) + (-0xc))))) == 0)
  {
    gen_callee_d187e5_003864c0(object, gen_str_004ae074, 9);
  }
  return object;
}
