/* GT PSP EBOOT 0x0033c2e4 - leaf helper */
#include "p2_b12_01.h"
u32 gen_p2_b12_01_0033c2e4(Arg0Object_f69b44 *object, void *value2, u32 value3, s8 value4, s32 value5)
{
  s32 state;
  LocalView_p2_b12_01_0033c2e4_ptr *object_ptr;
  u16 word;
  u64 result;
  u64 call_result;
  if (value5 == (-1))
  {
    state = FUN_0033b3d0(((void *) object) + 0x8dc);
    word = (u16) state;
    result = 0;
    if (state < 0)
    {
      return 0xffffffff;
    }
  }
  else
    if (value5 == 0)
  {
    if (value4 == '\0')
    {
      return 0xffffffff;
    }
    word = 0;
    result = GT_LOAD_FN(Vcall_0033c2e4_1, GT_LOAD_P(Vtable_0033c2e4_obj1, ((LocalView_p2_b12_01_0033c2e4_obj1 *) GT_LOAD_P(void, object->voidptr_b0))->ptr_0)->ptr_3c)(((LocalView_p2_b12_01_0033c2e4_obj1 *) GT_LOAD_P(void, object->voidptr_b0)), value2, gt_ptr_from_u32(value3), value4, value5);
  }
  else
  {
    if (value5 < 0)
    {
      return 0xffffffff;
    }
    word = (u16) value5;
    result = 0;
  }
  object_ptr = FUN_00328b18(((void *) object) + 0xcc, 0x50, 0x10);
  if (object_ptr != 0)
  {
    FUN_0033b478(object_ptr);
  }
  object_ptr->u16_0 = word;
  object_ptr->u32_8 = value3;
  object_ptr->s8_4 = value4;
  FUN_0033b7cc(((void *) object_ptr) + 0x12, value2);
  call_result = GT_LOAD_FN(Vcall_0033c2e4_2, GT_LOAD_P(Vtable_0033c2e4_object, object->ptr_0)->ptr_8c)(object, 0);
  object_ptr->u64_30 = call_result;
  object_ptr->u64_38 = result;
  FUN_0033ae94(((void *) object) + 0x8dc, object_ptr);
  return (u32) object_ptr->u16_0;
}
