/* GT PSP EBOOT 0x0041760c - leaf helper */
#include "p2_b16_00.h"
u32 gen_p2_b16_00_0041760c(Arg0Object_97e6af *value, u8 *object2, u32 value3)
{
  u8 word;
  s32 offset;
  u8 *aux_ptr;
  u32 delta;
  s32 distance;
  u32 stride;
  u32 amount;
  u32 state;
  delta = 0x100 - value->s32_c;
  if (value3 < delta)
  {
    delta = value3;
  }
  if (delta == 0)
  {
    return 0;
  }
  distance = value->s32_4;
  stride = 0;
  amount = delta + distance;
  aux_ptr = ((u8 *) (((void *) value) + distance)) + 0x10;
  state = delta;
  if (0xff < amount)
  {
    if ((-distance) != (-0x100))
    {
      offset = 0;
      do
      {
        word = *object2;
        offset = offset + 1;
        object2 = object2 + 1;
        *aux_ptr = word;
        aux_ptr = aux_ptr + 1;
      }
      while (((-distance) + 0x100) != offset);
    }
    state = amount - 0x100;
    aux_ptr = ((void *) value) + 0x10;
    amount = state;
    if (state == 0)
      goto label_1;
    stride = 0;
  }
  do
  {
    word = *object2;
    stride = stride + 1;
    object2 = object2 + 1;
    *aux_ptr = word;
    aux_ptr = aux_ptr + 1;
  }
  while (state != stride);
  label_1:
  value->u32_4 = amount;

  value->u32_c = delta + value->s32_c;
  return delta;
}
