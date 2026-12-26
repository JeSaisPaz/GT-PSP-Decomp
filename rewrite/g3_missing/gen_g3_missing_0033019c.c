/* GT PSP EBOOT 0x0033019c - leaf helper */
#include "g3_missing.h"
void gen_g3_missing_0033019c(u32 value)
{
  Frame_0033019c frame;
  u8 word;
  if ((value & 0xf0000) != 0)
  {
    thunk_FUN_00330d24(frame.slot_20);
    FUN_00330d40(frame.slot_20);
    gen_data_00565270 = gen_data_00565270 + 1;
    word = ((s32) gen_data_004dcda0) < 0;
    gen_data_004dcda0 = gen_data_00565270;
    if (word)
    {
      gen_data_004dcda0 = -gen_data_00565270;
    }
    FUN_00330d80(frame.slot_20);
    FUN_00330da0(frame.slot_20);
  }
  return;
}
