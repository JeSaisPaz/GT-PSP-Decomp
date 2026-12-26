/* GT PSP EBOOT 0x002e3f3c - leaf helper */
#include "g2m_b11.h"
void gen_g2m_b11_002e3f3c(Arg0Object_ad2e28 *value, Arg1Object_9266ff *value2)
{
  s8 state;
  LocalView_g2m_b11_002e3f3c_tmp *object_ptr;
  LocalView_g2m_b11_002e3f3c_tmp2 *item_ptr;
  s32 offset;
  s32 status;
  object_ptr = 0;
  if ((-1) < GT_LOAD_P(LocalView_g2m_b11_002e3f3c_tmp, value->ptr_1c)->s32_8)
  {
    object_ptr = (void *) GT_LOAD_P(LocalView_g2m_b11_002e3f3c_tmp, value->ptr_1c);
  }
  status = value2->s32_4;
  while (object_ptr != 0)
  {
    state = object_ptr->s8_36;
    offset = 0;
    if ('\0' < state)
    {
      item_ptr = ((void *) object_ptr) + 0x30;
      do
      {
        if ((-1) < item_ptr->s16_8)
        {
          FUN_002eb874((s32) item_ptr->s16_8, 2, 0, 0);
          if (status == 0)
          {
            state = object_ptr->s8_36;
          }
          else
          {
            FUN_002eb1a8((s32) item_ptr->s16_8);
            state = object_ptr->s8_36;
            item_ptr->u16_8 = 0xffff;
          }
        }
        offset = offset + 1;
        item_ptr = ((void *) item_ptr) + 2;
      }
      while (offset < state);
    }
    object_ptr = (void *) GT_LOAD_P(LocalView_g2m_b11_002e3f3c_tmp, object_ptr->ptr_4);
    if (object_ptr->s32_8 < 0)
    {
      object_ptr = 0;
    }
  }

  return;
}
