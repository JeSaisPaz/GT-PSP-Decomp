/* GT PSP EBOOT 0x000f85fc - leaf helper */
#include "p2_b03_00.h"
Arg0Object_a4b7a2 *gen_p2_b03_00_000f85fc(Arg0Object_a4b7a2 *object, Arg1Object_04e970 *value2)
{
  LocalView_p2_b03_00_000f85fc_tmp *object_ptr;
  object->u32_0 = value2->u32_10;
  object_ptr = GT_LOAD_P(LocalView_p2_b03_00_000f85fc_tmp, value2->ptr_14);
  GT_STORE_P(object->ptr_4 , object_ptr);
  if (object_ptr != 0)
  {
    object_ptr->s32_4 = object_ptr->s32_4 + 1;
  }
  return object;
}
