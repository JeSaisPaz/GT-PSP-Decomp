/* GT PSP EBOOT 0x00372150 - leaf helper */
#include "p2r5_b13_01.h"
void p2r5_p2r5_b13_01_00372150(u32 value, FnPtr_00372150_object2 object2, void *value3, s32 value4, s32 value5)
{
  s32 state;
  u32 word;
  LocalView_p2r5_b13_01_00372150_ptr *object_ptr;
  s32 status;
  u32 *aux_ptr;
  s32 offset;
  offset = (value4 * 2) + 1;
  if (offset < value5)
  {
    do
    {
      status = offset + 1;
      object_ptr = value3 + (offset * 4);
      if (status < value5)
      {
        state = (*object2)(value, object_ptr->u32_0, object_ptr->u32_4);
        if ((-1) < state)
          goto label_1;
        object_ptr = value3 + (status * 4);
        aux_ptr = (value4 * 4) + value3;
        state = (*object2)(value, *aux_ptr, object_ptr->u32_0);
        value4 = status;
      }
      else
      {
        label_1:
        aux_ptr = (value4 * 4) + value3;

        state = (*object2)(value, *aux_ptr, object_ptr->u32_0);
        value4 = offset;
      }
      if ((-1) < state)
      {
        return;
      }
      offset = (value4 * 2) + 1;
      word = *aux_ptr;
      *aux_ptr = object_ptr->u32_0;
      object_ptr->u32_0 = word;
    }
    while (offset < value5);
  }
  return;
}
