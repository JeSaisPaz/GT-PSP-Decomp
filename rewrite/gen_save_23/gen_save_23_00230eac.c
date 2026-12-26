/* GT PSP EBOOT 0x00230eac - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_23_00230eac(s32 value, s32 value2)
{
  if ((value == 1) && (value2 == 0xffff))
  {
    gen_callee_664319_0028e114(gen_arru32_004f26e0, gen_str_004a8ec0, 0x28, gen_code_00230d48, gen_code_00231ee0, gen_code_00230d6c);
    return;
  }
  return;
}
