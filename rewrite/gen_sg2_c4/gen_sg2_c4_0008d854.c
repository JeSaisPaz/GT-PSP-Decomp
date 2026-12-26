/* GT PSP EBOOT 0x0008d854 - leaf helper */
#include "gen_sg2_c4.h"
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

u32 gen_sg2_c4_0008d854(GenObj_sg2_c4_arg0_13369c *value, void *value2, u32 value3)
{
  GenObj_sg2_c4_0008d854_tmp *entry;
  u32 word;
  u32 word2;
  u32 word3;
  if ((value->f_40 < value3) || ((entry = gt_ptr_from_u32((u32) gen_callee_9578a8_0008d124(value2, value3)), entry == 0)))
  {
    word3 = 0;
  }
  else
  {
    gen_callee_4306e1_00375a88(GT_LOAD_P(u32, value->f_34), value2, value3);
    gen_callee_9a421b_0008c068(GT_LOAD_P(GenObj_sg2_c4_0008d854_tmp, value->f_4c));
    entry = gen_callee_32666b_0008c95c(GT_LOAD_P(GenObj_sg2_c4_0008d854_tmp, value->f_4c), 0);
    word = entry->f_c;
    word3 = 1;
    word2 = *((u32 *)(__INTPTR_TYPE__) (((((word << 0x18) | (((word >> 8) & 0xff) << 0x10)) | (((word >> 0x10) & 0xff) << 8)) | (word >> 0x18)) + 0x7c));
    value->f_6a = 1;
    value->f_58 = word2;
  }
  return word3;
}
