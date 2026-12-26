/* GT PSP EBOOT 0x0031528c - leaf helper */
#include "p2r2_b12_00.h"
void *gen_p2r2_b12_00_0031528c(Arg0Object_65cca9 *value, void *value2, s8 value3)
{
  LocalView_p2r2_b12_00_0031528c_tmp *object_ptr;
  s32 state;
  do
  {
    object_ptr = GT_LOAD_P(LocalView_p2r2_b12_00_0031528c_tmp, value->ptr_c);
    if (object_ptr == 0)
    {
      return 0;
    }
    do
    {
      state = FUN_aae9_00331fd8(GT_LOAD_P(u8, object_ptr->ptr_8), value2);
      if (state == 0)
      {
        if (object_ptr != 0)
        {
          return object_ptr;
        }
        break;
      }
      if (object_ptr == 0)
      {
        object_ptr = 0;
      }
      else
      {
        object_ptr = GT_LOAD_P(LocalView_p2r2_b12_00_0031528c_tmp, object_ptr->ptr_4);
      }
    }
    while (object_ptr != 0);
    if (value3 == '\0')
    {
      return 0;
    }
    value = GT_LOAD_P(Arg0Object_65cca9, value->ptr_30);
    if (value == 0)
    {
      return 0;
    }
    value3 = '\x01';
  }
  while (1);
}
