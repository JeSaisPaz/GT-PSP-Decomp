/* GT PSP EBOOT 0x002ced48 - leaf helper */
#include "p2r5_b11_00.h"
Arg0Object_515e33 *p2r5_p2r5_b11_00_002ced48(Arg0Object_515e33 *object, s32 value2)
{
  void *aux_ptr;
  LocalView_p2r5_b11_00_002ced48_ptr *object_ptr;
  aux_ptr = FUN_00439b68(value2 + 0x2a4);
  if (aux_ptr == 0)
  {
    object->s32_0 = 0;
    object->s32_4 = 0;
  }
  else
  {
    FUN_002ce30c(aux_ptr, value2);
    GT_STORE_P(object->ptr_0 , aux_ptr);
    object_ptr = FUN_0035e344(0x14);
    GT_STORE_P(object_ptr->ptr_0 , (void *) gen_tbl_004d2cd8);
    object_ptr->u32_4 = 1;
    object_ptr->u32_10 = gt_u32_from_ptr((const void *)gen_func_002ce848);
    object_ptr->u32_8 = 1;
    GT_STORE_P(object_ptr->ptr_c , aux_ptr);
    GT_STORE_P(object->ptr_4 , (void *) ((void *) object_ptr));
    FUN_0038a380(&object->s32_4, aux_ptr, aux_ptr);
  }
  return object;
}
