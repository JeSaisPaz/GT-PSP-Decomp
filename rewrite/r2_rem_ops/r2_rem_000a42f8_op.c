/* GT PSP EBOOT 0x000a42f8 - leaf helper */
#include "r2_rem_ops.h"

void r2_rem_000a42f8_op(GenObj_rem_arg0_e54939 *value, GenObj_rem_arg1_8612df *object2, s32 value3, u32 value4)
{
  GenFrame_000a42f8 frame;
  s16 state;
  GenObj_rem_000a42f8_tmp *entry;
  if (value3 != 0)
  {
    GT_LOAD_FN(GenVfn_000a42f8_1, GT_LOAD_P(GenVt_000a42f8_object2, object2->f_0)->f_10)(object2, frame.f_54, gt_ptr_from_u32(value3), gt_ptr_from_u32(value4));
    GT_LOAD_FN(GenVfn_000a42f8_1, GT_LOAD_P(GenVt_000a42f8_object2, object2->f_0)->f_14)(object2, frame.f_3c, gt_ptr_from_u32(*((u32 *) (((void *) object2) + 0x0))), 0);
    GT_LOAD_FN(GenVfn_000a42f8_1, GT_LOAD_P(GenVt_000a42f8_object2, object2->f_0)->f_18)(object2, frame.f_48, 0, 0);
    GT_LOAD_FN(GenVfn_000a42f8_1, GT_LOAD_P(GenVt_000a42f8_object2, object2->f_0)->f_1c)(object2, frame.f_60, 0, 0);
    gen_callee_00347aa8(frame.f_3c, frame.f_60);
    state = gen_callee_002ffbd0(GT_LOAD_P(GenObj_rem_000a42f8_tmp, value->f_8), value3, frame.f_54, frame.f_3c, frame.f_48, frame.f_60, 0, 1, 1, value4, 1);
    value->f_c = state;
    if ((-1) < state)
    {
      entry = gen_callee_002ffbb4(GT_LOAD_P(GenObj_rem_000a42f8_tmp, value->f_8), (s32) state);
      GT_STORE_P(entry->f_dc , value);
      entry->f_e2 = entry->f_e2 | 0x300;
    }
  }
  return;
}
