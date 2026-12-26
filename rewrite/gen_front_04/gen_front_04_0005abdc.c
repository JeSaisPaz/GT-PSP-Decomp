/* GT PSP EBOOT 0x0005abdc - leaf helper */
#include "gen_front_04.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

s32 gen_front_04_0005abdc(GenObj_front_04_arg0_db14bd *object)
{
  return gen_callee_876039_000d60bc(gt_ptr_from_u32(GT_LOAD_P(GenObj_front_04_GenObjNest_0005abdc_1, object->f_0)->f_5ac));
}
