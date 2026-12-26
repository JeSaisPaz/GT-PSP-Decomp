/* GT PSP EBOOT 0x000593a0 - leaf helper */
#include "p3_alclean_00.h"
void p3al_p3_alclean_00_000593a0(void *value)
{
  void *aux_ptr;
  s32 offset;
  if ((value != ((void *) ((__INTPTR_TYPE__) (-0x128)))) && ((value + 0x128) != (value + 0x188)))
  {
    offset = 2;
    aux_ptr = value + 0x158;
    while (1)
    {
      offset = offset + (-1);
      FUN_000938b4(aux_ptr);
      if (offset == 0)
        break;
      aux_ptr = ((u8 *) aux_ptr) + (-0x30);
    }

  }
  FUN_4202_000a3548(value + 0x120);
  if ((value != ((void *) ((__INTPTR_TYPE__) (-0xb8)))) && ((value + 0xb8) != (value + 0x118)))
  {
    offset = 2;
    aux_ptr = value + 0xe8;
    while (1)
    {
      offset = offset + (-1);
      FUN_000938b4(aux_ptr);
      if (offset == 0)
        break;
      aux_ptr = ((u8 *) aux_ptr) + (-0x30);
    }

  }
  if ((value != ((void *) ((__INTPTR_TYPE__) (-0x58)))) && ((value + 0x58) != (value + 0xb8)))
  {
    offset = 2;
    aux_ptr = value + 0x88;
    do
    {
      offset = offset + (-1);
      FUN_000938b4(aux_ptr);
      aux_ptr = ((u8 *) aux_ptr) + (-0x30);
    }
    while (offset != 0);
  }
  FUN_4202_000a3548(value + 0x50);
  return;
}
