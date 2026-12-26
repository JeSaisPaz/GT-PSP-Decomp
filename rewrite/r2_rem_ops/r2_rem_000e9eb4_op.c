/* GT PSP EBOOT 0x000e9eb4 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

void r2_rem_000e9eb4_op(GenObj_rem_arg0_827d21 *value)
{
  GenFrame_000e9eb4 frame;
  u8 word;
  s32 offset;
  u8 word2;
  u32 offset2;
  s32 result;
  u8 *handle;
  s32 offset3;
  s32 offset4;
  if (value->f_4c8 == 2)
  {
    gen_callee_a875ed_003304e0(((void *) value) + 0x1c8);
    offset4 = 2;
    word = 0;
    offset3 = 0;
    handle = ((void *) value) + 0x4c0;
    do
    {
      result = 0x3fc;
      word2 = (*handle) - 1;
      offset = ((u32) word2) * 0x3fc;
      if ((*handle) != 0)
      {
        offset2 = value->f_4d0;
        offset4 = offset4 + (-1);
        word = 1;
        *handle = word2;
        frame.f_420 = 0xfc;
        if (offset2 < (offset + 0x3fcU))
        {
          result = offset2 + (((u32) word2) * (-0x3fc));
          frame.f_420 = (u8) result;
        }
        frame.f_41e = 0;
        frame.f_41f = word2;
        gen_callee_95a13e_00375a88(frame.f_41c, ((void *) GT_LOAD_P(void, value->f_4cc)) + offset, result);
        GT_LOAD_FN(GenVfn_000e9eb4_1, GT_LOAD_P(GenVt_000e9eb4_obj1, ((GenObj_rem_000e9eb4_obj1 *) GT_LOAD_P(void, value->f_538))->f_0)->f_f4)(GT_LOAD_P(void, value->f_538), 2, offset3, 7, &frame.f_420, 0x400);
        if (offset4 == 0)
        {
          word = 1;
          break;
        }
      }
      offset3 = offset3 + 1;
      handle = ((void *) (((void *) value) + 0x4c0)) + offset3;
    }
    while (offset3 != 4);
    gen_callee_bdf83c_0033057c(((void *) value) + 0x1c8);
    if ((!word) && (value->f_4c8 == 2))
    {
      value->f_4c8 = 0;
    }
  }
  return;
}
