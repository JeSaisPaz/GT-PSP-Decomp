/* GT PSP EBOOT 0x000f1c8c - leaf helper */
#include "p2_b03_00.h"
s32 gen_p2_b03_00_000f1c8c(Arg0Object_bd4cc2 *value)
{
  s32 state;
  state = value->s32_8;
  if (state != 0)
  {
    FUN_000f1c54(value, &value->s32_8, state);
    FUN_000f1bb8(value, ((void *) value) + 4, state);
  }
  return state;
}
