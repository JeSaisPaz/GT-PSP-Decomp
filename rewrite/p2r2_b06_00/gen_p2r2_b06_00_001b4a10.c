/* GT PSP EBOOT 0x001b4a10 - leaf helper */
#include "p2r2_b06_00.h"
void *gen_p2r2_b06_00_001b4a10(Arg0Object_6f8851 *value, s32 *object2)
{
  s32 *aux_ptr;
  LocalView_p2r2_b06_00_001b4a10_tmp *object_ptr;
  object_ptr = GT_LOAD_P(LocalView_p2r2_b06_00_001b4a10_tmp, value->ptr_c);
  while (1)
  {
    if (object_ptr == 0)
    {
      return 0;
    }
    aux_ptr = FUN_00277cc0(object_ptr);
    if ((*aux_ptr) == (*object2))
      break;
    object_ptr = GT_LOAD_P(LocalView_p2r2_b06_00_001b4a10_tmp, object_ptr->ptr_54);
  }

  return object_ptr;
}
