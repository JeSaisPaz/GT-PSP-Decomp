/* GT PSP EBOOT 0x0005b844 - leaf helper */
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

void gen_sg2_c2_0005b844(GenObj_sg2_c2_arg0_83fab0 *object, void *value2)
{
  s32 offset;
  GenObj_sg2_c2_0005b844_tmp2 *entry;
  u32 result;
  result = GT_LOAD_P(GenObj_sg2_c2_0005b844_tmp2, object->f_0)->f_5ac;
  offset = gen_callee_72445a_000d5fac(gt_ptr_from_u32(result));
  if (((offset == 0) || ((offset = gen_callee_cd9d26_000d60bc(gt_ptr_from_u32(result)), offset != 0))) || ((offset = 0, value2 == 0)))
  {
    return;
  }
  for (; entry = gen_callee_07b3f5_000d5f80(result), ((s32) (((u32) offset))) < ((s32) (((u32)(__INTPTR_TYPE__) entry))); offset = offset + 1)
  {
    entry = gen_callee_6f75a1_000d890c(result, offset);
    if (entry == ((void *) 1))
    {
      entry = (GenObj_sg2_c2_0005b844_tmp2 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) GT_LOAD_P(GenObj_sg2_c2_0005b844_tmp2, object->f_0)) + (offset * 0x50));
      entry = gen_callee_1a6477_0005a41c(object, offset * 0x50, entry->f_4158, entry->f_415c);
      gen_callee_374933_000d0d04(value2, offset, (s32) entry->f_16);
    }
  }

  gen_callee_71cdc2_000d2b6c(result, value2);
  return;
}
