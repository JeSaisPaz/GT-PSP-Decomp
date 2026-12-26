/* GT PSP EBOOT 0x0043bc14 - leaf helper */
#include "r8u_t31.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"

s32 r8u_t31_0043bc14(s32 value, s32 value2, GenObj_t31_arg2_31e67e *object3)
{
  s32 state;
  GenObj_t31_0043bc14_ptr *entry;
  s32 offset;
  s32 offset2;
  s32 state2;
  s32 offset3;
  state = value2 - value;
  state2 = object3->f_0;
  offset3 = object3->f_4;
  if (0 < (state >> 5))
  {
    if ((*((s32 *) R8U_P(R8U_P(value + offset3)))) == state2)
    {
      return value;
    }
    if ((*((s32 *) R8U_P(R8U_P((offset3 + value) + 8)))) == state2)
    {
      return value + 8;
    }
    if ((*((s32 *) R8U_P(R8U_P((offset3 + value) + 0x10)))) == state2)
    {
      return value + 0x10;
    }
    if ((*((s32 *) R8U_P(R8U_P((offset3 + value) + 0x18)))) == state2)
    {
      return value + 0x18;
    }
    offset2 = 0;
    entry = (GenObj_t31_0043bc14_ptr *) R8U_P(R8U_P(value + offset3));
    offset = value;
    while (value = offset + 0x20, ((state >> 5) + (-1)) != offset2)
    {
      offset2 = offset2 + 1;
      if (entry->f_20 == state2)
      {
        return value;
      }
      if (entry->f_28 == state2)
      {
        return offset + 0x28;
      }
      if (entry->f_30 == state2)
      {
        return offset + 0x30;
      }
      if (entry->f_38 == state2)
      {
        return offset + 0x38;
      }
      entry = (void *) (&entry->f_20);
      offset = value;
    }

    state = value2 - value;
  }
  state = state >> 3;
  if (state != 2)
  {
    if (state != 3)
    {
      if (state != 1)
      {
        return value2;
      }
      goto label_1;
    }
    if ((*((s32 *) R8U_P(R8U_P(value + offset3)))) == state2)
    {
      return value;
    }
    value = value + 8;
  }
  if ((*((s32 *) R8U_P(R8U_P(value + offset3)))) == state2)
  {
    return value;
  }
  value = value + 8;
  label_1:
  if ((*((s32 *) R8U_P(R8U_P(value + offset3)))) == state2)
  {
    return value;
  }

  return value2;
}
