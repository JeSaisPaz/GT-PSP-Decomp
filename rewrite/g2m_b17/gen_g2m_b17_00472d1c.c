/* GT PSP EBOOT 0x00472d1c - leaf helper */
#include "g2m_b17.h"
u32 gen_g2m_b17_00472d1c(Arg0Object_0e7027 *object, u32 value2, u32 value3, u32 value4, u32 value5, float fvalue6, float fvalue7, u32 value8)
{
  (void) value2;
  s32 state;
  u32 word;
  if (((u32) object->s32_10) < ((u32) object->s32_14))
  {
    state = GT_LOAD_FN(Vcall_00472d1c_1, GT_LOAD_P(Vtable_00472d1c_object, object->ptr_0)->ptr_34)(object, 0xffffffff, gt_ptr_from_u32(value3), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), fvalue6, fvalue7, value8);
    word = 0xffffffff;
    if (state != (-1))
    {
      word = 0;
    }
  }
  else
  {
    word = 0;
  }
  return word;
}
