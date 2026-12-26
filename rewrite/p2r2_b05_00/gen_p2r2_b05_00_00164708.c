/* GT PSP EBOOT 0x00164708 - leaf helper */
#include "p2r2_b05_00.h"
void *gen_p2r2_b05_00_00164708(void *object1)
{
  LocalView_p2r2_b05_00_00164708_tmp *object_ptr;
  u32 word;
  object_ptr = FUN_00161d98(object1);
  if (object_ptr == 0)
  {
    object_ptr = 0;
  }
  else
  {
    word = object_ptr->u32_e0;
    while ((word & 0x1000) != 0)
    {
      object_ptr = FUN_00161d98(object_ptr);
      if (object_ptr == 0)
      {
        return 0;
      }
      word = object_ptr->u32_e0;
    }

  }
  return object_ptr;
}
