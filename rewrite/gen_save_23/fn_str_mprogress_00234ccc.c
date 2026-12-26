/* GT PSP EBOOT 0x00234ccc - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void fn_str_mprogress_00234ccc(s32 value, s32 value2)
{
  if ((value == 1) && (value2 == 0xffff))
  {
    gen_callee_664319_0028e114(gen_arru32_004f2754, gen_str_004a9340, 0xd8, gen_code_00234a40, gen_code_002358a4, gen_code_00234a64);
    return;
  }
  return;
}
