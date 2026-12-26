/* GT PSP EBOOT 0x000804e0 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_000804e0(GenObj_front_08_arg0_7fd687 *object)
{
  u32 result;
  s32 state;
  gen_callee_86b8b5_0007a1e0(object);
  GT_STORE_P(object->f_0 , gen_tbl_004bd460);
  result = gen_callee_be4eff_0035e344(0x1980);
  gen_callee_998a11_00080314(result);
  object->f_c = result;
  if ((gen_u8_00571e38 == '\0') && ((state = gen_callee_0e5a05_0036041c(gen_arrs8_00571e38), state != 0)))
  {
    GT_STORE_P(gen_ptr_00571e40 , gen_tbl_004bd4c0);
    gen_callee_a3228d_00360494(gen_arru8_00571e38);
  }
  GT_STORE_P(object->f_10 , gen_arru8_00571e40);
  gen_callee_e5ca77_0007e4f8(object, 0);
  return;
}
