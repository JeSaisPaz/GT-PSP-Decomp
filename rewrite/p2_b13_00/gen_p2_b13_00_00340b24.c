/* GT PSP EBOOT 0x00340b24 - leaf helper */
#include "p2_b13_00.h"
void gen_p2_b13_00_00340b24(Arg0Object_39c0e3 *object)
{
  s32 state;
  u64 result;
  if ((object->u8_ad == '\0') || (object->s32_b0 == 0))
  {
    return;
  }
  FUN_003304e0(((void *) object) + 0x12c);
  if (object->s32_b0 != 0)
  {
    result = GT_LOAD_FN(Vcall_00340b24_2, GT_LOAD_P(Vtable_00340b24_object, object->ptr_0)->ptr_8c)(object, 0);
    object->u64_928 = result;
    FUN_00340948(object, 0, (u32) result, (s32) (result >> 32));
    FUN_0033fa38(object);
    state = GT_LOAD_FN(Vcall_00340b24_3, GT_LOAD_P(Vtable_00340b24_object, object->ptr_0)->ptr_bc)(object);
    if (state != 0)
    {
      FUN_0033fb3c(object, 0, *((u32 *) (((u8 *) object) + 0x928)), *((u32 *) (((u8 *) object) + 0x92c)));
    }
    GT_LOAD_FN(Vcall_00340b24_1, GT_LOAD_P(Vtable_00340b24_obj1, ((LocalView_p2_b13_00_00340b24_obj1 *) GT_LOAD_P(void, object->voidptr_b0))->ptr_0)->ptr_10)(((LocalView_p2_b13_00_00340b24_obj1 *) GT_LOAD_P(void, object->voidptr_b0)));
  }
  FUN_003044f0(object);
  object->s32_c4 = object->s32_c4 + 1;
  FUN_0033057c(((void *) object) + 0x12c);
  return;
}
