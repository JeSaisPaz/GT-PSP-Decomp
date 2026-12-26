/* GT PSP EBOOT 0x001f5ed4 - leaf helper */
#include "b07_proj_03.h"
Arg0Object_8c0040 *gen_b07_proj_03_001f5ed4(Arg0Object_8c0040 *object, s32 value2)
{
  LocalView_b07_proj_03_001f5ed4_tmp *object_ptr;
  void *cursor;
  GT_STORE_P(object->ptr_0 , gen_arru8_00570fdc);
  object_ptr = FUN_001f5e54();
  object_ptr = GT_LOAD_P(LocalView_b07_proj_03_001f5ed4_tmp, object_ptr->ptr_c);
  cursor = FUN_001f5e54();
  while (1)
  {
    if (object_ptr == (cursor + 4))
    {
      return object;
    }
    if (value2 == object_ptr->s32_14)
      break;
    object_ptr = gt_ptr_from_u32((u32) FUN_0035b100(object_ptr));
  }

  FUN_1eba_003815e0(object, ((void *) object_ptr) + 16);
  return object;
}
