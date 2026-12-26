/* GT PSP EBOOT 0x0033fe44 - leaf helper */
#include "gen_bulk2_33_a_nt.h"

u32 gen_33_a_nt_0033fe44(GenObj_33_a_nt_arg0_e47969 *object, s32 value2, u32 value3, u16 value4, void *value5, u32 value6)
{
  GenFrame_0033fe44 frame;
  void *handle;
  s32 *handle2;
  handle = GT_LOAD_FN(GenVfn_0033fe44_1, GT_LOAD_P(GenVt_0033fe44_object, object->f_0)->f_a4)(object, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), value4, gt_u32_from_ptr(value5), value6);
  if (handle == 0)
  {
    return 0;
  }
  gen_callee2_00332018(frame.f_450, 0, 0x414);
  if ((value2 != 2) && (value2 != 0))
  {
    return 0;
  }
  if (0x400 < value6)
  {
    return 0;
  }
  handle2 = ((void *) object) + 0x12c;
  frame.f_444 = GT_LOAD_FN(GenVfn_0033fe44_2, GT_LOAD_P(GenVt_0033fe44_object, object->f_0)->f_90)(object);
  frame.f_43e = (u16) value6;
  frame.f_448 = value2;
  frame.f_440 = value4;
  gen_callee2_00375a88(frame.f_43c, value5, value6);
  gen_callee_003304e0(handle2);
  if (value2 == 0)
  {
    handle = gen_callee2_0033ea90(object, 0x4e2c, frame.f_450, value6 + 0x14, 1, 1, 0, 0);
  }
  else
  {
    if (value2 != 2)
      goto label_1;
    handle = gen_callee_0033ae8c(((void *) object) + 0x8dc, value3);
    if (handle == 0)
      goto label_2;
    handle = gen_callee4_0033c950(object, handle, 0x4e2c, frame.f_450, value6 + 0x14, 1);
  }
  if (handle == 0)
  {
    label_2:
    gen_callee2_0033057c(handle2);

    return 0;
  }
  label_1:
  gen_callee2_0033057c(handle2);

  return 1;
}
