/* GT PSP EBOOT 0x001715d8 - leaf helper */
#include "g2m_b05.h"
void gen_g2m_b05_001715d8(Arg0Object_5212b1 *value, s32 value2, Arg2Object_0e669a *object3)
{
  LocalView_g2m_b05_001715d8_tmp *object_ptr;
  LocalView_g2m_b05_001715d8_tmp *item_ptr;
  s32 offset;
  offset = value2 * 0x30;
  object_ptr = (void *) (GT_LOAD_P(u8, value->ptr_a8) + offset);
  object_ptr->f32_20 = object3->f32_0;
  object_ptr->f32_24 = object3->f32_4;
  if (((*((s32 *) (((u8 *) (offset + GT_LOAD_P(u8, value->ptr_a8))) + 8))) == 0) && ((object_ptr = (LocalView_g2m_b05_001715d8_tmp *) (((u8 *) GT_LOAD_P(LocalView_g2m_b05_001715d8_tmp, value->ptr_a8)) + ((value2 + (-1)) * 0x30)), (-1) < (value2 + (-1)))))
  {
    if (object_ptr->s32_8 != 1)
    {
      object_ptr = (void *) GT_LOAD_P(LocalView_g2m_b05_001715d8_tmp, value->ptr_a8);
      goto label_1;
    }
    object_ptr->f32_20 = object3->f32_0;
    object_ptr->f32_24 = object3->f32_4;
  }
  object_ptr = (void *) GT_LOAD_P(LocalView_g2m_b05_001715d8_tmp, value->ptr_a8);
  label_1:
  if ((((*((s32 *) (((u8 *) (offset + (u8 *) object_ptr)) + 8))) == 1) && ((item_ptr = ((void *) object_ptr) + ((value2 + 1) * 0x30), (value2 + 1) < (((s32) ((u32) ((GT_LOAD_P(u8, value->ptr_ac) - ((u8 *) object_ptr)) >> 4) * 0xaaaaaaabu)))))) && (item_ptr->s32_8 == 0))
  {
    item_ptr->f32_20 = object3->f32_0;
    item_ptr->f32_24 = object3->f32_4;
  }

  return;
}
