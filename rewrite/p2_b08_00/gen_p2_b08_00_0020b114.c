/* GT PSP EBOOT 0x0020b114 - leaf helper */
#include "p2_b08_00.h"
void gen_p2_b08_00_0020b114(Arg0Object_413f55 *object, u32 value2, float fvalue3)
{
  GT_LOAD_FN(Vcall_0020b114_1, GT_LOAD_P(Vtable_0020b114_object, object->ptr_0)->ptr_1b8)(object, gt_ptr_from_u32(value2), fvalue3);
  GT_LOAD_FN(Vcall_0020b114_2, GT_LOAD_P(Vtable_0020b114_object, object->ptr_0)->ptr_19c)(object, *((u32 *) (((void *) object) + 0x0)));
  GT_LOAD_FN(Vcall_0020b114_2, GT_LOAD_P(Vtable_0020b114_object, object->ptr_0)->ptr_1b4)(object, 0);
  return;
}
