/* GT PSP EBOOT 0x0034eb70 - leaf helper */
#include "gen_bulk2_33_c.h"

u32 gen_33_c_0034eb70(u32 *object, s32 value2, u32 value3, u32 value4, s32 value5, u32 value6, u32 value7, u32 value8)
{
  (void) value6;
  (void) value7;
  (void) value8;
  s32 state;
  u32 word;
  u32 *handle;
  s32 word2;
  (void) value4;
  word2 = 4;
  handle = ((void *) object) + 32;
  state = gen_callee_0034e870(object, value2, value3, value5);
  if (value5 != 3)
  {
    word2 = 2;
  }
  word = 0;
  if (state != 0)
  {
    gen_callee_00350808(handle);
    state = 0;
    if (value5 != 0xb)
    {
      state = value5;
    }
    gen_callee_0034e36c(handle, *object, state, 0, value2, value3, 0, word2 * ((value2 + 0x3fU) & 0xffffffc0));
    gen_callee_0034e560(handle, 3, 1);
    gen_callee_0034e560(handle, 4, 1);
    gen_callee_0034e560(handle, 5, 1);
    gen_callee_0034e560(handle, 6, 1);
    word = 1;
  }
  return word;
}
