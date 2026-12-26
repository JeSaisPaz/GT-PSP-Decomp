/* GT PSP EBOOT 0x0031b2b8 - leaf helper */
#include "p2r5_b12_00.h"
void *p2r5_p2r5_b12_00_0031b2b8(void *value)
{
  u8 *value_bytes = (u8 *) value;
  Frame_0031b2b8 frame;
  s8 state;
  void *aux_ptr;
  s32 status;
  void *temp_ptr;
  void *call_ptr;
  call_ptr = value_bytes + 0x10;
  do
  {
    while (1)
    {
      aux_ptr = FUN_0031b67c(call_ptr, frame.slot_30);
      status = FUN_0031b4dc(aux_ptr);
      state = FUN_0031b4f4(call_ptr, aux_ptr, frame.slot_30[0]);
      if (state == '\0')
        break;
      if (status == 0)
      {
        return 0;
      }
      state = FUN_0031b5dc(call_ptr, aux_ptr, status, frame.slot_30[0], frame.slot_30[0] + 1);
      if (state == '\0')
        break;
      temp_ptr = FUN_0031b67c(value, frame.slot_30);
      if (aux_ptr == temp_ptr)
      {
        FUN_0031b5dc(value, temp_ptr, status, frame.slot_30[0], frame.slot_30[0] + 1);
      }
      if (aux_ptr != ((void *) (value_bytes + 0x20)))
      {
        return aux_ptr;
      }
      FUN_0031b1c4(value, aux_ptr);
    }

  }
  while (1);
}
