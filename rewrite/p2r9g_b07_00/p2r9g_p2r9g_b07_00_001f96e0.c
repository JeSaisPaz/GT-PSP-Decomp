/* GT PSP EBOOT 0x001f96e0 - leaf helper */
#include "p2r9g_b07_00.h"
u32 p2r9g_p2r9g_b07_00_001f96e0(void *value, Arg1Object_4c2487 *object2)
{
  Frame_001f96e0 frame;
  LocalView_p2r9g_b07_00_001f96e0_tmp *object_ptr;
  u32 result;
  GT_STORE_P(frame.slot_30[0] , (LocalView_p2r9g_b07_00_001f96e0_tmp *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_001f96e0_2, GT_LOAD_P(Vtable_001f96e0_object2, object2->ptr_0)->ptr_24)(object2)));
  if (GT_LOAD_P(LocalView_p2r9g_b07_00_001f96e0_tmp, frame.slot_30[0]) != 0)
  {
    do
    {
      object_ptr = (void *) FUN_0040adf0(value + 4, frame.slot_30);
      if ((value + 8) != object_ptr)
      {
        result = GT_LOAD_FN(Vcall_001f96e0_1, GT_LOAD_P(Vtable_001f96e0_obj1, ((LocalView_p2r9g_b07_00_001f96e0_obj1 *) GT_LOAD_P(void, object_ptr->voidptr_14))->ptr_0)->ptr_8)(GT_LOAD_P(void, object_ptr->voidptr_14), value, object2);
        return result;
      }
      GT_STORE_P(frame.slot_30[0] , (LocalView_p2r9g_b07_00_001f96e0_tmp *) ((__INTPTR_TYPE__) GT_LOAD_P(LocalView_p2r9g_b07_00_001f96e0_tmp, frame.slot_30[0])->s32_38));
      if (GT_LOAD_P(LocalView_p2r9g_b07_00_001f96e0_tmp, frame.slot_30[0]) == 0)
      {
        GT_STORE_P(frame.slot_30[0] , 0);
      }
      else
        if (GT_LOAD_P(LocalView_p2r9g_b07_00_001f96e0_tmp, frame.slot_30[0])->s32_4 == 0)
      {
        GT_STORE_P(frame.slot_30[0] , 0);
      }
    }
    while (GT_LOAD_P(LocalView_p2r9g_b07_00_001f96e0_tmp, frame.slot_30[0]) != 0);
  }
  return 0;
}
