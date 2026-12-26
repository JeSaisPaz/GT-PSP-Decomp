/* GT PSP EBOOT 0x001fc574 - leaf helper */
#include "b07_proj_04.h"
void gen_b07_proj_04_001fc574(Arg0Object_3a1e4e *value, Arg1Object_bfdeb6 *object2)
{
  void *aux_ptr;
  aux_ptr = (void *) GT_LOAD_FN(Vcall_001fc574_1, GT_LOAD_P(Vtable_001fc574_object2, object2->ptr_0)->ptr_16c)(object2, gt_u32_from_ptr(object2));
  if (aux_ptr != 0)
  {
    FUN_00164a40(aux_ptr);
  }
  value->u32_e4 = value->u32_e4 | 8;
  return;
}
