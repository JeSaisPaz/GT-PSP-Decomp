/* GT PSP EBOOT 0x000f7c98 - leaf helper */
#include "p2_b03_00.h"
void gen_p2_b03_00_000f7c98(Arg0Object_40d788 *object, Arg1Object_008b19 *value2, Arg2Object_64f473 *object3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8)
{
  s32 offset;
  s32 state;
  s64 status;
  s32 mode;
  s32 flag;
  offset = GT_LOAD_FN(Vcall_000f7c98_1, GT_LOAD_P(Vtable_000f7c98_object, object->ptr_0)->ptr_30)(object, value2, object3, gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), gt_ptr_from_u32(value6), fvalue7, fvalue8);
  if ((((object3 == 0) || ((state = GT_LOAD_FN(Vcall_000f7c98_4, GT_LOAD_P(Vtable_000f7c98_object3, object3->ptr_0)->ptr_68)(object3), state == 0))) || ((mode = GT_LOAD_FN(Vcall_000f7c98_4, GT_LOAD_P(Vtable_000f7c98_object3, object3->ptr_0)->ptr_6c)(object3), mode == 0))) || ((flag = FUN_73c9_0015e4fc(GT_LOAD_P(void, value2->voidptr_8)), (flag == 0) || ((status = GT_LOAD_FN(Vcall_000f7c98_5, GT_LOAD_P(Vtable_000f7c98_object3, object3->ptr_0)->ptr_38)(object3), status == (-1))))))
  {
    if (offset != 0)
    {
      FUN_0015d310(offset + 0x540);
      GT_LOAD_FN(Vcall_000f7c98_2, GT_LOAD_P(Vtable_000f7c98_object, object->ptr_0)->ptr_44)(object);
      return;
    }
  }
  else
    if (offset == 0)
  {
    GT_LOAD_FN(Vcall_000f7c98_3, GT_LOAD_P(Vtable_000f7c98_object, object->ptr_0)->ptr_40)(object, value2->u32_8, object3);
    return;
  }
  return;
}
