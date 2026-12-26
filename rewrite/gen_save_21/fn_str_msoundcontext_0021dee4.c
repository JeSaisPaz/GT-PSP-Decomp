/* GT PSP EBOOT 0x0021dee4 - leaf helper */
#include "gen_save_21.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void fn_str_msoundcontext_0021dee4(s32 value, s32 value2)
{
  if ((value == 1) && (value2 == 0xffff))
  {
    gen_callee_664319_0028e114(gen_arru32_004f24a8, gen_str_004a6a50, 0x18, gen_code_0021de3c, gen_code_0021f10c, gen_code_0021de60);
    gen_callee_8efffa_0031c95c(gen_arru32_004f24cc, gen_arru8_0048a518, 10);
    gen_callee_8efffa_0031c95c(gen_arru32_004f24c4, gen_arru8_0048a4d8, 8);
    return;
  }
  return;
}
