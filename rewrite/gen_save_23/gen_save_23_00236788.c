/* GT PSP EBOOT 0x00236788 - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_save_23_00236788(GenObj_save_23_arg0_bafb08 *value)
{
  GenFrame_00236788 frame;
  u8 word;
  word = 0;
  if (GT_LOAD_P(s32, value->f_18) != 0)
  {
    gen_callee_5a5b27_002b88b4(GT_LOAD_P(s32, value->f_18), frame.f_20, 0, 0);
    word = frame.f_20[0];
  }
  return (u8) (word);
}
