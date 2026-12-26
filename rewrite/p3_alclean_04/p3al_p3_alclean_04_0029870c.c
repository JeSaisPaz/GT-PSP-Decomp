/* GT PSP EBOOT 0x0029870c - leaf helper */
#include "p3_alclean_04.h"
u32 p3al_p3_alclean_04_0029870c(void *value, void *value2)
{
  LocalView_p3_alclean_04_0029870c_tmp *object_ptr;
  u32 word;
  FUN_003304e0(value + 0x4c);
  object_ptr = FUN_0042ba50(value + 0xc, value2);
  word = 0;
  if ((value + 0x10) != object_ptr)
  {
    word = object_ptr->u32_14;
  }
  FUN_0033057c(value + 0x4c);
  return word;
}
