/* GT PSP EBOOT 0x0021d59c - leaf helper */
#include "gen_save_21.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_save_21_0021d59c(GenObj_save_21_arg0_a1a528 *value)
{
  if (GT_LOAD_P(void, value->f_18_ptr) != 0)
  {
    gen_callee_76e41c_002b7ef8(GT_LOAD_P(void, value->f_18_ptr), 0);
    value->f_18 = 0;
  }
  if (GT_LOAD_P(void, value->f_14_ptr) != 0)
  {
    gen_callee_8ed62e_002b8584(GT_LOAD_P(void, value->f_14_ptr));
    value->f_14 = 0;
  }
  return;
}
