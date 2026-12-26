/* GT PSP EBOOT 0x001fcb0c - leaf helper */
#include "p2r2_b07_00.h"
void *gen_p2r2_b07_00_001fcb0c(Arg0Object_e775f6 *value)
{
  u32 word;
  LocalView_p2r2_b07_00_001fcb0c_tmp2 *object_ptr;
  object_ptr = GT_LOAD_P(LocalView_p2r2_b07_00_001fcb0c_tmp2, value->ptr_f4);
  if (object_ptr == 0)
  {
    object_ptr = 0;
  }
  else
  {
    word = object_ptr->u32_e0;
    while ((word & 0x1000) != 0)
    {
      object_ptr = FUN_e85b_00164a38((void *) object_ptr);
      if (object_ptr == 0)
      {
        return 0;
      }
      word = object_ptr->u32_e0;
    }

  }
  return object_ptr;
}
