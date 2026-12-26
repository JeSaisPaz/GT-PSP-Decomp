/* GT PSP EBOOT 0x0006f7ec - leaf helper */
#include "p2r5_b01_00.h"
extern u8 gen_code_00393450[];
void p2r5_p2r5_b01_00_0006f7ec(Arg0Object_57a5ae *object, s32 value2, Arg2Object_89595b *object3)
{
  LocalView_p2r5_b01_00_0006f7ec_ptr *object_ptr;
  u32 result;
  FnPtr_0006f7ec_ptr2 word;
  LocalView_p2r5_b01_00_0006f7ec_ptr3 *item_ptr;
  if (value2 == 1)
  {
    object_ptr = GT_LOAD_P(void, object->voidptr_0);
    item_ptr = 0;
    if (object_ptr != 0)
    {
      GT_LOAD_FN(Vcall_0006f7ec_4, GT_LOAD_P(Vtable_0006f7ec_ptr, object_ptr->ptr_0)->ptr_2c)(object_ptr, gt_ptr_from_u32(value2), object3);
      object->s32_0 = 0;
    }
    if (object3 != 0)
    {
      item_ptr = (void *) GT_LOAD_FN(Vcall_0006f7ec_5, GT_LOAD_P(Vtable_0006f7ec_object3, object3->ptr_0)->ptr_18)(object3);
    }
    GT_STORE_P(object->ptr_0 , (void *) ((void *) item_ptr));
    if (item_ptr != 0)
    {
      word = GT_LOAD_FN(FnPtr_0006f7ec_ptr2, GT_LOAD_P(Vtable_0006f7ec_ptr3, item_ptr->ptr_0)->ptr_8);
      result = FUN_00077d94(0xe);
      (*word)(item_ptr, result);
      GT_LOAD_FN(Vcall_0006f7ec_1, GT_LOAD_P(Vtable_0006f7ec_obj1, ((LocalView_p2r5_b01_00_0006f7ec_obj1 *) GT_LOAD_P(void, object->voidptr_0))->ptr_0)->ptr_14)(GT_LOAD_P(void, object->voidptr_0), object);
      GT_LOAD_FN(Vcall_0006f7ec_2, GT_LOAD_P(Vtable_0006f7ec_obj1, ((LocalView_p2r5_b01_00_0006f7ec_obj1 *) GT_LOAD_P(void, object->voidptr_0))->ptr_0)->ptr_18)(GT_LOAD_P(void, object->voidptr_0), gt_u32_from_ptr(gen_code_00393450));
      GT_LOAD_FN(Vcall_0006f7ec_3, GT_LOAD_P(Vtable_0006f7ec_obj1, ((LocalView_p2r5_b01_00_0006f7ec_obj1 *) GT_LOAD_P(void, object->voidptr_0))->ptr_0)->ptr_28)(((LocalView_p2r5_b01_00_0006f7ec_obj1 *) GT_LOAD_P(void, object->voidptr_0)));
      return;
    }
  }
  return;
}
