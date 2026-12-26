/* GT PSP EBOOT 0x00124920 - leaf helper */
#include "p2r3_b04_00.h"
void gen_p2r3_b04_00_00124920(Arg0Object_f4f86e *value, u32 value2_word, u32 value3_word, u32 value4_word)
{
  u8 value2 = (u8) value2_word;
  u8 value3 = (u8) value3_word;
  u8 value4 = (u8) value4_word;
  LocalView_p2r3_b04_00_00124920_tmp *aux_ptr;
  LocalView_p2r3_b04_00_00124920_tmp *state;
  value->s8_1fbc = value2;
  value->s8_1fbd = value3;
  value->s8_1fbe = value4;
  if (((value2 == '\0') && (value3 == '\0')) && (value4 == '\0'))
  {
    value->u32_1fc0 = 0;
  }
  else
  {
    value->u32_1fc0 = 1;
  }
  value->u32_1fc8 = 0;
  value->u8_1fcc = 0;
  value->u8_1fcd = 0;
  value->u8_204c = 0;
  value->u32_2050 = 0;
  value->u8_2054 = 0;
  value->u32_219c = 0;
  value->u32_21a0 = 0;
  state = (LocalView_p2r3_b04_00_00124920_tmp *) FUN_73c9_001233b4(value);
  if (state == 0)
  {
    state = (LocalView_p2r3_b04_00_00124920_tmp *) FUN_001233d8(value);
    state->u32_8 = 1;
  }
  else
  {
    state = (LocalView_p2r3_b04_00_00124920_tmp *) FUN_001233d8(value);
    state->u32_8 = 0;
  }
  value->u8_1fc6 = 1;
  value->u8_2105 = 0;
  return;
}
