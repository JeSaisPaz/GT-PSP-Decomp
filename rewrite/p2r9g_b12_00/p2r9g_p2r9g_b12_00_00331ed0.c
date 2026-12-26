/* GT PSP EBOOT 0x00331ed0 - leaf helper */
#include "p2r9g_b12_00.h"
u32 *p2r9g_p2r9g_b12_00_00331ed0(u32 value, u32 value2)
{
  u32 state;
  u32 *aux_ptr;
  u32 word;
  u32 *temp_ptr;
  u32 status;
  value2 = value2 & 0xff;
  temp_ptr = (u32 *) ((__INTPTR_TYPE__) (value & 0xfffffffc));
  word = *temp_ptr;
  if ((value & 3) != 0)
  {
    status = value2 ^ 0xff;
    switch (value & 3)
    {
      case 3:
        word = (word & 0xff00ffff) | (status << 0x10);

      case 2:
        word = (word & 0xffff00ff) | (status << 8);

      case 1:
        word = (word & 0xffffff00) | status;

    }

  }
  while (((((aux_ptr = temp_ptr, ((word & 0xff) != 0) && ((status = (word & 0xffff) >> 8, (word & 0xff) != value2)))) && ((aux_ptr = (u32 *) (((u8 *) temp_ptr) + 1), status != 0))) && ((state = (word & 0xffffff) >> 0x10, (status != value2) && ((aux_ptr = (u32 *) (((u8 *) temp_ptr) + 2), state != 0))))) && ((state != value2) && ((aux_ptr = (u32 *) (((u8 *) temp_ptr) + 3), ((word >> 0x18) != 0) && ((temp_ptr = (u32 *) (((u8 *) temp_ptr) + 4), (word >> 0x18) != value2))))))
  {
    word = *temp_ptr;
  }

  return aux_ptr;
}
/* gt-local-literal: compiler-generated switch jump table */
