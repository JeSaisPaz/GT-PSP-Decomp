/* GT PSP EBOOT 0x00202ed8 - leaf helper */
#include "p2_b08_00.h"
void gen_p2_b08_00_00202ed8(Arg0Object_95caeb *value)
{
  s32 state;
  LocalView_p2_b08_00_00202ed8_tmp2 *object_ptr;
  s32 offset;
  value->u32_1a0 = value->u32_1a0 | 4;
  state = FUN_001f68a0(((void *) value) + 0x10c);
  if (0 < state)
  {
    offset = 0;
    do
    {
      object_ptr = FUN_001f5b34(((void *) value) + 0x10c, offset);
      offset = offset + 1;
      if (object_ptr->f32_c < 1.0f)
      {
        value->u32_1a0 = value->u32_1a0 & 0xfffffffb;
        return;
      }
    }
    while (state != offset);
  }
  return;
}
