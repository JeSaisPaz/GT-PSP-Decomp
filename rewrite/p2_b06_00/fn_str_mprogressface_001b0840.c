/* GT PSP EBOOT 0x001b0840 - leaf helper */
#include "p2_b06_00.h"
void fn_str_mprogressface_001b0840(s32 value, s32 value2)
{
  if ((value == 1) && (value2 == 0xffff))
  {
    FUN_0028e114(gen_arru32_004f0ba4, gen_str_004a1748, 0x240, gen_code_001b0808, gen_code_001b0fb8, gen_code_001b082c);
    return;
  }
  return;
}
