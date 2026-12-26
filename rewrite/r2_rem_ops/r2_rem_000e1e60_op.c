/* GT PSP EBOOT 0x000e1e60 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

u32 r2_rem_000e1e60_op(GenObj_rem_arg0_20eb39 *object, u32 value2, u32 value3, GenObj_rem_arg3_1180e7 *object4)
{
  u8 word;
  GenObj_rem_000e1e60_tmp *entry;
  GenObj_rem_000e1e60_tmp *entry2;
  GenObj_rem_000e1e60_ptr *entry3;
  u32 word2;
  GenObj_rem_000e1e60_ptr2 *entry4;
  u32 word3;
  u32 word4;
  u32 word5;
  if (GT_LOAD_P(GenObj_rem_000e1e60_tmp, object->f_0)->f_534 == 1)
  {
    return (u8) (0);
  }
  gen_callee_a875ed_003304e0(((void *) GT_LOAD_P(GenObj_rem_000e1e60_tmp, object->f_0)) + 0xec);
  entry4 = (void *) GT_LOAD_P(GenObj_rem_000e1e60_tmp, object->f_0);
  entry = (void *) GT_LOAD_FN(GenVfn_000e1e60_1, GT_LOAD_P(GenVt_000e1e60_ptr2, entry4->f_0)->f_50)(entry4, entry4->f_548);
  entry2 = (void *) GT_LOAD_FN(GenVfn_000e1e60_1, GT_LOAD_P(GenVt_000e1e60_obj1, ((GenObj_rem_000e1e60_obj1 *) ((void *) GT_LOAD_P(GenObj_rem_000e1e60_tmp, object->f_0)))->f_0)->f_50)((void *) GT_LOAD_P(GenObj_rem_000e1e60_tmp, object->f_0), 0xffffffff);
  if (entry != 0)
  {
    if (entry2 == 0)
    {
      entry = GT_LOAD_P(GenObj_rem_000e1e60_tmp, object->f_0);
      goto label_1;
    }
    if (entry->f_28 == entry2->f_28)
    {
      if (entry->f_2c == entry2->f_2c)
      {
        entry = GT_LOAD_P(GenObj_rem_000e1e60_tmp, object->f_0);
        goto label_1;
      }
      entry2 = 0;
    }
    else
    {
      entry2 = 0;
    }
  }
  entry = GT_LOAD_P(GenObj_rem_000e1e60_tmp, object->f_0);
  label_1:
  gen_callee_2c07b4_0033057c(((void *) entry) + 0xec);

  word = 0;
  if (entry2 != 0)
  {
    gen_callee_a875ed_003304e0(((void *) GT_LOAD_P(GenObj_rem_000e1e60_tmp, object->f_0)) + 0xc4);
    if (object->f_4 == 0)
    {
      entry = GT_LOAD_P(GenObj_rem_000e1e60_tmp, object->f_0);
    }
    else
    {
      gen_callee_763173_003304e0(object->f_4 + 0xc4);
      entry = GT_LOAD_P(GenObj_rem_000e1e60_tmp, object->f_0);
    }
    entry3 = gen_callee_a6b8e2_000e9374(entry, 1);
    if (entry3 != 0)
    {
      entry3->f_0 = value2;
      entry3->f_4 = value3;
      entry3->f_8 = 1;
      entry3->f_9 = 0;
      if (object4 != 0)
      {
        word5 = object4->f_10;
        word2 = object4->f_4;
        word3 = object4->f_8;
        word4 = object4->f_c;
        entry3->f_c = object4->f_0;
        entry3->f_10 = word2;
        entry3->f_14 = word3;
        entry3->f_18 = word4;
        entry3->f_1c = word5;
        entry3->f_9 = 1;
      }
    }
    if (object->f_4 == 0)
    {
      entry = GT_LOAD_P(GenObj_rem_000e1e60_tmp, object->f_0);
    }
    else
    {
      gen_callee_811320_0033057c(object->f_4 + 0xc4);
      entry = GT_LOAD_P(GenObj_rem_000e1e60_tmp, object->f_0);
    }
    gen_callee_bdf83c_0033057c(((void *) entry) + 0xc4);
    word = entry3 != 0;
  }
  return (u8) (word);
}
