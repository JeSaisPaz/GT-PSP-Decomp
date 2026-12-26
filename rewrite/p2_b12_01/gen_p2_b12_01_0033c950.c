/* GT PSP EBOOT 0x0033c950 - leaf helper */
#include "p2_b12_01.h"
u32 gen_p2_b12_01_0033c950(Arg0Object_0cca2f *object, Arg1Object_660fb4 *object2, u32 value3, u32 value4, u32 value5, u8 value6)
{
  u16 state;
  s32 status;
  u32 mode;
  status = GT_LOAD_FN(Vcall_0033c950_3, GT_LOAD_P(Vtable_0033c950_object, object->ptr_0)->ptr_a4)(object, object2, gt_ptr_from_u32(value3), value4, value5, value6);
  if (status != 0)
  {
    state = object2->u16_0;
    mode = GT_LOAD_FN(Vcall_0033c950_4, GT_LOAD_P(Vtable_0033c950_object, object->ptr_0)->ptr_90)(object);
    if (state == mode)
    {
      GT_LOAD_FN(Vcall_0033c950_1, GT_LOAD_P(Vtable_0033c950_obj1, ((LocalView_p2_b12_01_0033c950_obj1 *) GT_LOAD_P(void, object->voidptr_b0))->ptr_0)->ptr_98)(GT_LOAD_P(void, object->voidptr_b0), value3, value4, value5);
      return 1;
    }
    if (((-1) < object2->s32_8) && ((status = GT_LOAD_FN(Vcall_0033c950_2, GT_LOAD_P(Vtable_0033c950_obj1, ((LocalView_p2_b12_01_0033c950_obj1 *) GT_LOAD_P(void, object->voidptr_b0))->ptr_0)->ptr_68)(GT_LOAD_P(void, object->voidptr_b0), value3, value4, value5, object2->s32_8, value6), status != 0)))
    {
      return 1;
    }
  }
  return 0;
}
