/* GT PSP EBOOT 0x0005b46c - leaf helper */
#include "gen_sg2_c2.h"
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

s32 gen_sg2_c2_0005b46c(GenObj_sg2_c2_arg0_682b06 *object)
{
  u32 result;
  s32 state;
  GenObj_sg2_c2_0005b46c_tmp3 *entry;
  u32 result2;
  entry = (void *) GT_LOAD_P(void, object->f_0_ptr);
  result2 = entry->f_5ac;
  if (entry->f_5aa == '\0')
  {
    result = gen_callee_c4140d_000d3158(result2, 1);
    entry = (GenObj_sg2_c2_0005b46c_tmp3 *) 0x32;
    gen_callee_a44308_0008f664((void *) (((u8 *) GT_LOAD_P(void, object->f_0_ptr)) + 0x600));
    gen_callee_fab9c0_0031847c();
    gen_callee_ffbdaa_00085cf0((void *) (((u8 *) GT_LOAD_P(void, object->f_0_ptr)) + 0x4584));
    do
    {
      state = gen_callee_cd9d26_000d60bc(gt_ptr_from_u32(result2));
      entry = ((void *) entry) + (-1);
      if (state == 0)
        break;
      gen_callee_1bd57e_0032a2b8(10000);
    }
    while (entry != 0);
    gen_callee_024ff9_00113ab0(object->f_0 + 0x5cc);
    while (entry = gen_callee_992a61_000d60bc(result2), entry != 0)
    {
      gen_callee_1bd57e_0032a2b8(100000);
    }

  }
  else
  {
    gen_callee_4d04ef_0008f664(((void *) entry) + 0x600);
    result = 1;
  }
  return result;
}
