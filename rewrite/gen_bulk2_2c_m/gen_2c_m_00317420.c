/* GT PSP EBOOT 0x00317420 - leaf helper */
#include "gen_bulk2_2c_m.h"

u32 gen_2c_m_00317420(s32 value)
{
  GenFrame_00317420 frame;
  u16 word;
  u8 word2;
  s32 word3;
  s32 offset;
  s32 state;
  s32 state2;
  s32 offset2;
  s32 word4;
  s32 state3;
  word3 = (value + (-0x1a4452)) % 0x23ab1;
  offset2 = 0x5b4;
  state = word3 / 0x8eac;
  word4 = word3 % 0x8eac;
  state2 = 0x18;
  if (state == 4)
  {
    state = 3;
  }
  else
  {
    state2 = word4 / 0x5b5;
    offset2 = word4 % 0x5b5;
  }
  state3 = gen_callee_00317268(offset2, gen_arru8_0048f2a0, 5);
  word2 = state3 == 3;
  if (state2 == 0x18)
  {
    word2 = (state3 == 3) && (state == 3);
  }
  word = *((u16 *) (void *) ((u8 *) gen_arru16_0048f2a0 + (state3 * 2)));
  offset = gen_callee_00317268(offset2 - ((u32) word), gen_arru8_0048f26c + (((u32) word2) * 0x1a), 0xd);
  frame.f_2e = (((u32) (((u32) ((((s8) (offset2 - ((u32) word))) - ((s8) (*((u16 *) (void *) ((u8 *) gen_arru16_0048f26c + (((((u32) word2) * 0xd) + offset) * 2)))))) + '\x01')) & 255)) << 8) | (((u32) (((s8) offset) + '\x01')) & 255);
  return (((u32) ((u16) frame.f_2e)) << 16) | ((u16) (((((((s16) state) + (((s16) ((value + (-0x1a4452)) / 0x23ab1)) * 4)) * 100) + (((s16) state2) * 4)) + ((s16) state3)) + 1));
}
