/* GT PSP EBOOT 0x0020b0cc - leaf helper */
#include "p2_b08_00.h"
u32 gen_p2_b08_00_0020b0cc(Arg0Object_ab788a *object, u32 value2, float fvalue3)
{
  GT_LOAD_FN(Vcall_0020b0cc_1, GT_LOAD_P(Vtable_0020b0cc_object, object->ptr_0)->ptr_1b8)(object, gt_ptr_from_u32(value2), fvalue3);
  GT_LOAD_FN(Vcall_0020b0cc_2, GT_LOAD_P(Vtable_0020b0cc_object, object->ptr_0)->ptr_19c)(object, gt_ptr_from_u32(*((u32 *) (((void *) object) + 0x0))));
  return GT_LOAD_FN(Vcall_0020b0cc_2, GT_LOAD_P(Vtable_0020b0cc_object, object->ptr_0)->ptr_1b0)(object, 0);
}
