/* GT PSP EBOOT 0x00216ab8 - leaf helper */
#include "p2r2_b08_00.h"
void gen_p2r2_b08_00_00216ab8(void *object1)
{
  LocalView_p2r2_b08_00_00216ab8_ptr *object_ptr;
  s32 state;
  float value_f;
  object_ptr = FUN_00216a6c(object1);
  if ((object_ptr == 0) || ((state = FUN_00316844(), state != 0)))
  {
    return;
  }
  value_f = GenMulF(gt_fpu_cvt_s_w(*((s32 *) (((u8 *) GT_LOAD_P(void, gen_ptr_004fbaac)) + 0xf0))), 1e-06f);
  if (gen_u8_004fbb70 == '\0')
  {
    GT_LOAD_FN(Vcall_00216ab8_1, GT_LOAD_P(Vtable_00216ab8_ptr, object_ptr->ptr_0)->ptr_11c)(value_f, object_ptr);
  }
  GT_LOAD_FN(Vcall_00216ab8_1, GT_LOAD_P(Vtable_00216ab8_ptr, object_ptr->ptr_0)->ptr_120)(value_f, object_ptr);
  return;
}
