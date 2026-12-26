/* GT PSP EBOOT 0x000ee4e8 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

void r2_rem_000ee4e8_op(GenObj_rem_arg0_ee169c *value, GenObj_rem_arg1_c8023b *value2)
{
  void *handle;
  u32 *handle2;
  void *handle3;
  GenObj_rem_000ee4e8_ptr2 *entry;
  u32 result;
  s32 *handle4;
  handle4 = (void *) (&value->f_8);
  result = 0;
  handle3 = ((void *) GT_LOAD_P(GenObj_rem_000ee4e8_ptr2, value->f_8)) + 4;
  gen_callee_a875ed_003304e0(handle3);
  *((u32 *) (((void *) (((void *) GT_LOAD_P(GenObj_rem_000ee4e8_ptr2, value->f_8)) + (GT_LOAD_P(GenObj_rem_000ee4e8_ptr2, value->f_8)->f_2c * 0x408))) + 0x434)) = 0;
  GT_LOAD_P(GenObj_rem_000ee4e8_ptr2, value->f_8)->f_2c = 1 - GT_LOAD_P(GenObj_rem_000ee4e8_ptr2, value->f_8)->f_2c;
  gen_callee_bdf83c_0033057c(handle3);
  entry = ((void *) (((void *) GT_LOAD_P(GenObj_rem_000ee4e8_ptr2, value->f_8)) + (GT_LOAD_P(GenObj_rem_000ee4e8_ptr2, value->f_8)->f_2c * 0x408))) + 0x30;
  while (handle3 = (void *) GT_LOAD_FN(GenVfn_000ee4e8_1, GT_LOAD_P(GenVt_000ee4e8_ptr2, entry->f_0)->f_10)(entry, result), handle3 != ((void *) 0xffff))
  {
    if (handle3 == ((void *) 1))
    {
      handle2 = (void *) GT_LOAD_FN(GenVfn_000ee4e8_1, GT_LOAD_P(GenVt_000ee4e8_ptr2, entry->f_0)->f_14)(entry, result);
      gen_callee_eb450a_000edac4(gt_fpu_from_bits(*handle2), *handle4);
      handle3 = (void *) GT_LOAD_P(GenVt_000ee4e8_ptr2, entry->f_0);
    }
    else
      if (handle3 == 0)
    {
      handle = (void *) GT_LOAD_FN(GenVfn_000ee4e8_1, GT_LOAD_P(GenVt_000ee4e8_ptr2, entry->f_0)->f_14)(entry, result);
      gen_callee_b3b8ac_000ee0e4(value2->f_1c, *handle4, handle);
      handle3 = (void *) GT_LOAD_P(GenVt_000ee4e8_ptr2, entry->f_0);
    }
    else
      if (handle3 == ((void *) 2))
    {
      gen_callee_5f15be_000f1bd8((*handle4) + 0x844);
      handle3 = (void *) GT_LOAD_P(GenVt_000ee4e8_ptr2, entry->f_0);
    }
    else
    {
      handle3 = (void *) GT_LOAD_P(GenVt_000ee4e8_ptr2, entry->f_0);
    }
    result = GT_LOAD_FN(GenVfn_000ee4e8_2, GT_LOAD_P(GenVt_000ee4e8_ptr2, entry->f_0)->f_18)(entry, result);
  }

  gen_callee_1d57ac_000edae8(value2->f_20, *handle4);
  return;
}
