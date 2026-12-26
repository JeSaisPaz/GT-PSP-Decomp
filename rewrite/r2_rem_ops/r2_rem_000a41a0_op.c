/* GT PSP EBOOT 0x000a41a0 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void r2_rem_000a41a0_op(GenObj_rem_arg0_0989ed *value, GenObj_rem_arg1_8ee799 *object2)
{
  GenFrame_000a41a0 frame;
  GenObj_rem_000a41a0_tmp *entry;
  void *handle;
  if ((object2 != 0) && (value->f_8 != 0))
  {
    if ((-1) < value->f_c)
    {
      GT_LOAD_FN(GenVfn_000a41a0_1, GT_LOAD_P(GenVt_000a41a0_object2, object2->f_0)->f_10)(object2, &frame.f_54, 0);
      GT_LOAD_FN(GenVfn_000a41a0_1, GT_LOAD_P(GenVt_000a41a0_object2, object2->f_0)->f_14)(object2, frame.f_3c, gt_ptr_from_u32(*((u32 *) (((void *) object2) + 0x0))));
      GT_LOAD_FN(GenVfn_000a41a0_1, GT_LOAD_P(GenVt_000a41a0_object2, object2->f_0)->f_18)(object2, &frame.f_48, 0);
      GT_LOAD_FN(GenVfn_000a41a0_1, GT_LOAD_P(GenVt_000a41a0_object2, object2->f_0)->f_1c)(object2, frame.f_60, 0);
      gen_callee_00347aa8(frame.f_3c, frame.f_60);
      entry = gen_callee_002ffbb4(GT_LOAD_P(void, value->f_8_ptr), (s32) value->f_c);
      frame.f_6c = frame.f_54;
      frame.f_68 = frame.f_50;
      frame.f_64 = frame.f_4c;
      GT_STORE_P(frame.f_7c , frame.f_3c);
      handle = gen_callee_003aa240(&frame.f_7c);
      gen_callee_002faab8(entry, &frame.f_6c, handle);
      frame.f_78 = frame.f_48;
      frame.f_70 = frame.f_40;
      frame.f_74 = frame.f_44;
      entry->f_3c = frame.f_44;
      entry->f_40 = frame.f_40;
      entry->f_38 = frame.f_48;
      GT_STORE_P(frame.f_80 , frame.f_60);
      handle = gen_callee_003aa248(&frame.f_80);
      gen_callee_002fab98(entry, handle);
      gen_callee_002fbcf4(entry);
      gen_calleefix1_002ffc78(GT_LOAD_P(void, value->f_8_ptr), (s32) value->f_c);
    }
  }
  return;
}
