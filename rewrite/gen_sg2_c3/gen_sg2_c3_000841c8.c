/* GT PSP EBOOT 0x000841c8 - leaf helper */
#include "gen_sg2_c3.h"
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

void gen_sg2_c3_000841c8(GenObj_sg2_c3_arg0_9c9cb2 *value, GenObj_sg2_c3_arg1_9d3597 *value2)
{
  u8 word;
  GenObj_sg2_c3_000841c8_ptr *entry;
  s32 offset;
  u8 *p_beg;
  u8 *p_end;
  s32 offset4;
  gen_callee_e7a411_00317f1c(((void *) value) + 0x4c, value2->f_10);
  if ((-1) < value->f_54)
  {
    value = (GenObj_sg2_c3_arg0_9c9cb2 *) (void *) (((u8 *) value) + (value->f_54 * 0xc) + 0x20);
    p_beg = GT_LOAD_P(u8, value->f_8_ptr);
    p_end = GT_LOAD_P(u8, value->f_c_ptr);
    offset4 = 0;
    while (1)
    {
      offset = offset4 * 8;
      word = ((s32) ((p_end - p_beg) >> 3)) <= offset4;
      offset4 = offset4 + 1;
      if (word)
        break;
      entry = (void *) (GT_LOAD_P(void, *((GT_PTR32(void) *) (void *) (p_beg + offset))));
      if (entry != 0)
      {
        GT_LOAD_FN(GenVfn_000841c8_1, GT_LOAD_P(GenVt_000841c8_ptr, entry->f_0)->f_20)(entry, value2);
        p_end = GT_LOAD_P(u8, value->f_c_ptr);
        p_beg = GT_LOAD_P(u8, value->f_8_ptr);
      }
    }

  }
  return;
}
