/* GT PSP EBOOT 0x0044535c - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void r8u_t31_0044535c(s32 value, s32 value2, s32 value3, s16 value4, GenObj_t31_arg4_9bbca5 *object5)
{
  GenFrame_0044535c frame;
  s16 word;
  s32 offset;
  s32 result;
  s16 word2;
  s32 word3;
  offset = (value2 * 2) + 2;
  frame.f_20 = object5->f_0;
  GT_STORE_P(frame.f_1c , GT_LOAD_P(void, object5->f_4));
  word3 = value2;
  if (offset < value3)
  {
    result = value2;
    while (1)
    {
      word3 = offset + (-1);
      word = *((s16 *) R8U_P(R8U_P((offset * 2) + value)));
      word2 = *((s16 *) R8U_P(R8U_P((word3 * 2) + value)));
      if ((*((float *) R8U_P(R8U_P(((GT_LOAD_P(struct R8U_PtrBox, frame.f_1c)->f_0 + (word2 * 0xf0)) + (frame.f_20 * 4)) + 0x98)))) <= (*((float *) R8U_P(R8U_P(((GT_LOAD_P(struct R8U_PtrBox, frame.f_1c)->f_0 + (word * 0xf0)) + (frame.f_20 * 4)) + 0x98)))))
      {
        word3 = offset;
        word2 = word;
      }
      offset = (word3 * 2) + 2;
      *((s16 *) R8U_P(R8U_P((result * 2) + value))) = word2;
      if (value3 <= offset)
        break;
      result = word3;
    }

  }
  result = word3;
  if (value3 == offset)
  {
    result = offset + (-1);
    *((u16 *) R8U_P(R8U_P((word3 * 2) + value))) = *((u16 *) R8U_P(R8U_P((result * 2) + value)));
  }
  gen_callee_0044529c(value, result, value2, (s32) value4, &frame.f_20);
  return;
}
