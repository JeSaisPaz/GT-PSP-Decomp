/* GT PSP EBOOT 0x00175a6c - leaf helper */
#include "p2r2_b05_00.h"
u32 gen_p2r2_b05_00_00175a6c(Arg0Object_27bac0 *value)
{
  LocalView_p2r2_b05_00_00175a6c_ptr *object_ptr;
  void *aux_ptr;
  aux_ptr = &value->voidptr_18;
  value->u32_1ac = 0;
  value->u8_198 = 0;
  FUN_1eba_0017599c(value);
  FUN_0017451c(value);
  object_ptr = FUN_00173260(value);
  GT_LOAD_FN(Vcall_00175a6c_1, GT_LOAD_P(Vtable_00175a6c_ptr, object_ptr->ptr_0)->ptr_198)(object_ptr);
  value->u32_7c = value->u32_74;
  value->u32_80 = value->u32_78;
  FUN_003304e0(((void *) value) + 0x20);
  FUN_3070_003e9d64(aux_ptr);
  GT_STORE_P(value->ptr_18 , aux_ptr);
  GT_STORE_P(value->ptr_1c , aux_ptr);
  FUN_0033057c(((void *) value) + 0x20);
  return thunk_FUN_00277e84();
}
