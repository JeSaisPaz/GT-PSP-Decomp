/* GT PSP EBOOT 0x0033e11c - leaf helper */
#include "p2r6_b12_01.h"
u32 p2r6_p2r6_b12_01_0033e11c(Arg0Object_4ac280 *object)
{
  s32 state;
  LocalView_p2r6_b12_01_0033e11c_ptr *object_ptr;
  FUN_003304e0(((void *) object) + 0x12c);
  FUN_0033aae4(((void *) object) + 0x154);
  state = GT_LOAD_FN(Vcall_0033e11c_2, GT_LOAD_P(Vtable_0033e11c_object, object->ptr_0)->ptr_a4)(object);
  if (state != 0)
  {
    GT_LOAD_FN(Vcall_0033e11c_3, GT_LOAD_P(Vtable_0033e11c_object, object->ptr_0)->ptr_40)(object);
  }
  object_ptr = GT_LOAD_P(void, object->voidptr_b0);
  if (object_ptr != 0)
  {
    GT_LOAD_FN(Vcall_0033e11c_3, GT_LOAD_P(Vtable_0033e11c_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
    GT_LOAD_FN(Vcall_0033e11c_1, GT_LOAD_P(Vtable_0033e11c_obj1, ((LocalView_p2r6_b12_01_0033e11c_obj1 *) GT_LOAD_P(void, object->voidptr_b0))->ptr_0)->ptr_0)(((LocalView_p2r6_b12_01_0033e11c_obj1 *) GT_LOAD_P(void, object->voidptr_b0)));
    FUN_70d5_00328e7c(((void *) object) + 0xcc, object->s32_b0);
    object->s32_b0 = 0;
  }
  FUN_0033daf4(object, 0xffffffff);
  FUN_0033abfc(((void *) object) + 0x8dc);
  if (object->s32_930 != 0)
  {
    FUN_70d5_00328e7c(((void *) object) + 0xcc, object->s32_930);
    object->s32_930 = 0;
  }
  FUN_0033c4c8(object);
  FUN_0033bf98(object);
  return FUN_0033057c(((void *) object) + 0x12c);
}
