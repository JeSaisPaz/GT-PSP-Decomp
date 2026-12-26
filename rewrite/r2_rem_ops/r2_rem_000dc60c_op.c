/* GT PSP EBOOT 0x000dc60c - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

u32 r2_rem_000dc60c_op(GenObj_rem_arg0_fea6ef *value, s32 value2, GenObj_rem_arg2_dcc0bc *object3, u32 value4_word)
{
  u8 value4 = (u8) value4_word;
  u8 word;
  s32 state;
  GenFp_000dc60c_ptr word2;
  GenObj_rem_000dc60c_ptr2 *entry;
  GenObj_rem_000dc60c_ptr3 *entry2;
  if (value2 < 0)
  {
    word = 0;
  }
  else
  {
    state = gen_callee_7de2b6_000d5f80(value);
    if (value2 < state)
    {
      entry2 = (void *) (GT_LOAD_P(s32, *((GT_PTR32(s32) *) (((void *) (((void *) GT_LOAD_P(GenObj_rem_000dc60c_ptr3, value->f_c0)) + (value2 * 0x2f8))) + 0xc))));
      word = entry2 != 0;
      if (entry2 != 0)
      {
        if (value4 == '\0')
        {
          word2 = GT_LOAD_FN(GenFp_000dc60c_ptr, GT_LOAD_P(GenVt_000dc60c_ptr3, entry2->f_0)->f_38);
        }
        else
        {
          word2 = GT_LOAD_FN(GenFp_000dc60c_ptr, GT_LOAD_P(GenVt_000dc60c_ptr3, entry2->f_0)->f_40);
        }
        entry = (void *) (*word2)(entry2);
        object3->f_0 = GenBitsF32((u32) entry->f_0);
        object3->f_4 = GenBitsF32((u32) entry->f_4);
        object3->f_8 = GenBitsF32((u32) entry->f_8);
        object3->f_c = GenBitsF32((u32) entry->f_c);
        word = entry2 != 0;
      }
    }
    else
    {
      word = 0;
    }
  }
  return (u8) (word);
}
