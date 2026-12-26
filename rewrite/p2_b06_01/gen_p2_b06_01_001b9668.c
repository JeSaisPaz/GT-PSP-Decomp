/* GT PSP EBOOT 0x001b9668 - leaf helper */
#include "p2_b06_01.h"
u32 gen_p2_b06_01_001b9668(void *object1)
{
  LocalView_p2_b06_01_001b9668_tmp *object_ptr;
  u32 word;
  object_ptr = FUN_e85b_001b94dc(object1);
  word = 0;
  if (object_ptr != 0)
  {
    word = object_ptr->u32_14c;
  }
  return word;
}
