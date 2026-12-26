/* GT PSP EBOOT 0x00325858 - leaf helper */
#include "p2r9g_b12_00.h"
void p2r9g_p2r9g_b12_00_00325858(void *value, s32 value2, u8 *object3, u32 value4)
{
  Frame_00325858 frame;
  u8 *aux_ptr;
  u8 *temp_ptr;
  u8 *call_ptr;
  u32 offset;
  while (1)
  {
    FUN_0032536c(value, frame.slot_60);
    FUN_00325348(value);
    offset = 0;
    if (value4 < 0x41)
      break;
    do
    {
      aux_ptr = object3 + offset;
      call_ptr = frame.slot_60 + offset;
      temp_ptr = (u8 *) ((__INTPTR_TYPE__) (value2 + offset));
      offset = offset + 1;
      *temp_ptr = (*aux_ptr) ^ (*call_ptr);
    }
    while (offset != 0x40);
    object3 = object3 + 0x40;
    value2 = value2 + 0x40;
    value4 = value4 - 0x40;
  }

  aux_ptr = object3;
  if (value4 != 0)
  {
    while (1)
    {
      call_ptr = frame.slot_60 + offset;
      temp_ptr = (u8 *) ((__INTPTR_TYPE__) (value2 + offset));
      offset = offset + 1;
      *temp_ptr = (*aux_ptr) ^ (*call_ptr);
      if (value4 == offset)
        break;
      aux_ptr = object3 + offset;
    }

  }
  return;
}
