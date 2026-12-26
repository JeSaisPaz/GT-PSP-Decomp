/* GT PSP EBOOT 0x0031be38 - leaf helper */
#include "p2r2_b12_00.h"
void *gen_p2r2_b12_00_0031be38(Arg0Object_dc0296 *value, s32 value2)
{
  LocalView_p2r2_b12_00_0031be38_tmp *object_ptr;
  s32 offset;
  object_ptr = GT_LOAD_P(LocalView_p2r2_b12_00_0031be38_tmp, value->ptr_4);
  if (object_ptr == 0)
  {
    return 0;
  }
  offset = 0;
  if (value2 != 0)
  {
    do
    {
      object_ptr = GT_LOAD_P(LocalView_p2r2_b12_00_0031be38_tmp, object_ptr->ptr_8);
      offset = offset + 1;
      if (object_ptr == 0)
      {
        return 0;
      }
    }
    while (value2 != offset);
  }
  return object_ptr;
}
