/* GT PSP EBOOT 0x002e627c - leaf helper */
#include "gen_bulk2_2c_e.h"

u32 gen_2c_e_002e627c(u32 value, u32 *object2, void *value3, u32 value4)
{
  GenFrame_002e627c frame;
  u32 result;
  u32 result2;
  s32 index;
  s8 *cursor;
  cursor = &frame.f_40;
  result = gen_callee_002e6178(value, &frame.f_40, 0x20, gen_arru8_0048dd1c);
  if (frame.f_40 == '\0')
  {
    if (object2 != 0)
    {
      *object2 = value4;
    }
  }
  else
  {
    do
    {
      index = (s32) frame.f_40;
      cursor = cursor + 1;
      if ((gen_arru8_00492bd9[index] & 4) == 0)
      {
        if (index == 0x2d)
        {
          frame.f_40 = *cursor;
        }
        else
        {
          if (index != 0x2b)
          {
            if (index != 0x2e)
            {
              if (object2 == 0)
              {
                return result;
              }
              result2 = gen_callee_002e60f0(value3, &frame.f_40, value4);
              *object2 = result2;
              return result;
            }
            goto label_1;
          }
          frame.f_40 = *cursor;
        }
      }
      else
      {
        label_1:
        frame.f_40 = *cursor;

      }
    }
    while (frame.f_40 != '\0');
    if (object2 != 0)
    {
      result2 = gen_callee_00373bfc(&frame.f_40);
      *object2 = result2;
    }
  }
  return result;
}
