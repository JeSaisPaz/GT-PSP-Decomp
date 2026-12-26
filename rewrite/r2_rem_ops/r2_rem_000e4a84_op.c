/* GT PSP EBOOT 0x000e4a84 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

u32 r2_rem_000e4a84_op(GenObj_rem_arg0_328e6f *value, s32 value2)
{
  GenObj_rem_000e4a84_tmp *entry;
  GenObj_rem_000e4a84_ptr *entry2;
  s32 offset;
  GenObj_rem_000e4a84_ptr2 *entry3;
  u32 word;
  if (value2 == 0)
  {
    entry3 = (void *) GT_LOAD_P(void, value->f_c_ptr);
    value->f_2c4_u32 = 0;
    value->f_c_u32 = 0;
    if (entry3 != 0)
    {
      GT_LOAD_FN(GenVfn_000e4a84_1, GT_LOAD_P(GenVt_000e4a84_ptr2, entry3->f_0)->f_d0)(entry3, gt_ptr_from_u32(value2));
    }
    value->f_10 = 0;
    gen_callee_db5c13_000e3ebc(value, 0xffffffff);
    value->f_12 = 0;
    gen_callee_80e281_000e4a44(value, 9);
    value->f_1fc = 0xffffffff;
    word = 0;
  }
  else
  {
    entry = (GenObj_rem_000e4a84_tmp *) 1;
    if (value->f_11 == '\0')
    {
      entry = GT_LOAD_P(GenObj_rem_000e4a84_tmp, value->f_4);
    }
    else
    {
      do
      {
        gen_callee_1bd57e_0032a2b8(2000);
        entry = ((void *) entry) + 1;
        if (value->f_11 == '\0')
        {
          entry = GT_LOAD_P(GenObj_rem_000e4a84_tmp, value->f_4);
          goto label_1;
        }
      }
      while (entry != ((void *) 0x1389));
      entry = GT_LOAD_P(GenObj_rem_000e4a84_tmp, value->f_4);
    }
    label_1:
    if ((entry != 0) && (value->f_2c4 != 0))
    {
      return 0;
    }

    word = 1;
    value->f_2c4_u32 = 1;
    value->f_c = value2;
  }
  value->f_15 = 1;
  value->f_2d8 = 0xffffffff;
  value->f_2dc = 0xffffffff;
  value->f_13 = 0;
  value->f_14 = 0;
  value->f_2b7 = 0;
  value->f_22 = 0;
  value->f_2a2 = 0;
  value->f_20 = 0xffff;
  gen_callee_d458f3_000cda90(((void *) value) + 0x30);
  value->f_2bc = 0xffffffff;
  offset = 0;
  value->f_2a0 = 0xff;
  value->f_18 = 0;
  value->f_2c0 = 0;
  value->f_2a1 = 0;
  entry = (void *) value;
  do
  {
    offset = offset + 1;
    entry->f_2a4 = 0;
    entry = ((void *) entry) + 4;
  }
  while (offset != 3);
  entry = GT_LOAD_P(GenObj_rem_000e4a84_tmp, value->f_2e4);
  if ((entry != 0) && ((entry2 = gen_callee_ab5cbc_000e3ea0(value), value->f_1c == 0)))
  {
    entry->f_3 = 0;
    GT_LOAD_P(GenObj_rem_000e4a84_tmp, value->f_2e4)->f_36_u8 = 0;
    GT_LOAD_P(GenObj_rem_000e4a84_tmp, value->f_2e4)->f_1_u8 = 0;
    GT_LOAD_P(GenObj_rem_000e4a84_tmp, value->f_2e4)->f_3d_u8 = 0xff;
    GT_LOAD_P(GenObj_rem_000e4a84_tmp, value->f_2e4)->f_3e_u8 = 0;
    if (value->f_c == 0)
    {
      entry2->f_0 = word;
    }
    else
    {
      GT_LOAD_P(GenObj_rem_000e4a84_tmp, value->f_2e4)->f_3f = GT_LOAD_P(GenObj_rem_000e4a84_tmp, value->f_2e4)->f_3f + '\x01';
      entry2->f_4 = GT_LOAD_P(GenObj_rem_000e4a84_tmp, value->f_2e4)->f_3f;
      entry2->f_0 = word;
    }
    GT_LOAD_P(GenObj_rem_000e4a84_tmp, value->f_2e4)->f_14 = word;
  }
  value->f_2b4 = 1;
  value->f_2d0 = 0;
  value->f_2d4 = 0;
  return 1;
}
