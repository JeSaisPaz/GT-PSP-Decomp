/* GT PSP EBOOT 0x003cb720 - leaf helper */
#include "g2m_b15.h"
void gen_g2m_b15_003cb720(Arg0Object_7435ea *value)
{
  LocalView_g2m_b15_003cb720_tmp *object_ptr;
  object_ptr = (void *) GT_LOAD_P(LocalView_g2m_b15_003cb720_tmp, value->ptr_8);
  GT_STORE_P(value->voidptr_10 , (void *) ((__INTPTR_TYPE__) gt_u32_from_ptr((const void *) gen_func_003cbef8)));
  GT_STORE_P(value->ptr_14 , (void *) value);
  GT_STORE_P(object_ptr->ptr_78 , (void *) value);
  GT_STORE_P(object_ptr->voidptr_74 , (void *) ((__INTPTR_TYPE__) gt_u32_from_ptr((const void *) gen_func_003cbdec)));
  object_ptr->u32_6c = 0;
  object_ptr->u32_70 = 0;
  return;
}
