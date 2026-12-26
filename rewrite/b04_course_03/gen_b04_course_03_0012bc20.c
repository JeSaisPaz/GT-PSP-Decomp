/* GT PSP EBOOT 0x0012bc20 - leaf helper */
#include "b04_course_03.h"
void gen_b04_course_03_0012bc20(Arg0Object_424918 *value, Arg1Object_12b247 *value2)
{
  void *aux_ptr;
  s32 state;
  FUN_0012bbe0(value);
  aux_ptr = GT_LOAD_P(void, value2->voidptr_c);
  state = value2->s32_10;
  value->u32_8 = value2->u32_8;
  GT_STORE_P(value->ptr_c , aux_ptr);
  if (state != 0)
  {
    aux_ptr = thunk_FUN_00331da0(value2->u32_14);
    GT_STORE_P(value->ptr_10 , aux_ptr);
    FUN_00375a88(aux_ptr, GT_LOAD_P(void, value2->voidptr_10), value2->u32_14);
    value->u32_14 = value2->u32_14;
  }
  return;
}
