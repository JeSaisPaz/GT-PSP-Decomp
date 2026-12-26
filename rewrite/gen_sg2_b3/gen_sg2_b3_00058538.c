/* GT PSP EBOOT 0x00058538 - leaf helper */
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

void gen_sg2_b3_00058538(GenObj_sg2_b3_arg0_4b83b7 *object)
{
  GenObj_sg2_b3_00058538_tmp *entry;
  s32 offset;
  s32 offset2;
  gen_callee_a875ed_003304e0(((void *) object) + 8);
  gen_callee_620241_0005a430(GT_LOAD_P(s32, object->f_4));
  gen_callee_bdf83c_0033057c(((void *) object) + 8);
  gen_callee_7140f7_000583c8(object);
  offset = 0;
  GT_LOAD_P(GenObj_sg2_b3_00058538_tmp, object->f_0)->f_30 = 0;
  GT_LOAD_P(GenObj_sg2_b3_00058538_tmp, object->f_0)->f_34 = 0;
  do
  {
    offset2 = offset * 8;
    offset = offset + 1;
    entry = (void *) ((u8 *) GT_LOAD_P(GenObj_sg2_b3_00058538_tmp, object->f_0) + offset2);
    entry->f_38 = 0xffffffff;
    entry->f_3c = 0xffffffff;
  }
  while (offset != 8);
  return;
}
