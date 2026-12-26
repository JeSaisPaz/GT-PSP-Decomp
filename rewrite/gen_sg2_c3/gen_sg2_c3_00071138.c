/* GT PSP EBOOT 0x00071138 - leaf helper */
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

void gen_sg2_c3_00071138(GT_PTR32(u8) *object)
{
  GenObj_sg2_c3_00071138_ptr *entry;
  u8 *cursor;
  void *cursor2;
  u8 *base;
  u8 * volatile end_chk;
  base = GT_LOAD_P(u8, *object);
  if (base == 0)
  {
    return;
  }
  cursor = base + 0x858;
  end_chk = base + 0x830;
  if (end_chk != 0)
  {
    while (cursor2 = cursor + (-8), cursor != (base + 0x830))
    {
      entry = (void *) (GT_LOAD_P(s32, *((GT_PTR32(s32) *) (cursor + (-4)))));
      cursor = cursor2;
      if ((entry != 0) && ((cursor2 = GT_LOAD_P(void, entry->f_4), GT_STORE_P(entry->f_4_ptr1 , cursor2 + (-1)), cursor2 == ((void *) 1))))
      {
        GT_LOAD_FN(GenVfn_00071138_1, GT_LOAD_P(GenVt_00071138_ptr, entry->f_0)->f_8)(entry);
        cursor2 = GT_LOAD_P(void, entry->f_8);
        GT_STORE_P(entry->f_8_ptr1 , cursor2 + (-1));
        if (cursor2 == ((void *) 1))
        {
          GT_LOAD_FN(GenVfn_00071138_1, GT_LOAD_P(GenVt_00071138_ptr, entry->f_0)->f_c)(entry);
        }
      }
    }

  }
  gen_callee_p_00077eb0(base + 0x814);
  gen_callee_p_002cc574(base + 0x3e0);
  gen_callee_p_002cc700(base + 0x10);
  gen_callee_p_00360654(base);
  return;
}
