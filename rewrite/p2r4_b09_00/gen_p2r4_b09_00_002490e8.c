/* GT PSP EBOOT 0x002490e8 - draw a text of `lines` lines, advancing by line_height after each */
#include "p2r4_b09_00.h"

void gen_p2r4_b09_00_002490e8(float line_height, Arg1Object_33759c *self, s8 *text, u32 value4, s32 lines, u32 value6_word, u32 value7)
{
  u8 value6 = (u8) value6_word;
  u8 measure_only = (u8) value7;
  s32 line;

  for (line = 0; line < lines; ++line)
  {
    s32 length = 0;
    s8 *copy;
    u8 align;
    float space;

    if (text != 0)
      while (text[length] != '\0' && text[length] != '\n')
        ++length;
    copy = __builtin_alloca(length + 16);
    FUN_650c_00378830(copy, text, length + 1);
    self->f32_28 = 0.0f;
    copy[length] = '\0';
    text += length + 1;
    FUN_00248fcc(self, copy, value4, value6, 1);
    if (self->f32_34 < self->f32_28)
      self->f32_34 = self->f32_28;
    align = self->u8_58 & 3;
    space = GenSubF(GenSubF(self->f32_50, self->f32_48), self->f32_28);
    if (align == 1)
      self->f32_28 = GenMulF(space, 0.5f);
    else if (align == 2)
      self->f32_28 = space;
    if (measure_only == 0)
      FUN_00248fcc(self, copy, value4, value6, 0);
    FUN_00248f24(line_height, self);
  }
}
