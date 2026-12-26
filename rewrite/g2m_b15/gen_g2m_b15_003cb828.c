/* GT PSP EBOOT 0x003cb828 - leaf helper */
#include "g2m_b15.h"
void gen_g2m_b15_003cb828(Arg0Object_a97e63 *value, u32 value2, u32 value3, u32 value4, u32 value5, float fvalue6, float fvalue7, u32 value8, float fvalue9, float fvalue10)
{
  LocalView_g2m_b15_003cb828_ptr *object_ptr;
  object_ptr = (void *) GT_LOAD_P(LocalView_g2m_b15_003cb828_ptr, value->ptr_c);
  if (object_ptr == 0)
  {
    return;
  }
  GT_LOAD_FN(Vcall_003cb828_1, GT_LOAD_P(Vtable_003cb828_ptr, object_ptr->ptr_0)->ptr_4)(object_ptr, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), value5, fvalue6, fvalue7, value8, fvalue9, fvalue10);
  return;
}
