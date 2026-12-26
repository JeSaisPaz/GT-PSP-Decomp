/* GT PSP EBOOT 0x003ced88 - leaf helper */
#include "p2_b15_00.h"
extern u8 gen_code_003cf824[];
extern u8 gen_code_003cf718[];
void gen_p2_b15_00_003ced88(Arg0Object_cd12b5 *value)
{
  LocalView_p2_b15_00_003ced88_tmp *object_ptr;
  object_ptr = GT_LOAD_P(LocalView_p2_b15_00_003ced88_tmp, value->ptr_8);
  GT_STORE_P(value->voidptr_10 , (void *) gen_code_003cf824);
  GT_STORE_P(value->ptr_14 , value);
  GT_STORE_P(object_ptr->ptr_78 , value);
  GT_STORE_P(object_ptr->voidptr_74 , (void *) gen_code_003cf718);
  object_ptr->u32_6c = 0;
  object_ptr->u32_70 = 0;
  return;
}
