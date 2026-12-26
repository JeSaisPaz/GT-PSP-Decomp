/* GT PSP EBOOT 0x0032040c - leaf helper */
#include "gen_bulk2_2c_p.h"

s32 gen_2c_p_0032040c(GenObj_2c_p_arg0_0ca5b8 *value, s32 value2, s32 value3)
{
  u8 word;
  s32 offset;
  s32 offset2;
  void *handle;
  offset2 = 0;
  if (value->f_9c == '\0')
  {
    offset2 = 0;
    handle = ((u8 *) value) + 0x1c;
    do
    {
      gen_callee_003304e0(handle);
      if (value->f_9c != '\0')
      {
        word = 0;
        label_1:
        gen_callee2_0033057c(handle);

        if (word)
        {
          gen_callee_00324c74(((void *) value) + 0x44);
          return offset2;
        }
        return offset2;
      }
      offset = gen_callee_00320c1c(value, value2, value3);
      value3 = value3 - offset;
      offset2 = offset2 + offset;
      if (value3 == 0)
      {
        word = 1;
        if (offset == 0)
        {
          word = 0;
        }
        goto label_1;
      }
      value2 = value2 + (offset * value->f_14);
      gen_callee_0033057c(handle);
      gen_callee_00324c74(((void *) value) + 0x44);
      gen_callee_00324c44(((void *) value) + 0x70);
    }
    while (value->f_9c == '\0');
  }
  return offset2;
}
