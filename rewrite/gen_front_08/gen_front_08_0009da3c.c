/* GT PSP EBOOT 0x0009da3c - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void *gen_front_08_0009da3c(GenObj_front_08_arg0_1dc5e7 *value, s32 value2, void *value3, u32 value4_word)
{
  u8 value4 = (u8) value4_word;
  s32 state;
  void *handle;
  state = (s32) (*((s16 *) (((void *) GT_LOAD_P(void, value->f_10)) + (value2 * 2))));
  if (state < 0)
  {
    state = 0;
  }
  handle = ((void *) (((void *) GT_LOAD_P(void, value->f_8)) + (state * 0x430))) + 8;
  if (value4 == '\0')
  {
    gen_callee_42c073_000a2c48(handle, value3);
  }
  else
  {
    gen_callee_e7a806_000a1814(handle, value3);
  }
  gen_callee_2adb3d_000a2068(handle, value->f_4c + (state * 0x690));
  return handle;
}
