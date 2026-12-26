/* GT PSP EBOOT 0x0030cd34 - leaf helper */
#include "p2_b12_00.h"
void gen_p2_b12_00_0030cd34(Arg0Object_610f11 *object)
{
  s32 state;
  LocalView_p2_b12_00_0030cd34_ptr *object_ptr;
  object_ptr = GT_LOAD_P(void, GT_LOAD_P(LocalView_p2_b12_00_0030cd34_ptr, object->ptr_5c)->voidptr_0);
  state = FUN_00309d88(object_ptr);
  if (state == 0)
  {
    return;
  }
  GT_LOAD_FN(Vcall_0030cd34_1, GT_LOAD_P(Vtable_0030cd34_object, object->ptr_0)->ptr_6c)(object, object_ptr);
  FUN_0030ccc4(object, object_ptr);
  FUN_0030ca40(object_ptr);
  FUN_0030a31c(object_ptr);
  GT_LOAD_FN(Vcall_0030cd34_2, GT_LOAD_P(Vtable_0030cd34_ptr, object_ptr->ptr_0)->ptr_24)(object_ptr);
  return;
}
