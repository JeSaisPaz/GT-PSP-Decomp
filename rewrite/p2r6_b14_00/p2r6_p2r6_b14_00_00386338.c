/* GT PSP EBOOT 0x00386338 - leaf helper */
#include "p2r6_b14_00.h"
void p2r6_p2r6_b14_00_00386338(u32 value, void *value2)
{
  void *aux_ptr;
  s32 offset;
  void *temp_ptr;
  (void) value;
  if (value2 == 0)
  {
    return;
  }
  FUN_00016774(value2);
  if ((value2 != ((void *) ((__INTPTR_TYPE__) (-0x354)))) && ((offset = 0x1e, (value2 + 0x354) != (value2 + 0x444))))
  {
    temp_ptr = value2 + 0x43c;
    do
    {
      offset = offset + (-1);
      FUN_4202_000a3548(temp_ptr);
      temp_ptr = ((u8 *) temp_ptr) + (-8);
    }
    while (offset != 0);
  }
  FUN_00360654(value2);
  return;
}
