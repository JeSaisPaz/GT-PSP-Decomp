/* GT PSP EBOOT 0x000bb1fc - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

float r2_rem_000bb1fc_op(float fvalue, GenObj_rem_arg1_a50152 *value2, s32 value3, u32 value4, GenObj_rem_arg4_c76783 *object5, GenObj_rem_arg5_0e669a *object6)
{
  GenFrame_000bb1fc frame;
  u8 word;
  u32 *handle;
  GenObj_rem_000bb1fc_ptr2 *entry;
  GenObj_rem_000bb1fc_ptr3 *entry2;
  GenObj_rem_000bb1fc_tmp *entry3;
  s32 offset;
  s32 word2;
  float fvalue2;
  float fvalue3;
  float fvalue4;
  s32 offset2;
  offset2 = 1;  /* original 0xbb218 initializes the loop trip count to 1; 0xbb264 promotes it to 10 */
  word2 = 1;
  if ((fvalue != 0.0f) && ((offset2 = 10, fvalue < 5.0f)))
  {
    fvalue = 5.0f;
  }
  frame.f_90 = 1;
  entry3 = GT_LOAD_P(GenObj_rem_000bb1fc_tmp, value2->f_18);
  entry2 = GT_LOAD_P(GenObj_rem_000bb1fc_ptr3, value2->f_1c);
  frame.f_88 = value3;
  frame.f_84 = value4;
  handle = gen_callee_6e8e86_000db13c(value2->f_c, value2->f_10);
  frame.f_80 = *handle;
  frame.f_68 = object5->f_0;
  frame.f_64 = object5->f_4;
  frame.f_60 = object5->f_8;
  if (value3 == 4)
  {
    frame.f_8c = 2;
  }
  else
  {
    frame.f_8c = (u32) (entry3->f_94 == '\x01');
  }
  fvalue3 = 0.0f;
  fvalue2 = 0.0f;
  if (offset2 != 0)
  {
    offset = 0;
    fvalue4 = 25.0f;
    entry3 = (void *) GT_LOAD_P(GenVt_000bb1fc_ptr3, entry2->f_0);
    frame.f_7c = fvalue;
    while (1)
    {
      entry = (void *) GT_LOAD_FN(GenVfn_000bb1fc_1, GT_LOAD_P(GenVt_000bb1fc_ptr3, entry2->f_0)->f_1c)(entry2);
      GT_LOAD_FN(GenVfn_000bb1fc_2, GT_LOAD_P(GenVt_000bb1fc_ptr2, entry->f_0)->f_8)(entry, entry2, &frame.f_90);
      word = offset < (offset2 + (-1));
      fvalue2 = GenSubF(frame.f_68, object5->f_0);
      fvalue3 = GenSubF(frame.f_64, object5->f_4);
      offset = offset + 1;
      if (fvalue4 <= GenAddF(GenMulF(fvalue2, fvalue2), GenMulF(fvalue3, fvalue3)))
        break;
      if (word)
      {
        fvalue = GenAddF(fvalue, 1.0f);
        frame.f_7c = fvalue;
      }
      if (offset2 == offset)
        break;
      entry3 = (void *) GT_LOAD_P(GenVt_000bb1fc_ptr3, entry2->f_0);
    }

  }
  object6->f_4 = fvalue3;
  object6->f_0 = fvalue2;
  return fvalue;
}
