/* GT PSP EBOOT 0x002e4118 - leaf helper */
#include "g2m_b11.h"
void gen_g2m_b11_002e4118(Arg0Object_77d7cf *value, Arg1Object_32c630 *value2)
{
  u8 word;
  u32 data_word;
  s32 state;
  s32 offset;
  offset = value2->s32_8;
  state = value2->s32_c;
  data_word = value2->u32_4;
  switch (offset)
  {
    case 0:
      word = state < 0;
      if (3 < state)
    {
      state = 3;
    }
      if (word)
    {
      state = 0;
    }
      break;

    case 1:
      if (state < 0)
    {
      state = 0;
    }
      break;

    case 2:

    case 3:

    case 4:
      value->u32_98 = value->u32_98 | (1 << (data_word & 0x1f));
      if (state == 0x7f)
    {
      state = 0x80;
    }
      break;

    case 5:
      value->u32_9c = value->u32_9c | (1 << (data_word & 0x1f));
      if (state == 0x7f)
    {
      state = 0x80;
    }

  }

  *((s8 *) ((((u8 *) (((void *) value) + (data_word * 6))) + offset) + 0x38)) = (s8) state;
  return;
}
/* gt-local-literal: compiler-generated switch jump table */
