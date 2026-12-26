/* GT PSP EBOOT 0x00314fa8 - leaf helper */
#include "p2r2_b12_00.h"
void *gen_p2r2_b12_00_00314fa8(void *value)
{
  LocalView_p2r2_b12_00_00314fa8_tmp *object_ptr;
  void *aux_ptr;
  void *temp_ptr;
  temp_ptr = GT_LOAD_P(void, gen_ptr_005648fc);
  while (1)
  {
    object_ptr = temp_ptr;
    if (object_ptr == 0)
    {
      return 0;
    }
    temp_ptr = FUN_00331fd8(GT_LOAD_P(u8, object_ptr->ptr_8), value);
    if (temp_ptr == 0)
      break;
    temp_ptr = 0;
    if (object_ptr != 0)
    {
      aux_ptr = GT_LOAD_P(void, object_ptr->voidptr_4);
    }
  }

  if (object_ptr == 0)
  {
    return 0;
  }
  return object_ptr;
}
