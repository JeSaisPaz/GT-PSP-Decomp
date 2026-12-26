/* GT PSP EBOOT 0x0017451c - leaf helper */
#include "b05_ui_01.h"
void gen_b05_ui_01_0017451c(Arg0Object_c72583 *value)
{
  void *aux_ptr;
  void *temp_ptr;
  aux_ptr = &value->voidptr_184;
  temp_ptr = &value->voidptr_18c;
  FUN_003e9dc4(aux_ptr);
  GT_STORE_P(value->ptr_184 , aux_ptr);
  GT_STORE_P(value->ptr_188 , aux_ptr);
  FUN_003e9dc4(temp_ptr);
  GT_STORE_P(value->ptr_18c , temp_ptr);
  GT_STORE_P(value->ptr_190 , temp_ptr);
  return;
}
