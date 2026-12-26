/* GT PSP EBOOT 0x0030c9f0 - leaf helper */
#include "g2m_b12.h"
void *gen_g2m_b12_0030c9f0(Arg0Object_b3f28f *object, Arg1Object_1a02c3 *value2, u32 value3, s8 value4, float fvalue5, float fvalue6, float fvalue7, float fvalue8)
{
  LocalView_g2m_b12_0030c9f0_ptr *object_ptr;
  s32 word;
  if (value4 == '\0')
  {
    (void) word;
  }
  else
  {
    object_ptr = (void *) GT_LOAD_P(LocalView_g2m_b12_0030c9f0_ptr, value2->ptr_c);
    if (object_ptr != 0)
    {
      return GT_LOAD_FN(Vcall_0030c9f0_1, GT_LOAD_P(Vtable_0030c9f0_ptr, object_ptr->ptr_0)->ptr_10)(object_ptr, gt_u32_from_ptr(value2), value3, 0, value2, gt_ptr_from_u32(value3), fvalue5, fvalue6, fvalue7, fvalue8);
    }
    (void) word;
  }
  return GT_LOAD_FN(Vcall_0030c9f0_2, GT_LOAD_P(Vtable_0030c9f0_object, object->ptr_0)->ptr_80)(object, value2, value3, 0, gt_u32_from_ptr(value2), value3);
}
