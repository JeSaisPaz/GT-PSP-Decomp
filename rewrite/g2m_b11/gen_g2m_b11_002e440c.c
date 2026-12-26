/* GT PSP EBOOT 0x002e440c - leaf helper */
#include "g2m_b11.h"
void gen_g2m_b11_002e440c(Arg0Object_176a71 *value, Arg1Object_71e436 *value2)
{
  LocalView_g2m_b11_002e440c_tmp *object_ptr;
  u32 word;
  s32 state;
  u32 data_word;
  data_word = value2->u32_c;
  state = value2->s32_4;
  object_ptr = 0;
  if ((-1) < GT_LOAD_P(LocalView_g2m_b11_002e440c_tmp, value->ptr_1c)->s32_8)
  {
    object_ptr = (void *) GT_LOAD_P(LocalView_g2m_b11_002e440c_tmp, value->ptr_1c);
  }
  word = value2->u32_8;
  while (object_ptr != 0)
  {
    if (object_ptr->s32_8 == state)
    {
      object_ptr->s8_52 = (s8) word;
      object_ptr->s8_53 = (s8) data_word;
    }
    object_ptr = (void *) GT_LOAD_P(LocalView_g2m_b11_002e440c_tmp, object_ptr->ptr_4);
    if (object_ptr->s32_8 < 0)
    {
      object_ptr = 0;
    }
  }

  return;
}
