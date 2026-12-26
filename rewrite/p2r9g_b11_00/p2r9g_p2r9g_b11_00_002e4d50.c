/* GT PSP EBOOT 0x002e4d50 - leaf helper */
#include "p2r9g_b11_00.h"
void p2r9g_p2r9g_b11_00_002e4d50(Arg0Object_888447 *value, Arg1Object_9b18e8 *value2)
{
  u16 word;
  s16 state;
  s32 status;
  s32 offset;
  s16 *aux_ptr;
  void *temp_ptr;
  LocalView_p2r9g_b11_00_002e4d50_tmp3 *object_ptr;
  void *call_ptr;
  word = ((s16) value2->u16_2);
  object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b11_00_002e4d50_tmp3, value->ptr_10);
  call_ptr = (void *) ((__INTPTR_TYPE__) ((s32) value->s16_4c));
  if ((word & 0x200) != 0)
  {
    call_ptr = (void *) ((__INTPTR_TYPE__) ((((s32) ((__INTPTR_TYPE__) call_ptr)) * value2->s16_12) >> 0xc));
  }
  if ((word & 0x800) != 0)
  {
    offset = FUN_002d586c((s32) value2->s16_16);
    call_ptr = (void *) ((__INTPTR_TYPE__) ((((s32) ((__INTPTR_TYPE__) call_ptr)) * offset) >> 0xc));
  }
  offset = 0;
  if ((word & 0x100) != 0)
  {
    offset = (s32) value2->s16_10;
  }
  if (object_ptr->s32_14 == 1)
  {
    offset = offset + (((*(((u8 *) (((void *) object_ptr) + (value->s8_b * 6))) + 0x3d)) - 0x40) * 0x40);
  }
  if (offset == 0)
  {
    status = (s8) value->u8_36;
  }
  else
  {
    if (offset < 0)
    {
      status = (s8) value->s8_52;
    }
    else
    {
      if (offset < 1)
      {
        status = (s8) value->u8_36;
        goto label_1;
      }
      status = (s8) value->s8_53;
    }
    object_ptr = (void *) FUN_7699_002d586c(((status * 0x80) * offset) >> 0xc);
    call_ptr = (void *) ((__INTPTR_TYPE__) ((((s32) ((__INTPTR_TYPE__) call_ptr)) * ((s32) ((__INTPTR_TYPE__) object_ptr))) >> 0xc));
    status = (s8) value->u8_36;
  }
  label_1:
  object_ptr = 0;

  if ('\0' < status)
  {
    aux_ptr = ((void *) value) + 0x38;
    state = *aux_ptr;
    while (1)
    {
      object_ptr = ((void *) object_ptr) + 1;
      aux_ptr = (s16 *) (((u8 *) aux_ptr) + 2);
      if ((-1) < state)
      {
        FUN_6fa3_002eb874((s32) state, 5, call_ptr, 0);
        status = (s8) value->u8_36;
      }
      if (status <= ((s32) ((__INTPTR_TYPE__) object_ptr)))
        break;
      state = *aux_ptr;
    }

  }
  return;
}
