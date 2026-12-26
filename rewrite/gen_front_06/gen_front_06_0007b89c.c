/* GT PSP EBOOT 0x0007b89c - leaf helper */
#include "gen_front_06.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_06_0007b89c(GenObj_front_06_arg0_8c1689 *value, void *value2, s32 value3)
{
  GenObj_front_06_0007b89c_ptr *entry;
  void *handle;
  s32 offset;
  s32 state;
  s32 *handle2;
  handle2 = &value->f_74;
  entry = gen_callee_d4bfd6_00081268(value->f_74 + 4);
  if (entry == 0)
  {
    label_1:
    state = 0;

  }
  else
    if (value3 == 0)
  {
    state = 0;
  }
  else
  {
    state = GT_LOAD_FN(GenVfn_0007b89c_1, GT_LOAD_P(GenVt_0007b89c_ptr, entry->f_0)->f_30)(entry, value3);
    if (state < 0)
      goto label_1;
    gen_callee_c4ef1e_00081310(value->f_74 + 4);
    gen_callee_659d56_00081280(value->f_74 + 4);
    state = GT_LOAD_FN(GenVfn_0007b89c_1, GT_LOAD_P(GenVt_0007b89c_ptr, entry->f_0)->f_34)(entry, state);
  }
  entry = gen_callee_5e255f_0006b8d4((*handle2) + 0x50);
  if (state == 0)
  {
    if (entry == 0)
    {
      offset = *handle2;
      goto label_2;
    }
    if (value3 == 0)
    {
      offset = *handle2;
      goto label_2;
    }
    offset = GT_LOAD_FN(GenVfn_0007b89c_1, GT_LOAD_P(GenVt_0007b89c_ptr, entry->f_0)->f_54)(entry, value3);
    if ((-1) < offset)
    {
      state = GT_LOAD_FN(GenVfn_0007b89c_1, GT_LOAD_P(GenVt_0007b89c_ptr, entry->f_0)->f_94)(entry, offset);
    }
  }
  offset = *handle2;
  label_2:
  handle = gen_callee_030271_0006c3ac(offset + 0x3c);

  gen_callee_ee98a8_0034a9e0(value2, handle);
  if (state != 0)
  {
    gen_callee_18bac3_0034a9d4(value2, state);
  }
  return 1;
}
