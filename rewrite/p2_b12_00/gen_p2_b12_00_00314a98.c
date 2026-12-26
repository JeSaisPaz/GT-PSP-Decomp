/* GT PSP EBOOT 0x00314a98 - leaf helper */
#include "p2_b12_00.h"
void gen_p2_b12_00_00314a98(Arg0Object_e81cd9 *object)
{
  if (object->u8_8 != '\0')
  {
    GT_LOAD_FN(Vcall_00314a98_1, GT_LOAD_P(Vtable_00314a98_obj1, ((LocalView_p2_b12_00_00314a98_obj1 *) GT_LOAD_P(void, object->voidptr_0))->ptr_0)->ptr_1c)(GT_LOAD_P(void, object->voidptr_0), object->u32_4, gt_ptr_from_u32(*((u32 *) (((void *) gt_ptr_from_u32(*((u32 *) (((void *) gt_ptr_from_u32(*((u32 *) (((void *) object) + 0x0)))) + 0x0)))) + 0x1c))));
  }
  object->u8_8 = 0;
  object->u32_4 = 0;
  object->u32_0 = 0;
  return;
}
