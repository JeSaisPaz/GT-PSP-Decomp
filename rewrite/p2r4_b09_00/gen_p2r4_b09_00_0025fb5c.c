/* GT PSP EBOOT 0x0025fb5c - leaf helper */
#include "p2r4_b09_00.h"
u32 gen_p2r4_b09_00_0025fb5c(Arg0Object_d90759 *object)
{
  Frame_0025fb5c frame;
  s32 offset;
  LocalView_p2r4_b09_00_0025fb5c_ptr *object_ptr;
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004c7980);
  while ((((s32) (object->u32_28 - object->u32_24)) >> 2) != 0)
  {
    object_ptr = (void *) (GT_LOAD_P(s32, *((GT_PTR32(s32) *) (((u8 *) GT_LOAD_P(void, object->voidptr_28)) + (-4)))));
    GT_LOAD_FN(Vcall_0025fb5c_1, GT_LOAD_P(Vtable_0025fb5c_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr, object);
    GT_LOAD_FN(Vcall_0025fb5c_2, GT_LOAD_P(Vtable_0025fb5c_ptr, object_ptr->ptr_0)->ptr_4)(object_ptr);
    object->u32_28 = object->u32_28 + (-4);
  }

  FUN_0026eb94(object->u32_3c);
  FUN_002579ec(((void *) object) + 0x54);
  FUN_002579ec(((void *) object) + 0x4c);
  FUN_0041bbc4(object->u32_24, object->u32_28, frame.slot_20);
  offset = object->u32_24;
  if (offset != 0)
  {
    thunk_FUN_00331254(offset, ((object->u32_2c - offset) >> 2) << 2, 4);
  }
  if (object->u32_1c != 0)
  {
    FUN_fix7dea33_00257930(object->u32_1c);
  }
  FUN_002740b0(object);
  return thunk_FUN_2d65_00257c54(object, 0x5c, 4);
}
