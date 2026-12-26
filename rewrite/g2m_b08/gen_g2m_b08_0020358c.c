/* GT PSP EBOOT 0x0020358c - leaf helper */
#include "g2m_b08.h"
float gen_g2m_b08_0020358c(s32 value, void *value2)
{
  LocalView_g2m_b08_0020358c_tmp *object_ptr;
  s32 count;
  s32 index;
  count = (s32) ((__UINTPTR_TYPE__) FUN_001f68a0(value + 0x10c));
  index = (s32) ((__UINTPTR_TYPE__) value2);
  if (index < 0)
  {
    index = 0;
  }
  if (count <= index)
  {
    index = count - 1;
  }
  object_ptr = (void *) FUN_001f5b54(value + 0x10c, gt_ptr_from_u32((u32) index));
  return gt_fpu_from_bits(object_ptr->u32_c);
}
