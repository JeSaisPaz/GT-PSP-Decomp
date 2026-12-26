/* GT PSP EBOOT 0x003ad91c - leaf helper */
#include "p2r5_b14_01.h"
void p2r5_p2r5_b14_01_003ad91c(void *value, s32 value2, s32 value3, u32 value4, FnPtr_003ad91c_object5 object5)
{
  s32 state;
  s32 status;
  u32 *aux_ptr;
  if (value3 < value2)
  {
    do
    {
      status = (value2 + (-1)) / 2;
      aux_ptr = value + (status * 4);
      state = (*object5)(*aux_ptr, value4);
      if (state == 0)
        goto label_1;
      *((u32 *) ((value2 * 4) + value)) = *aux_ptr;
      value2 = status;
    }
    while (value3 < status);
    *aux_ptr = value4;
  }
  else
  {
    label_1:
    *((u32 *) (value + (value2 * 4))) = value4;

  }
  return;
}
