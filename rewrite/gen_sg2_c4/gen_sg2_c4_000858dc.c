/* GT PSP EBOOT 0x000858dc - leaf helper */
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

void gen_sg2_c4_000858dc(GenObj_sg2_c4_arg0_36c3f8 *value, GenObj_sg2_c4_arg1_9d3597 *value2)
{
  u8 word;
  GenObj_sg2_c4_000858dc_ptr *entry;
  s32 offset;
  s32 offset2;
  s32 offset3;
  s32 offset4;
  gen_callee_e7a411_00317f1c(((void *) value) + 0x40, value2->f_10);
  if ((-1) < value->f_48)
  {
    value = (GenObj_sg2_c4_arg0_36c3f8 *)(__INTPTR_TYPE__) (((u32)(__INTPTR_TYPE__) (((void *) value) + (value->f_48 * 0xc))) + 0x10);
    offset2 = value->f_c;
    offset3 = value->f_10;
    offset4 = 0;
    while (1)
    {
      offset = offset4 * 8;
      word = ((offset3 - offset2) >> 3) <= offset4;
      offset4 = offset4 + 1;
      if (word)
        break;
      entry = (void *) (GT_LOAD_P(s32, *((GT_PTR32(s32) *)(__INTPTR_TYPE__) (offset + offset2))));
      if (entry != 0)
      {
        GT_LOAD_FN(GenVfn_000858dc_1, GT_LOAD_P(GenVt_000858dc_ptr, entry->f_0)->f_34)(entry, value2);
        offset3 = value->f_10;
        offset2 = value->f_c;
      }
    }

  }
  return;
}
