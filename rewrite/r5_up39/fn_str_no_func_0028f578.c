/* GT PSP EBOOT 0x0028f578 - leaf helper */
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

GenObj_up39_arg0_9eba0d *fn_str_no_func_0028f578(GenObj_up39_arg0_9eba0d *object, GenObj_up39_arg1_449ae0 *value2)
{
  void *handle;
  u32 result;
  void *handle2;
  GenObj_up39_0028f578_tmp4 *handle3;
  GenObj_up39_0028f578_tmp4 *entry;
  entry = GT_LOAD_P(void, GT_LOAD_P(GenObj_up39_GenObjNest_0028f578_1, value2->f_4)->f_30_ptr);
  if (entry == 0)
  {
    gen_callee_c7890d_00257b7c(gen_str_004ae04c);
  }
  gen_callee_87e217_00384f44(object, ((void *) entry) + 0x2c);
  handle2 = GT_LOAD_P(void, object->f_0);
  entry = GT_LOAD_P(void, *((GT_PTR32(void) *) ((void *) (((u8 *) handle2) + (-0xc)))));
  if (entry == 0)
  {
    entry = GT_LOAD_P(void, GT_LOAD_P(GenObj_up39_GenObjNest_0028f578_1, value2->f_4)->f_14_ptr);
    if (entry == 0)
    {
      entry = GT_LOAD_P(void, *((GT_PTR32(void) *) ((void *) (((u8 *) handle2) + (-0xc)))));
    }
    else
      if (entry->f_4 == 0)
    {
      entry = GT_LOAD_P(void, *((GT_PTR32(void) *) ((void *) (((u8 *) handle2) + (-0xc)))));
    }
    else
    {
      handle2 = 0;
      if (entry->f_4 != 0)
      {
        handle2 = entry;
      }
      handle = gen_callee_32f518_00277db0(handle2);
      result = gen_callee_0fe562_00331f60(handle);
      gen_callee_b95155_003864c0(object, handle, result);
      entry = GT_LOAD_P(void, *((GT_PTR32(void) *) ((void *) (((u8 *) GT_LOAD_P(void, object->f_0)) + (-0xc)))));
    }
  }
  if (entry == 0)
  {
    gen_callee_d187e5_003864c0(object, gen_str_004ae080, 9);
  }
  return object;
}
