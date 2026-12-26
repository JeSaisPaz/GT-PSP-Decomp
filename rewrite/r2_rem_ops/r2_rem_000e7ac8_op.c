/* GT PSP EBOOT 0x000e7ac8 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#pragma GCC diagnostic ignored "-Wunused-variable"
#pragma GCC diagnostic ignored "-Waddress-of-packed-member"
#pragma GCC diagnostic ignored "-Wcast-align"
#pragma GCC diagnostic ignored "-Wsign-compare"

u32 r2_rem_000e7ac8_op(GenObj_rem_arg0_ace1cf *object)
{
  gen_callee_c41f0d_00304754(GT_LOAD_P(s32, object->f_538), gen_code_000ea14c);
  GT_LOAD_FN(GenVfn_000e7ac8_1, GT_LOAD_P(GenVt_000e7ac8_obj1, ((GenObj_rem_000e7ac8_obj1 *) ((void *) GT_LOAD_P(s32, object->f_538)))->f_0)->f_d4)(gt_ptr_from_u32(*((u32 *) (((void *) object) + 0x538))));
  if (object->f_521 != '\0')
  {
    GT_LOAD_FN(GenVfn_000e7ac8_3, GT_LOAD_P(GenVt_000e7ac8_object, object->f_0)->f_10)(object);
    gen_callee_7b7853_00304544(GT_LOAD_P(s32, object->f_538), 0, 0);
    gen_callee_3017ce_0030459c(GT_LOAD_P(s32, object->f_538), 0, 0);
    gen_callee_314a32_003045f4(GT_LOAD_P(s32, object->f_538), 0, 0);
    GT_LOAD_FN(GenVfn_000e7ac8_2, GT_LOAD_P(GenVt_000e7ac8_obj1, ((GenObj_rem_000e7ac8_obj1 *) ((void *) GT_LOAD_P(s32, object->f_538)))->f_0)->f_f8)((void *) GT_LOAD_P(s32, object->f_538), 0, 0);
    object->f_580 = -1;
    object->f_578 = -1;
    object->f_57c = -1;
    object->f_588 = 0;
  }
  return GT_LOAD_FN(GenVfn_000e7ac8_1, GT_LOAD_P(GenVt_000e7ac8_obj1, ((GenObj_rem_000e7ac8_obj1 *) ((void *) GT_LOAD_P(s32, object->f_538)))->f_0)->f_d8)(gt_ptr_from_u32(*((u32 *) (((void *) object) + 0x538))));
}
