/* GT PSP EBOOT 0x0008788c - leaf helper */
#include "gen_sg2_c4.h"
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
#pragma GCC diagnostic ignored "-Wstrict-aliasing"

void *gen_sg2_c4_0008788c(GenObj_sg2_c4_arg0_559f16 *object, s32 value2)
{
  GenFrame_0008788c frame;
  u32 *handle;
  s32 state;
  handle = gen_callee_383d7c_0009017c(GT_LOAD_P(s32, object->f_c));
  if ((((*handle) & 2) == 0) || ((state = gen_callee_d9b6ea_000d72c8(GT_LOAD_P(GenObj_sg2_c4_GenObjNest_0008788c_1, object->f_4), value2), state == 0)))
  {
    *((s16 *) ((void *) (((u8 *) ((void *) (((u8 *) GT_LOAD_P(void, object->f_34)) + 0x1560))) + (value2 * 0x1b0)))) = (*((s16 *) ((void *) (((u8 *) ((void *) (((u8 *) GT_LOAD_P(void, object->f_34)) + 0x1560))) + (value2 * 0x1b0))))) + 1;
    frame.f_a8[0] = 0x21;
    frame.f_a0 = value2;
    return gt_ptr_from_u32(gen_callee_35bbb8_0008f6a4(GT_LOAD_P(void, object->f_18), frame.f_a8));
  }
  else
  {
    frame.f_b0[0] = (u16) value2;
    (*(u8 *) (void *) &GT_LOAD_P(GenObj_sg2_c4_GenObjNest_0008788c_2, GT_LOAD_P(GenObj_sg2_c4_GenObjNest_0008788c_1, object->f_4)->f_618)->f_0) = 0;
    return GT_LOAD_FN(GenVfn_0008788c_1, GT_LOAD_P(GenVt_0008788c_object, object->f_0)->f_70)(object, (GenObj_sg2_c4_GenObjNest_0008788c_1 *) (((u8 *) GT_LOAD_P(GenObj_sg2_c4_GenObjNest_0008788c_1, object->f_4)) + 4), frame.f_b0, 1, 0, 0);
  }
}
