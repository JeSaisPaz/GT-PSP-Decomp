/* GT PSP EBOOT 0x00082f74 - leaf helper */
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

void gen_sg2_b4_00082f74(GenObj_sg2_b4_arg0_2111a3 *value, GenObj_sg2_b4_arg1_c76783 *object2, u32 value3, u32 value4)
{
  (void) value3;
  GenFrame_00082f74 frame;
  GT_LOAD_FN(GenVfn_00082f74_1, GT_LOAD_P(GenVt_00082f74_obj1, ((GenObj_sg2_b4_00082f74_obj1 *) GT_LOAD_P(void, value->f_4))->f_0)->f_14)(&frame.f_20, GT_LOAD_P(void, value->f_4), gt_ptr_from_u32(*((u32 *) (((void *) value) + 0x4))), gt_ptr_from_u32(value4));
  object2->f_4 = GenBitsF32((u32) frame.f_1c);
  object2->f_0 = GenBitsF32((u32) frame.f_20);
  object2->f_8 = GenBitsF32((u32) frame.f_18);
  return;
}
