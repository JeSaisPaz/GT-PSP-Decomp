/* GT PSP EBOOT 0x00086058 - leaf helper */
#include "gen_sg2_b4.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"
#pragma GCC diagnostic ignored "-Wimplicit-fallthrough"
#pragma GCC diagnostic ignored "-Wreturn-type"

void *gen_sg2_b4_00086058(GenObj_sg2_b4_arg0_af9439 *object, void *object2, void *object3, u32 value4)
{
  GenFrame_00086058 frame;
  u32 pair[2];
  pair[0] = gen_arru32_00485a6c[0];
  pair[1] = gen_arru32_00485a6c[1];
  frame.f_80 = GT_LOAD_P(GenObj_sg2_b4_GenObjNest_00086058_1, object->f_0)->f_0;
  frame.f_7c = 0;
  frame.f_84 = ((u32 *) GT_LOAD_P(GenObj_sg2_b4_GenObjNest_00086058_1, object->f_0))[1];
  frame.f_88 = 0;
  gen_callee_a127b3_003a6488(&frame.f_50, gt_u32_from_ptr(object2), gt_u32_from_ptr(object3), value4, pair);
  frame.f_78 = frame.f_50;
  frame.f_74 = frame.f_4c;
  frame.f_70 = frame.f_48;
  frame.f_6c = frame.f_44;
  frame.f_68 = frame.f_40;
  return gen_callee_3e055e_003a6850(frame.f_30, &frame.f_80, &frame.f_88, &frame.f_78);
}
