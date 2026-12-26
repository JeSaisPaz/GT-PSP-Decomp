/* GT PSP EBOOT 0x002d45f0 - leaf helper */
#include "p2r9g_b11_00.h"
u8 *p2r9g_p2r9g_b11_00_002d45f0(u8 *object, s8 *object2, void *value3, void *value4)
{
  void *aux_ptr;
  s8 state;
  s8 status;
  s8 *cursor;
  while (1)
  {
    aux_ptr = 0;
    cursor = object2;
    if ((*object) == 0)
      goto label_1;
    aux_ptr = (void *) FUN_00377a50(value4, (s32) (s8) (*object));
    if (aux_ptr == 0)
      break;
    object = object + 1;
  }

  state = *object;
  while (1)
  {
    aux_ptr = (void *) ((__INTPTR_TYPE__) ((s32) (s8) state));
    label_1:
    if ((aux_ptr == 0) || ((aux_ptr = (void *) FUN_af70_00377a50(value3, aux_ptr), aux_ptr != 0)))
      break;

    state = *object;
    if ((state < '\0') && ((object = object + 1, cursor != 0)))
    {
      *cursor = state;
      cursor = (void *) (((u8 *) cursor) + 1);
    }
    if (cursor != 0)
    {
      *cursor = *object;
      cursor = (void *) (((u8 *) cursor) + 1);
    }
    object = object + 1;
    state = *object;
  }

  if (cursor == 0)
  {
    state = *object;
  }
  else
  {
    for (; cursor != object2; cursor = (void *) (((u8 *) cursor) + (-1)))
    {
      aux_ptr = (void *) FUN_00377a50(value4, (s32) cursor[-1]);
      if (aux_ptr == 0)
      {
        *cursor = '\0';
        goto label_2;
      }
    }

    *cursor = '\0';
    label_2:
    state = *object;

  }
  status = '\0';
  if (state != '\0')
  {
    aux_ptr = (void *) FUN_91c7_00377a50(value3, (s32) state);
    if (aux_ptr != 0)
      goto label_3;
    status = *object;
  }
  while ((status != 0) && ((aux_ptr = (void *) FUN_00377a50(value4, (s32) status), aux_ptr != 0)))
  {
    label_3:
    object = object + 1;

    status = *object;
  }

  return object;
}
