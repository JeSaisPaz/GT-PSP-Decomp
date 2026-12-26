/* GT PSP EBOOT 0x002e432c - leaf helper */
#include "g2m_b11.h"
void gen_g2m_b11_002e432c(Arg0Object_69adae *value, Arg1Object_71e436 *value2)
{
  s16 state;
  s8 status;
  LocalView_g2m_b11_002e432c_tmp *object_ptr;
  s16 *aux_ptr;
  s32 offset;
  u32 result;
  u32 call_result;
  s32 mode;
  call_result = value2->u32_c;
  mode = value2->s32_4;
  object_ptr = 0;
  if ((-1) < GT_LOAD_P(LocalView_g2m_b11_002e432c_tmp, value->ptr_1c)->s32_8)
  {
    object_ptr = (void *) GT_LOAD_P(LocalView_g2m_b11_002e432c_tmp, value->ptr_1c);
  }
  result = value2->u32_8;
  do
  {
    if (object_ptr == 0)
    {
      return;
    }
    if (object_ptr->s32_8 == mode)
    {
      status = object_ptr->s8_36;
      offset = 0;
      if (status < '\x01')
        goto label_1;
      aux_ptr = ((void *) object_ptr) + 0x38;
      state = *aux_ptr;
      while (1)
      {
        offset = offset + 1;
        aux_ptr = (s16 *) (((u8 *) aux_ptr) + 2);
        if ((-1) < state)
        {
          FUN_002eb874((s32) state, 7, result, call_result);
          status = object_ptr->s8_36;
        }
        if (status <= offset)
          break;
        state = *aux_ptr;
      }

      object_ptr = (void *) GT_LOAD_P(LocalView_g2m_b11_002e432c_tmp, object_ptr->ptr_4);
    }
    else
    {
      label_1:
      object_ptr = (void *) GT_LOAD_P(LocalView_g2m_b11_002e432c_tmp, object_ptr->ptr_4);

    }
    if (object_ptr->s32_8 < 0)
    {
      object_ptr = 0;
    }
  }
  while (1);
}
