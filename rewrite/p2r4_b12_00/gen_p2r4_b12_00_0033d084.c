/* GT PSP EBOOT 0x0033d084 - leaf helper */
#include "p2r4_b12_00.h"
void *gen_p2r4_b12_00_0033d084(Arg0Object_c876db *object, u32 value2, Arg2Object_e48444 *object3, void *value4, s32 value5, u8 value6, float fvalue7, float fvalue8)
{
  u8 result;
  LocalView_p2r4_b12_00_0033d084_tmp *object_ptr;
  void *aux_ptr;
  (void) value2;
  object_ptr = (void *) GT_LOAD_FN(Vcall_0033d084_1, GT_LOAD_P(Vtable_0033d084_object, object->ptr_0)->ptr_24)(object, gt_ptr_from_u32(value2), object3, gt_u32_from_ptr(value4), gt_ptr_from_u32(value5), value6, fvalue7, fvalue8);
  aux_ptr = 0;
  if (object_ptr != 0)
  {
    object_ptr = GT_LOAD_P(LocalView_p2r4_b12_00_0033d084_tmp, object3->ptr_0);
    FUN_003049a8(object_ptr, 0x100, value6);
    object_ptr->u8_38 = 1;
    aux_ptr = FUN_00304998(object_ptr, value6);
    FUN_0033b7cc(aux_ptr, ((void *) object) + 0xbb8);
    if ((value4 != 0) && (value5 != 0))
    {
      FUN_3c4d_00375a88(((u8 *) object) + 0xbd2, value4, value5);
      object->s32_cd4 = value5;
    }
    object->u8_ac = value6;
    result = FUN_00304a58(object3);
    object->u8_936 = result;
    aux_ptr = (void *) 1;
  }
  return aux_ptr;
}
