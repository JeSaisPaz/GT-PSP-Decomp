/* GT PSP EBOOT 0x000963c0 - leaf helper */
#include "gen_sg2_b5.h"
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

void gen_sg2_b5_000963c0(GenObj_sg2_b5_arg0_659502 *value)
{
  u32 result;
  GenObj_sg2_b5_000963c0_ptr *entry;
  s32 state;
  GenObj_sg2_b5_000963c0_tmp3 *entry2;
  s32 offset;
  u32 *handle;
  if ((GT_LOAD_P(GenObj_sg2_b5_GenObjNest_000963c0_1, value->f_30) == 0) || ((handle = GT_LOAD_P(void, GT_LOAD_P(GenObj_sg2_b5_GenObjNest_000963c0_1, value->f_30)->f_68), handle == 0)))
  {
    return;
  }
  offset = 0;
  gen_callee_219165_003529a0();
  result = gen_callee_64de08_003547ec();
  gen_callee_ef8ef2_002f4904(*handle, handle);
  entry2 = ((void *) value) + 0x70;
  do
  {
    entry = (void *) GT_LOAD_FN(GenVfn_000963c0_1, GT_LOAD_P(GenVt_000963c0_obj1, ((GenObj_sg2_b5_000963c0_obj1 *) GT_LOAD_P(GenObj_sg2_b5_000963c0_ptr, value->f_b04))->f_0)->f_40)(GT_LOAD_P(GenObj_sg2_b5_000963c0_ptr, value->f_b04), offset);
    if ((entry2->f_d9 != '\0') && ((state = GT_LOAD_FN(GenVfn_000963c0_2, GT_LOAD_P(GenVt_000963c0_ptr, entry->f_0)->f_24)(entry), state != 0)))
    {
      if ((-1) < entry2->f_d4)
      {
        gen_callee_0d42a2_003547d0(entry2->f_d4);
      }
      gen_callee_f5dc99_003528dc(((void *) entry2) + 0x54);
      value->f_b1c = offset;
      gen_callee_f6ad62_002f5e88(*handle, offset, handle, 0);
    }
    offset = offset + 1;
    entry2 = (void *) (&entry2->f_d4);
  }
  while (offset != 4);
  gen_callee_34a198_002f4434(*handle);
  gen_callee_0d42a2_003547d0(result);
  gen_callee_68b778_00352940();
  return;
}
