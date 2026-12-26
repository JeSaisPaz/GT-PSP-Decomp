/* GT PSP EBOOT 0x0011d9e8 - leaf helper */
#include "g2m_b04.h"
u32 gen_g2m_b04_0011d9e8(Arg0Object_646cca *value)
{
  u8 state;
  u32 word;
  u32 data_word;
  s32 status;
  data_word = value->u32_21c;
  word = data_word;
  switch (value->s32_1fc)
  {
    case 0:
      state = value->u8_24c;
      word = (data_word & 0xfffffffe) | 4;
      if (state == '\0')
    {
      if (value->u8_24d != '\0')
      {
        status = value->s32_284;
        goto label_1;
      }
      if (value->u8_24f != '\0')
      {
        status = value->s32_284;
        goto label_1;
      }
      word = (data_word & 0xfffffffe) | 0x14;
    }
      break;

    case 5:
      state = value->u8_24c;
      label_2:
    word = word & 0xfffffffe;

      break;

    case 0x1a:
      state = value->u8_24c;
      word = data_word | 0x20;
      if (state != '\0')
      goto label_2;
      if (value->u8_24d == '\0')
    {
      if (value->u8_24f != '\0')
      {
        status = value->s32_284;
        goto label_1;
      }
      word = data_word | 0x30;
    }
    else
    {
      word = (data_word & 0xfffffffe) | 0x20;
    }
      break;

    case 0x1c:

    case 0x1d:

    case 0x1f:

    case 0x20:
      word = data_word | 0x60;

    default:
      state = value->u8_24c;
      if ((value->s32_1fc - 0x1eU) < 3)
    {
      word = word | 0x800;
    }

  }

  status = value->s32_284;
  label_1:
  if (state != '\0')
  {
    word = word | 0x400;
  }

  if ((status == 3) || (status == 5))
  {
    if (value->u8_24e == '\0')
    {
      return word;
    }
    word = word & 0xfffffffe;
  }
  return word;
}
/* gt-local-literal: compiler-generated switch jump table */
