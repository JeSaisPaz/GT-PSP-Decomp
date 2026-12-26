/* GT PSP EBOOT 0x0035db90 - leaf helper */
#include "gen_bulk2_33_g.h"

void fn_str_locale_facet_s_create_c_loca_0035db90(u32 *object, void *value2)
{
  s32 state;
  *object = 0;
  state = gen_callee_00331fd8(value2, gen_arru8_004b1b14);
  if (state != 0)
  {
    gen_callee_00356fdc(gen_str_004b1b1c);
  }
  return;
}
