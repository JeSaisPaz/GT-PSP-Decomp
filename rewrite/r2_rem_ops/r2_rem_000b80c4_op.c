/* GT PSP EBOOT 0x000b80c4 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

float r2_rem_000b80c4_op(float fvalue, GenObj_rem_arg1_d39041 *object2, s32 value3, u32 value4, GenObj_rem_arg4_c76783 *object5)
{
  GenFrame_000b80c4 frame;
  float fvalue2;
  GenObj_rem_000b80c4_ptr *entry;
  s32 offset;
  float fvalue3;
  float fvalue4;
  float fvalue5;
  frame.f_9c = 2;
  if (value3 != 4)
  {
    frame.f_9c = 0;
  }
  offset = 10;
  fvalue5 = 0.040000003f;
  frame.f_a0 = 1;
  frame.f_8c = 0;
  frame.f_98 = value3;
  frame.f_94 = value4;
  frame.f_90 = fvalue;
  entry = (void *) GT_LOAD_FN(GenVfn_000b80c4_1, GT_LOAD_P(GenVt_000b80c4_object2, object2->f_0)->f_1c)(object2);
  GT_LOAD_FN(GenVfn_000b80c4_2, GT_LOAD_P(GenVt_000b80c4_ptr, entry->f_0)->f_8)(entry, object2, &frame.f_a0);
  fvalue2 = frame.f_78;
  fvalue4 = frame.f_74;
  do
  {
    fvalue = GenAddF(fvalue, 0.5f);
    offset = offset + (-1);
    frame.f_90 = fvalue;
    GT_LOAD_FN(GenVfn_000b80c4_2, GT_LOAD_P(GenVt_000b80c4_ptr, entry->f_0)->f_8)(entry, object2, &frame.f_a0);
    fvalue3 = GenSubF(frame.f_78, fvalue2);
    if (fvalue5 <= GenAddF(GenMulF(fvalue3, fvalue3), GenMulF(GenSubF(frame.f_74, fvalue4), GenSubF(frame.f_74, fvalue4))))
      break;
  }
  while (offset != 0);
  if (object5 != 0)
  {
    object5->f_8 = frame.f_70;
    object5->f_0 = fvalue2;
    object5->f_4 = fvalue4;
  }
  return gen_callee_94cd5f_00346430(GenNegF(fvalue3), GenSubF(frame.f_74, fvalue4));
}
