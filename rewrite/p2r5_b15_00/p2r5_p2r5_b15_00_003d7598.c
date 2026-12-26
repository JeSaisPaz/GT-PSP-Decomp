/* GT PSP EBOOT 0x003d7598 - leaf helper */
#include "p2r5_b15_00.h"
void p2r5_p2r5_b15_00_003d7598(void *value, s32 value2, s32 value3, u32 value4, u32 value5, u32 value6)
{
  s32 offset;
  LocalView_p2r5_b15_00_003d7598_ptr *object_ptr;
  u32 state;
  u32 status;
  s32 word;
  (void) value4;
  word = (value2 + (-1)) / 2;
  if (value2 <= value3)
  {
    offset = value2 << 3;
    goto label_1;
  }
  object_ptr = (word * 8) + value;
  status = object_ptr->u32_4;
  state = object_ptr->u32_0;
  if (((s32) value6) <= ((s32) status))
  {
    offset = value2 << 3;
    if (status != value6)
      goto label_1;
    if (value5 <= state)
    {
      offset = value2 << 3;
      goto label_1;
    }
  }
  do
  {
    do
    {
      offset = word;
      object_ptr = (value2 * 8) + value;
      word = (offset + (-1)) / 2;
      object_ptr->u32_0 = state;
      object_ptr->u32_4 = status;
      object_ptr = (word * 8) + value;
      if (offset <= value3)
        goto label_2;
      status = object_ptr->u32_4;
      state = object_ptr->u32_0;
      value2 = offset;
    }
    while (((s32) status) < ((s32) value6));
    if (status != value6)
    {
      offset = offset << 3;
      goto label_1;
    }
  }
  while (state < value5);
  label_2:
  offset = offset << 3;

  label_1:
  *((u32 *) (offset + value)) = value5;

  ((u32 *) (offset + value))[1] = value6;
  return;
}
