/* GT PSP EBOOT 0x000f8214 - leaf helper */
#include "p2_b03_00.h"
void *gen_p2_b03_00_000f8214(Arg0Object_dd13c4 *object, Arg1Object_07228a *object2, u32 value3, u32 value4, u32 value5, u32 value6, float fvalue7, float fvalue8)
{
  LocalView_p2_b03_00_000f8214_tmp *object_ptr;
  void *aux_ptr;
  s32 state;
  object_ptr = (void *) GT_LOAD_FN(Vcall_000f8214_1, GT_LOAD_P(Vtable_000f8214_object, object->ptr_0)->ptr_30)(object, object2, gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), gt_ptr_from_u32(value6), fvalue7, fvalue8);
  aux_ptr = 0;
  if (object_ptr != 0)
  {
    aux_ptr = (void *) GT_LOAD_FN(Vcall_000f8214_2, GT_LOAD_P(Vtable_000f8214_object2, object2->ptr_0)->ptr_8)(object2);
    if ((GT_LOAD_P(LocalView_p2_b03_00_NestedView_000f8214_1, object_ptr->ptr_4)->s32_2c == 0) && ((state = FUN_00102398(((void *) object_ptr) + 0x34), state != 0)))
    {
      aux_ptr = 0;
    }
    else
    {
      state = FUN_aae9_00331fd8(aux_ptr, gen_str_0049cdbc);
      if (state == 0)
      {
        GT_LOAD_FN(Vcall_000f8214_3, GT_LOAD_P(Vtable_000f8214_object2, object2->ptr_0)->ptr_c)(object2, GT_LOAD_P(LocalView_p2_b03_00_NestedView_000f8214_3, GT_LOAD_P(LocalView_p2_b03_00_NestedView_000f8214_2, object_ptr->ptr_18)->ptr_48)->u32_18, 0, gt_ptr_from_u32(*((u32 *) (((void *) object2) + 0x0))));
        aux_ptr = (void *) 1;
      }
      else
      {
        aux_ptr = 0;
      }
    }
    FUN_0015d3a8(((void *) object_ptr) + 0x540, object2, aux_ptr);
    aux_ptr = (void *) 1;
  }
  return aux_ptr;
}
