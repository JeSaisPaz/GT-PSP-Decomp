/* GT PSP EBOOT 0x003596b0 - leaf helper */
#include "gen_bulk2_33_retry.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void fn_str_locale_impl_m_replace_facet_003596b0(u32 value, GenObj_33_retry_arg1_e1de2a *value2, void *value3)
{
  u32 state;
  state = gen_callee_acb036_003582b0(value3);
  if (((value2->f_8 - 1U) < state) || ((*((s32 *) (((void *) GT_LOAD_P(void, value2->f_4)) + (state * 4)))) == 0))
  {
    gen_callee_dec428_00356fdc(gen_str_004b17ac);
  }
  gen_callee_700253_003593dc(value, value3, *((s32 *) (((void *) GT_LOAD_P(void, value2->f_4)) + (state * 4))));
  return;
}
