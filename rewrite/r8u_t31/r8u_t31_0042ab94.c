/* GT PSP EBOOT 0x0042ab94 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void r8u_t31_0042ab94(s32 value, s32 value2, s32 value3, u32 value4, GenObj_t31_arg4_de0640 *object5)
{
  GenFrame_0042ab94 frame;
  s32 offset;
  s32 state;
  u32 *handle;
  u32 *handle2;
  s32 result;
  s32 word;
  offset = (value2 * 2) + 2;
  word = value2;
  frame.f_40 = value4;
  if (offset < value3)
  {
    (void) state;
    result = value2;
    while (1)
    {
      word = offset + (-1);
      handle = (u32 *) R8U_P(R8U_P((word * 4) + value));
      handle2 = (u32 *) R8U_P(R8U_P((offset * 4) + value));
      state = GT_LOAD_FN(GenVfn_0042ab94_1, GT_LOAD_P(GenVt_0042ab94_object5, object5->f_0)->f_8)(object5, handle2, handle);
      if (state == 0)
      {
        handle = handle2;
        word = offset;
      }
      handle2 = (u32 *) R8U_P(R8U_P((result * 4) + value));
      if (R8U_A(handle2) != R8U_A(handle))
      {
        gen_callee_00257ad8(handle2, *handle);
      }
      offset = (word * 2) + 2;
      if (value3 <= offset)
        break;
      (void) state;
      result = word;
    }

  }
  result = word;
  if (value3 == offset)
  {
    result = offset + (-1);
    handle2 = (u32 *) R8U_P(R8U_P((word * 4) + value));
    handle = (u32 *) R8U_P(R8U_P((result * 4) + value));
    if (R8U_A(handle2) != R8U_A(handle))
    {
      gen_callee_00257ad8(handle2, *handle);
    }
  }
  gen_callee_00272abc(frame.f_50, R8U_P(frame.f_40));
  gen_callee_0042aa68(value, result, value2, frame.f_50, object5);
  gen_callee_002579ec(frame.f_50);
  return;
}
