/* GT PSP EBOOT 0x002813d0 - leaf helper */
#include "p2_b10_00.h"
void gen_p2_b10_00_002813d0(Arg0Object_ad827d *object, u32 value2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8, float fvalue9, float fvalue10)
{
  s32 state;
  state = GT_LOAD_FN(Vcall_002813d0_1, GT_LOAD_P(Vtable_002813d0_obj1, ((LocalView_p2_b10_00_002813d0_obj1 *) GT_LOAD_P(void, object->voidptr_14))->ptr_0)->ptr_8)(((LocalView_p2_b10_00_002813d0_obj1 *) GT_LOAD_P(void, object->voidptr_14)), gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), gt_ptr_from_u32(value6), fvalue7, fvalue8, fvalue9, fvalue10);
  if (state == 0)
  {
    return;
  }
  GT_LOAD_FN(Vcall_002813d0_2, GT_LOAD_P(Vtable_002813d0_obj1, ((LocalView_p2_b10_00_002813d0_obj1 *) GT_LOAD_P(void, object->voidptr_14))->ptr_0)->ptr_c)(((LocalView_p2_b10_00_002813d0_obj1 *) GT_LOAD_P(void, object->voidptr_14)));
  GT_LOAD_FN(Vcall_002813d0_3, GT_LOAD_P(Vtable_002813d0_object, object->ptr_0)->ptr_c0)(object, value2);
  return;
}
