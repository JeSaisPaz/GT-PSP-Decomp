/* GT PSP EBOOT 0x002f0294 - leaf helper */
#include "p2_b11_00.h"
void *gen_p2_b11_00_002f0294(void *value, Arg1Object_8ac6ce *value2)
{
  Frame_002f0294 frame;
  Vtable_002f0294_tmp *object_ptr;
  if (GT_LOAD_P(LocalView_p2_b11_00_NestedView_002f0294_1, value2->ptr_4) == 0)
  {
    if (GT_LOAD_P(LocalView_p2_b11_00_NestedView_002f0294_1, value2->ptr_8) == 0)
    {
      FUN_0034a648(frame.slot_50);
      FUN_597e_0034a734(value, frame.slot_50);
      return value;
    }
    object_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_p2_b11_00_NestedView_002f0294_1, value2->ptr_8)->voidptr_0);
  }
  else
  {
    object_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_p2_b11_00_NestedView_002f0294_1, value2->ptr_4)->voidptr_0);
  }
  GT_LOAD_FN(Vcall_002f0294_1, object_ptr->ptr_8)(value);
  return value;
}
