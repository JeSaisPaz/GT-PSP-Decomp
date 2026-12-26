/* GT PSP EBOOT 0x000cb168 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 r2_rem_000cb168_op(GenObj_rem_arg0_3db0d6 *value, GenObj_rem_arg1_435314 *object2)
{
  s32 state;
  s32 state2;
  u32 word;
  s32 offset;
  s32 offset2;
  s32 offset3;
  s32 offset4;
  s32 offset5;
  state = GT_LOAD_FN(GenVfn_000cb168_1, GT_LOAD_P(GenVt_000cb168_object2, object2->f_0)->f_8c)(object2, object2);
  if (state < 1)
  {
    word = 1;
  }
  else
  {
    offset = 0;
    offset5 = 0;
    offset4 = 0;
    offset3 = 0;
    offset2 = 0;
    do
    {
      state2 = GT_LOAD_FN(GenVfn_000cb168_2, GT_LOAD_P(GenVt_000cb168_object2, object2->f_0)->f_9c)(object2, offset);
      offset2 = offset2 + ((u32) (state2 != 0));
      state2 = GT_LOAD_FN(GenVfn_000cb168_2, GT_LOAD_P(GenVt_000cb168_object2, object2->f_0)->f_90)(object2, offset);
      offset3 = offset3 + ((u32) (state2 != 0));
      state2 = GT_LOAD_FN(GenVfn_000cb168_2, GT_LOAD_P(GenVt_000cb168_object2, object2->f_0)->f_94)(object2, offset);
      offset4 = offset4 + ((u32) (state2 != 0));
      state2 = GT_LOAD_FN(GenVfn_000cb168_2, GT_LOAD_P(GenVt_000cb168_object2, object2->f_0)->f_98)(object2, offset);
      offset = offset + 1;
      offset5 = offset5 + ((u32) (state2 != 0));
    }
    while (state != offset);
    word = 1;
    if (offset2 != 0)
    {
      offset = GT_LOAD_FN(GenVfn_000cb168_1, GT_LOAD_P(GenVt_000cb168_object2, object2->f_0)->f_88)(object2, 0);
      if (offset < 1)
      {
        word = 2;
        if ((((state != offset3) && (state != offset4)) && (state != offset5)) && ((word = 0, value->f_28 <= value->f_140)))
        {
          word = 2;
        }
      }
      else
      {
        word = 2;
      }
    }
  }
  return word;
}
