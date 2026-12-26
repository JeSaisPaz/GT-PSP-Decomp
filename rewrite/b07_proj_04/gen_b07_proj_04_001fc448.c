/* GT PSP EBOOT 0x001fc448 - leaf helper */
#include "b07_proj_04.h"
u32 gen_b07_proj_04_001fc448(u32 value, u32 value2)
{
  s32 state;
  s32 status;
  state = FUN_e041_00161ce8(value, value2, 0);
  if ((state == 0) || ((status = FUN_00164d94(value2), status == 0)))
  {
    return 0;
  }
  return 1;
}
