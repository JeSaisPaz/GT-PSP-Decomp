/* GT PSP EBOOT 0x001b11d8 - leaf helper */
#include "p2_b06_00.h"
void gen_p2_b06_00_001b11d8(Arg0Object_2adb83 *value)
{
  LocalView_p2_b06_00_001b11d8_ptr *object_ptr;
  for (object_ptr = GT_LOAD_P(LocalView_p2_b06_00_001b11d8_ptr, value->ptr_84); object_ptr != 0; object_ptr = GT_LOAD_P(LocalView_p2_b06_00_001b11d8_ptr, object_ptr->ptr_54))
  {
    GT_LOAD_FN(Vcall_001b11d8_1, GT_LOAD_P(Vtable_001b11d8_ptr, object_ptr->ptr_0)->ptr_1a0)(object_ptr);
  }

  value->u32_9c = value->u32_94;
  return;
}
