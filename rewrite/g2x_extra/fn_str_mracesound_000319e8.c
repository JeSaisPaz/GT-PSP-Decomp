/* GT PSP EBOOT 0x000319e8 - leaf helper */
#include "g2x_extra.h"
void fn_str_mracesound_000319e8(s32 value, s32 value2)
{
  if ((value == 1) && (value2 == 0xffff))
  {
    FUN_0031c95c(gen_arru32_004debdc, gen_arru8_004841bc, 5);
    FUN_0031c95c(gen_arru32_004debd4, gen_arru8_004840fc, 0x18);
    FUN_0028e114(gen_arru32_004debb0, gen_str_00497780, 0xc0, gen_code_00031948, gen_code_00032838, gen_code_0003196c);
    FUN_0031c95c(gen_arru32_004debcc, gen_arru8_004840dc, 4);
    return;
  }
  return;
}
