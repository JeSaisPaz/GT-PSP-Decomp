/* GT PSP EBOOT 0x002f0088 - leaf helper */
#include "p2_b11_00.h"
void *gen_p2_b11_00_002f0088(void *value, Arg1Object_0ab8dd *value2, u32 value3, u32 value4, u32 value5, float fvalue6, float fvalue7, float fvalue8)
{
  Frame_002f0088 frame;
  LocalView_p2_b11_00_NestedView_002f0088_1 *object;
  object = GT_LOAD_P(LocalView_p2_b11_00_NestedView_002f0088_1, value2->ptr_4);
  if (object == 0)
  {
    object = GT_LOAD_P(LocalView_p2_b11_00_NestedView_002f0088_1, value2->ptr_8);
    if (object == 0)
    {
      FUN_0034a648(frame.slot_50);
      FUN_597e_0034a734(value, frame.slot_50);
      return value;
    }
  }
  GT_LOAD_FN(Vcall_002f0088_1, GT_LOAD_P(Vtable_002f0088_tmp, object->voidptr_0)->ptr_c)(value, object, gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), fvalue6, fvalue7, fvalue8);
  return value;
}
