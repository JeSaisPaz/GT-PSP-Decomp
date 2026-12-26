/* GT PSP EBOOT 0x00123ac0 - leaf helper */
#include "b04_course_03.h"
void *gen_b04_course_03_00123ac0(float fvalue, void *object2)
{
  (void) object2;
  LocalView_b04_course_03_00123ac0_ptr *object_ptr;
  object_ptr = FUN_ec6e_00123120(object2);
  return GT_LOAD_FN(Vcall_00123ac0_1, GT_LOAD_P(Vtable_00123ac0_ptr, object_ptr->ptr_0)->ptr_3c)(object_ptr, gt_fpu_trunc_w(GenMulF(gen_fdata_00486884, fvalue)));
}
