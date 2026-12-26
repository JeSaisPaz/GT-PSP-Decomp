/* GT PSP EBOOT 0x0046918c - leaf helper */
#include "r8u_t25.h"

u64 r8u_t25_0046918c(u32 value, GenObj_t25_arg2_cd63f9 *object2, GenObj_t25_arg2_cd63f9 *object3, GenObj_t25_arg3_8c1e43 *value4, u32 *object5, u32 *object6)
{
  GenFrame_0046918c frame;
  u32 word;
  u32 word2;
  u64 result;
  word2 = value4->f_c;
  frame.f_44 = object3->f_0;
  frame.f_38 = object2->f_4;
  frame.f_3c = object2->f_0;
  frame.f_40 = object3->f_4;
  value4->f_c = (word2 & 0xffffffb5) | 8;
  result = gen_callee_0046856c(value, &frame.f_3c, &frame.f_44, value4, object5, frame.f_50);
  word = *object5;
  value4->f_c = word2;
  if ((word & 4) == 0)
  {
    *object6 = frame.f_50[0];
  }
  return result;
}
