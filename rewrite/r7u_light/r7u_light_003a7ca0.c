/* GT PSP EBOOT 0x003a7ca0 - leaf helper */
#include "r7u_light.h"

void r7u_light_003a7ca0(u32 value, s32 value2_word, s32 value3_word)
{
  s8 value2 = (s8) value2_word;
  s8 value3 = (s8) value3_word;
  r7u_callee_00090cc8(value, ((s32) value3) - ((s32) value2));
  return;
}
