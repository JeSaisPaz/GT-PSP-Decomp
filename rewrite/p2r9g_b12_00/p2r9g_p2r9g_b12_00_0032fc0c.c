/* GT PSP EBOOT 0x0032fc0c - leaf helper */
#include "p2r9g_b12_00.h"
s32 p2r9g_p2r9g_b12_00_0032fc0c(void *value, u32 value2, u32 value3)
{
  u8 word;
  s32 state;
  s32 status;
  state = FUN_003786bc(value, gen_str_004b14e8, 6);
  word = state == 0;
  while (1)
  {
    FUN_0032faf4();
    if (word)
    {
      FUN_0032f948(value);
    }
    state = sceIoOpen_00476870(value, value2, value3);
    if ((!word) && ((status = FUN_00329e00(), status != 0)))
    {
      return -0x7ffdfcdf;
    }
    if ((-1) < state)
    {
      if (word)
      {
        FUN_0b9f_00330d40(gen_arrs32_00565214);
        gen_arrs32_0056521c[gen_s32_0056525c] = state;
        gen_s32_0056525c = gen_s32_0056525c + 1;
        FUN_4202_00330d80(gen_arrs32_00565214);
        return state;
      }
      return state;
    }
    if (!word)
      break;
    if (state == (-0x7ffdfed1))
    {
      return -0x7ffdfed1;
    }
  }

  return state;
}
