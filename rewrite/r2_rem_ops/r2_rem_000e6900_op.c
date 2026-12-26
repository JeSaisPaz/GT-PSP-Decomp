/* GT PSP EBOOT 0x000e6900 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

void r2_rem_000e6900_op(GenObj_rem_arg0_32692a *value)
{
  u16 word;
  u8 word2;
  s32 offset;
  GenObj_rem_000e6900_tmp2 *entry;
  s32 offset2;
  s32 offset3;
  s32 offset4;
  offset3 = 0;
  offset2 = 0;
  while (1)
  {
    offset4 = gen_callee_7de2b6_000d5f80(value);
    word2 = offset4 <= offset2;
    offset4 = offset2 * 2;
    offset2 = offset2 + 1;
    if (word2)
      break;
    word = *((u16 *) (offset4 + GT_LOAD_P(void, value->f_138)));
    entry = ((void *) GT_LOAD_P(GenObj_rem_000e6900_tmp2, value->f_c0)) + (((u32) word) * 0x2f8);
    if ((((entry->f_c != 0) && (entry->f_4 == 1)) && ((offset = gen_callee_e3caa3_000e45e8(entry), offset != 0))) && ((offset = offset3 * 2, (entry->f_55 == '\0') && (entry->f_56 == '\0'))))
    {
      offset3 = offset3 + 1;
      *((u16 *) (((void *) GT_LOAD_P(void, value->f_13c_ptr)) + offset)) = word;
      gen_callee_50d1ac_000e4518(entry, 0);
    }
  }

  if (offset3 == 0)
  {
    return;
  }
  GT_LOAD_FN(GenVfn_000e6900_1, GT_LOAD_P(GenVt_000e6900_obj1, ((GenObj_rem_000e6900_obj1 *) GT_LOAD_P(void, value->f_134))->f_0)->f_6c)(GT_LOAD_P(void, value->f_134), ((void *) value) + 4, value->f_13c, offset3, 1, 1);
  return;
}
