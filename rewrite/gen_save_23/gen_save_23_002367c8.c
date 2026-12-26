/* GT PSP EBOOT 0x002367c8 - leaf helper */
#include "gen_save_23.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_23_002367c8(float fvalue, GenObj_save_23_arg0_bafb08 *value)
{
  if (GT_LOAD_P(s32, value->f_18) == 0)
  {
    return;
  }
  gen_callee_c0ec25_002b8ca0(GT_LOAD_P(s32, value->f_18), fvalue, 0.0f);
  return;
}
