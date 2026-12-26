/* GT PSP EBOOT 0x002e6b24 - leaf helper */
#include "p2r9g_b11_00.h"
s8 *p2r9g_p2r9g_b11_00_002e6b24(u8 *object, Arg1Object_30506e *object2, s32 value3, void *value4, void *value5, void *value6)
{
  u8 word;
  s8 state;
  void *aux_ptr;
  s8 *temp_ptr;
  s8 *call_ptr;
  s8 *data_ptr;
  s32 offset;
  while (1)
  {
    aux_ptr = 0;
    if ((*object) == 0)
      break;
    aux_ptr = (void *) FUN_00377a50(value5, (s32) (s8) (*object));
    if (aux_ptr == 0)
    {
      aux_ptr = (void *) ((__INTPTR_TYPE__) ((s32) (s8) (*object)));
      break;
    }
    object = object + 1;
  }

  offset = 0;
  data_ptr = (void *) object2;
  call_ptr = (void *) object;
  if (aux_ptr != 0)
  {
    do
    {
      aux_ptr = (void *) FUN_af70_00377a50(value6, aux_ptr);
      if (aux_ptr != 0)
      {
        call_ptr = (void *) gen_arrs8_0048dd1c;
        break;
      }
      aux_ptr = (void *) FUN_00377a50(value4, (s32) (s8) (*object));
      call_ptr = (void *) (object + 1);
      word = (value3 + (-1)) <= offset;
      if (aux_ptr != 0)
        break;
      if (data_ptr == 0)
      {
        state = *object;
        label_1:
        object = object + 2;

        if ((-1) < ((s32) state))
        {
          object = (void *) call_ptr;
        }
      }
      else
      {
        offset = offset + 1;
        if (word)
        {
          state = *object;
          goto label_1;
        }
        if (((s8) (*object)) < '\0')
        {
          *data_ptr = *object;
          object = object + 1;
          data_ptr = (void *) (((u8 *) data_ptr) + 1);
        }
        *data_ptr = *object;
        data_ptr = (void *) (((u8 *) data_ptr) + 1);
        object = object + 1;
      }
      aux_ptr = (void *) ((__INTPTR_TYPE__) ((s32) (s8) (*object)));
      call_ptr = (void *) object;
    }
    while (aux_ptr != 0);
  }
  if (object2 != 0)
  {
    *data_ptr = '\0';
    data_ptr = (void *) object2;
    if (object2->s8_0 == '\0')
    {
      object2->s8_1 = '\0';
    }
    else
    {
      do
      {
        aux_ptr = (void *) FUN_00377a50(value5, (s32) (*data_ptr));
        temp_ptr = (void *) (((u8 *) data_ptr) + 2);
        if ((-1) < (*data_ptr))
        {
          temp_ptr = (void *) (((u8 *) data_ptr) + 1);
        }
        if (aux_ptr == 0)
        {
          object2 = (void *) data_ptr;
        }
        data_ptr = temp_ptr;
      }
      while ((*temp_ptr) != '\0');
      object2->s8_1 = '\0';
    }
  }
  while (((*call_ptr) != 0) && ((aux_ptr = (void *) FUN_00377a50(value5, (s32) (*call_ptr)), aux_ptr != 0)))
  {
    call_ptr = (void *) (((u8 *) call_ptr) + 1);
  }

  return call_ptr;
}
