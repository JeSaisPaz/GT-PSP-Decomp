/* GT PSP EBOOT 0x003b7460 - leaf helper */
#include "p2_b14_01.h"
void gen_p2_b14_01_003b7460(VtableObject_p2_b14_01_004bffa0 *object)
{
  Frame_003b7460 frame;
  VtableObject_p2_b14_01_004bffa0 *object_ptr;
  s32 offset;
  GT_STORE_P(object->ptr_0 , gen_tbl_004bff68);
  GT_STORE_P(object->ptr_4 , gen_tbl_004bffa0);
  GT_STORE_P(object->ptr_18 , gen_tbl_004bffbc);
  if (((void *) object) != ((u32 *) ((s32) 0xffffffe4)))
  {
    object_ptr = ((void *) object) + 0x34;
    offset = 3;
    if ((((void *) object) + 0x1c) != (((void *) object) + 0x40))
    {
      do
      {
        FUN_003b6e24(object_ptr->s32_0, object_ptr->s32_4, frame.slot_20);
        if (object_ptr->s32_0 != 0)
        {
          FUN_5ca4_00331254(object_ptr->s32_0);
        }
        offset = offset + (-1);
        object_ptr = ((void *) object_ptr) + (-12);
      }
      while (offset != 0);
    }
  }
  GT_STORE_P(object->ptr_18 , gen_tbl_004c0040);
  GT_STORE_P(object->ptr_4 , gen_tbl_004c0020);
  GT_STORE_P(object->ptr_0 , gen_tbl_004bd730);
  FUN_1eba_002ee0e8(object);
  FUN_00360654(object);
}
