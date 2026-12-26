/* GT PSP EBOOT 0x00317b44 - leaf helper */
#include "gen_bulk2_2c_m.h"

void gen_2c_m_00317b44(GenObj_2c_m_arg0_600614 *object)
{
  s32 word;
  s32 offset;
  u32 offset2;
  u32 state;
  state = object->f_c;
  object->f_c = object->f_0;
  offset2 = ((s32) (object->f_0 + 1)) % 5;
  object->f_10 = state;
  object->f_0 = offset2;
  do
  {
    offset = offset2 + 1;
    if (object->f_4 == offset2)
    {
      word = (s32) (((u64) (((s64) offset) * 0x66666667)) >> 0x20);
    }
    else
    {
      word = (s32) (((u64) (((s64) offset) * 0x66666667)) >> 0x20);
      if ((object->f_8 != offset2) && (offset2 != state))
      {
        object->f_14 = object->f_14 & (~(1 << (offset2 & 0x1f)));
        return;
      }
    }
    offset2 = offset + (((word >> 1) - (offset >> 0x1f)) * (-5));
    object->f_0 = offset2;
  }
  while (1);
}
