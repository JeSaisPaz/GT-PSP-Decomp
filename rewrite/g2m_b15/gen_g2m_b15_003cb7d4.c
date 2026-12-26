/* GT PSP EBOOT 0x003cb7d4 - leaf helper */
#include "g2m_b15.h"
void gen_g2m_b15_003cb7d4(Arg0Object_e44bce *value, s8 value2)
{
  LocalView_g2m_b15_003cb7d4_tmp *object_ptr;
  if (value2 == '\0')
  {
    object_ptr = (void *) GT_LOAD_P(LocalView_g2m_b15_003cb7d4_tmp, value->ptr_8);
    GT_STORE_P(object_ptr->ptr_78 , (void *) value);
    GT_STORE_P(object_ptr->voidptr_74 , (void *) ((__INTPTR_TYPE__) gt_u32_from_ptr((const void *) gen_func_003cbdec)));
    object_ptr->u32_6c = 0;
    object_ptr->u32_70 = 0;
    return;
  }
  object_ptr = (void *) GT_LOAD_P(LocalView_g2m_b15_003cb7d4_tmp, value->ptr_8);
  GT_STORE_P(object_ptr->voidptr_6c , (void *) ((void *) ((__INTPTR_TYPE__) gt_u32_from_ptr((const void *) gen_func_003cbff8))));
  GT_STORE_P(object_ptr->voidptr_74 , (void *) ((__INTPTR_TYPE__) gt_u32_from_ptr((const void *) gen_func_003cbdec)));
  GT_STORE_P(object_ptr->ptr_70 , (void *) ((void *) value));
  GT_STORE_P(object_ptr->ptr_78 , (void *) value);
  return;
}
