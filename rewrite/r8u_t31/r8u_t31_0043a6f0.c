/* GT PSP EBOOT 0x0043a6f0 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void r8u_t31_0043a6f0(s32 value, s32 value2, s32 value3, GenObj_t31_arg3_aa8212 *object4)
{
  GenFrame_0043a6f0 frame;
  GenObj_t31_0043a6f0_ptr *entry;
  GenObj_t31_0043a6f0_ptr *entry2;
  s32 word;
  u32 word2;
  s32 offset;
  s32 result;
  frame.f_1c = object4->f_4;
  frame.f_20 = object4->f_0;
  offset = (value2 * 2) + 2;
  word = value2;
  if (offset < value3)
  {
    result = value2;
    do
    {
      word = offset + (-1);
      entry = (GenObj_t31_0043a6f0_ptr *) R8U_P(R8U_P((word * 8) + value));
      entry2 = (void *) ((GenObj_t31_0043a6f0_ptr *) R8U_P(R8U_P((offset * 8) + value)));
      if (((float) entry->f_4) <= ((float) entry2->f_4))
      {
        entry = entry2;
        word = offset;
      }
      word2 = entry->f_0;
      offset = (word * 2) + 2;
      entry2 = (void *) ((GenObj_t31_0043a6f0_ptr *) R8U_P(R8U_P((result * 8) + value)));
      entry2->f_4 = entry->f_4;
      entry2->f_0 = word2;
      result = word;
    }
    while (offset < value3);
  }
  result = word;
  if (value3 == offset)
  {
    result = offset + (-1);
    entry = (GenObj_t31_0043a6f0_ptr *) R8U_P(R8U_P((result * 8) + value));
    word2 = entry->f_0;
    entry2 = (void *) ((GenObj_t31_0043a6f0_ptr *) R8U_P(R8U_P((word * 8) + value)));
    entry2->f_4 = entry->f_4;
    entry2->f_0 = word2;
  }
  gen_callee_0043a628(value, result, value2, &frame.f_20);
  return;
}
