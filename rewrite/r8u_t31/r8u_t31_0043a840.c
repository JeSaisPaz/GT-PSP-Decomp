/* GT PSP EBOOT 0x0043a840 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void r8u_t31_0043a840(s32 value, s32 value2)
{
  GenFrame_0043a840 frame;
  u8 word;
  GenObj_t31_0043a840_ptr *entry;
  s32 offset;
  s32 offset2;
  s32 offset3;
  offset3 = (value2 - value) >> 3;
  if (1 < offset3)
  {
    offset2 = (offset3 + (-2)) / 2;
    entry = (GenObj_t31_0043a840_ptr *) R8U_P(R8U_P((offset2 * 8) + value));
    offset = 0;
    do
    {
      frame.f_30 = entry->f_0;
      frame.f_2c = entry->f_4;
      entry = R8U_P(R8U_A((void *) entry) + (-8));
      gen_callee_0043a6f0(value, offset2 - offset, offset3, &frame.f_30);
      word = offset2 != offset;
      offset = offset + 1;
    }
    while (word);
  }
  return;
}
