/* GT PSP EBOOT 0x0005a83c - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

u32 gen_front_04_0005a83c(GenObj_front_04_arg0_341fb0 *object, u32 value2, u32 value3, u32 value4)
{
  (void) value2;
  return (u8) (gen_callee_b541de_000d40d4(gt_ptr_from_u32(GT_LOAD_P(GenObj_front_04_GenObjNest_0005a83c_1, object->f_0)->f_5ac), value2, value3, value4));
}
