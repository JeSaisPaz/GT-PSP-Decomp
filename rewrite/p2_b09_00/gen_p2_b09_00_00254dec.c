/* GT PSP EBOOT 0x00254dec - leaf helper */
#include "p2_b09_00.h"
u32 gen_p2_b09_00_00254dec(u32 value, Arg1Object_173972 *value2, Arg2Object_af24d2 *value3)
{
  u32 *aux_ptr;
  LocalView_p2_b09_00_00254dec_tmp *object_ptr;
  aux_ptr = GT_LOAD_P(void, value3->voidptr_1c);
  if (aux_ptr == 0)
  {
    object_ptr = GT_LOAD_P(LocalView_p2_b09_00_00254dec_tmp, value3->ptr_18);
    if (object_ptr == 0)
    {
      FUN_00257b7c(gen_str_004ab864);
    }
    aux_ptr = GT_LOAD_P(void, object_ptr->voidptr_c);
  }
  GT_LOAD_FN(Vcall_00254dec_1, GT_LOAD_P(Vtable_00254dec_obj1, ((LocalView_p2_b09_00_00254dec_obj1 *) GT_LOAD_P(void, value2->voidptr_38))->ptr_0)->ptr_10)(value, GT_LOAD_P(void, value2->voidptr_38), *aux_ptr);
  return value;
}
