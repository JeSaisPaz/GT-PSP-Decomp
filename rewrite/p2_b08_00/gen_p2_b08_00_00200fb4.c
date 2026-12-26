/* GT PSP EBOOT 0x00200fb4 - leaf helper */
#include "p2_b08_00.h"
s32 gen_p2_b08_00_00200fb4(Arg0Object_b42fca *value, s32 value2)
{
  return (value->s32_a8 + (value2 * 0x60)) + 0x20;
}
