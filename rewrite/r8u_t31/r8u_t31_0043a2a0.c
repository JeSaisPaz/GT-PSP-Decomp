/* GT PSP EBOOT 0x0043a2a0 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

void r8u_t31_0043a2a0(s32 value, s32 value2, s32 value3, u32 value4, u32 value5, u32 value6)
{
  s32 offset;
  GenObj_t31_0043a2a0_ptr2 *entry;
  s32 offset2;
  GenObj_t31_0043a2a0_ptr2 *entry2;
  u32 word;
  s32 offset3;
  (void) value4;
  offset3 = (value2 + (-1)) / 2;
  if (value2 <= value3)
  {
    offset = value2 << 3;
    goto label_1;
  }
  entry2 = (GenObj_t31_0043a2a0_ptr2 *) R8U_P(R8U_P(value + (offset3 * 8)));
  if (((s32) value6) < ((s32) entry2->f_4))
  {
    offset = offset3 + (-1);
  }
  else
  {
    offset = value2 << 3;
    if (entry2->f_4 != value6)
      goto label_1;
    offset = offset3 + (-1);
    if (entry2->f_0 <= value5)
    {
      offset = value2 << 3;
      goto label_1;
    }
  }
  while (1)
  {
    word = entry2->f_4;
    entry = (void *) ((GenObj_t31_0043a2a0_ptr2 *) R8U_P(R8U_P((value2 * 8) + value)));
    offset2 = offset / 2;
    entry->f_0 = entry2->f_0;
    entry->f_4 = word;
    entry2 = (GenObj_t31_0043a2a0_ptr2 *) R8U_P(R8U_P(value + (offset2 * 8)));
    if (offset3 <= value3)
      break;
    if ((((s32) entry2->f_4) <= ((s32) value6)) && ((offset = offset3 << 3, (entry2->f_4 != value6) || ((offset = offset3 << 3, entry2->f_0 <= value5)))))
      goto label_1;
    offset = offset2 + (-1);
    value2 = offset3;
    offset3 = offset2;
  }

  offset = offset3 << 3;
  label_1:
  *((u32 *) R8U_P(R8U_P(offset + value))) = value5;

  ((u32 *) R8U_P(R8U_P(offset + value)))[1] = value6;
  return;
}
