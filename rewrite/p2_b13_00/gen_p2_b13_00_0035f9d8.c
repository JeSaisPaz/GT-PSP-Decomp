/* GT PSP EBOOT 0x0035f9d8 - leaf helper */
#include "p2_b13_00.h"
u32 gen_p2_b13_00_0035f9d8(Arg0Object_d6a9d9 *object, Arg1Object_d2911a *object2, Arg2Object_de29de *object3)
{
  Frame_0035f9d8 frame;
  s32 state;
  s32 status;
  GT_STORE_P(frame.slot_20[0] , GT_LOAD_P(LocalView_p2_b13_00_NestedView_0035f9d8_1, object3->ptr_0));
  state = GT_LOAD_FN(Vcall_0035f9d8_1, GT_LOAD_P(Vtable_0035f9d8_object2, object2->ptr_0)->ptr_8)(object2, gt_ptr_from_u32(*((u32 *) (((void *) object3) + 0x0))), object3);
  if (state != 0)
  {
    GT_STORE_P(frame.slot_20[0] , GT_LOAD_P(void, GT_LOAD_P(LocalView_p2_b13_00_NestedView_0035f9d8_1, frame.slot_20[0])->voidptr_0));
  }
  status = GT_LOAD_FN(Vcall_0035f9d8_2, GT_LOAD_P(Vtable_0035f9d8_object, object->ptr_0)->ptr_10)(object, object2, frame.slot_20, 1);
  if (status != 0)
  {
    GT_STORE_P(object3->ptr_0 , (void *) GT_LOAD_P(LocalView_p2_b13_00_NestedView_0035f9d8_1, frame.slot_20[0]));
  }
  return (u8) (status != 0);
}
