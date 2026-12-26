/* GT PSP EBOOT 0x00000c0c - leaf helper */
#include "g3_missing.h"
void fn_str_compiledatetime_00000c0c(s32 value, s32 value2)
{
  if (value == 1)
  {
    if (value2 == 0xffff)
    {
      FUN_003195b0(gen_arru32_004dd878, gen_str_00493964);
      FUN_00319dec(gen_arru32_004dd860, gen_arru8_00564a94, gen_str_00493970, gen_arru8_004dd878);
      FUN_003195b0(gen_arru32_004dd850, gen_arru8_00483c88);
      FUN_00319dec(gen_arru32_004dd838, gen_arru8_00564a94, gen_str_00493980, gen_arru8_004dd850);
      FUN_003195b0(gen_arru32_004dd828, gen_arru8_00483c88);
      FUN_00319dec(gen_arru32_004dd810, gen_arru8_00564a94, gen_str_00493994, gen_arru8_004dd828);
      FUN_003195b0(gen_arru32_004dd800, gen_arru8_00483c88);
      FUN_00319dec(gen_arru32_004dd7e8, gen_arru8_00564a94, gen_str_004939a8, gen_arru8_004dd800);
      FUN_003195b0(gen_arru32_004dd7d8, gen_arru8_00483c88);
      FUN_00319dec(gen_arru32_004dd7c0, gen_arru8_00564a94, gen_str_004939c4, gen_arru8_004dd7d8);
      FUN_003195b0(gen_arru32_004dd7b0, gen_arru8_00483c88);
      FUN_00319dec(gen_arru32_004dd798, gen_arru8_00564a94, gen_str_004939e0, gen_arru8_004dd7b0);
      return;
    }
  }
  else
    if ((value == 0) && (value2 == 0xffff))
  {
    FUN_00319e1c(gen_arru8_004dd798);
    FUN_00319e1c(gen_arru8_004dd7c0);
    FUN_00319e1c(gen_arru8_004dd7e8);
    FUN_00319e1c(gen_arru8_004dd810);
    FUN_00319e1c(gen_arru8_004dd838);
    FUN_00319e1c(gen_arru8_004dd860);
    return;
  }
  return;
}
