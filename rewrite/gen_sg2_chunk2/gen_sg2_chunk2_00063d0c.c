/* GT PSP EBOOT 0x00063d0c - leaf helper */
#include "gen_sg2_chunk2.h"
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

void gen_sg2_chunk2_00063d0c(s32 value, GenObj_sg2_chunk2_arg1_197991 *object2)
{
  GenFrame_00063d0c frame;
  GenObj_sg2_chunk2_00063d0c_tmp *handle;
  GenObj_sg2_chunk2_00063d0c_ptr *entry;
  void *handle2;
  s32 offset;
  s32 state;
  float fvalue;
  GenObj_sg2_chunk2_00063d0c_tmp *entry2;
  entry2 = gen_callee_9ff35a_0008f788(value + 0x600);
  state = entry2->f_263c;
  if (0 < state)
  {
    offset = 0;
    handle2 = ((void *) entry2) + 0x230c;
    do
    {
      fvalue = GenBitsF32((u32) entry2->f_22c4);
      offset = offset + 1;
      entry = (void *) GT_LOAD_FN(GenVfn_00063d0c_1, GT_LOAD_P(GenVt_00063d0c_object2, object2->f_0)->f_1c)(object2, entry2->f_22f4);
      entry2 = ((void *) entry2) + 4;
      if (entry != 0)
      {
        GT_LOAD_FN(GenVfn_00063d0c_2, GT_LOAD_P(GenVt_00063d0c_ptr, entry->f_0)->f_10)(entry, frame.f_40);
        gen_callee_135ce2_000639d4(GenBitsF32((u32) 0x42480000), fvalue, GenBitsF32((u32) 0x3f800000), value, frame.f_40, handle2);
      }
      handle2 = (void *) (((u8 *) handle2) + 0x80);
    }
    while (state != offset);
  }
  return;
}
