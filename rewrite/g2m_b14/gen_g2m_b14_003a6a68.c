/* GT PSP EBOOT 0x003a6a68 - leaf helper */
#include "g2m_b14.h"
s32 gen_g2m_b14_003a6a68(Arg0Object_5dffd3 *value, s32 value2)
{
  LocalView_g2m_b14_003a6a68_tmp *object_ptr;
  s32 word;
  word = 0;
  object_ptr = (LocalView_g2m_b14_003a6a68_tmp *) (((u8 *) (((void *) value) + (value->s32_108 * 0x50))) + 0x10);
  if (((((-1) < value->s32_108) && (object_ptr != 0)) && ((-1) < value2)) && (value2 < (((s32) ((u32) ((object_ptr->s32_44 - object_ptr->s32_40) >> 2) * 0x2fa0be83u)))))
  {
    word = (object_ptr->s32_40 + (value2 * 0xac)) + 0xa4;
  }
  return word;
}
