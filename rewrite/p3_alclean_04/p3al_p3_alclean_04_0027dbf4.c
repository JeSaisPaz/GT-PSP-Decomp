/* GT PSP EBOOT 0x0027dbf4 - leaf helper */
#include "p3_alclean_04.h"
u32 p3al_p3_alclean_04_0027dbf4(void *value, void *value2)
{
  Frame_0027dbf4 frame;
  void *aux_ptr;
  u8 word;
  word = 0;
  FUN_6d07_0027d8a0(frame.slot_20, value, value2);
  if (frame.slot_20[0] != 0)
  {
    aux_ptr = FUN_67ec_00425370(value + 0x14, frame.slot_20);
    word = (value + 0x18) != aux_ptr;
  }
  FUN_4202_002579ec(frame.slot_20);
  return (u8) (word);
}
