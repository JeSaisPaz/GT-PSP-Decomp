/* GT PSP EBOOT 0x003a7554 - leaf helper */
#include "p2_b14_00.h"
void gen_p2_b14_00_003a7554(Arg0Object_2f06c4 *object)
{
  Frame_003a7554 frame;
  LocalView_p2_b14_00_003a7554_ptr *object_ptr;
  s32 offset;
  GT_STORE_P(object->ptr_0 , gen_tbl_004bda10);
  if (((void *) object) != ((u32 *) 0xfffffff0))
  {
    offset = 3;
    object_ptr = ((void *) object) + 0x100;
    if ((((void *) object) + 0x10) != (((void *) object) + 0x100))
    {
      do
      {
        FUN_5f3d_003a64e0(((u32 *) object_ptr)[-4], ((u32 *) object_ptr)[-3], frame.slot_20);
        if (((u32 *) object_ptr)[-4] != 0)
        {
          FUN_a7cb_00331254(((u32 *) object_ptr)[-4]);
        }
        offset = offset + (-1);
        object_ptr = ((void *) object_ptr) + (-80);
      }
      while (offset != 0);
    }
  }
  object_ptr = GT_LOAD_P(void, object->voidptr_c);
  if (object_ptr != 0)
  {
    GT_LOAD_FN(Vcall_003a7554_1, GT_LOAD_P(Vtable_003a7554_ptr, object_ptr->ptr_0)->ptr_0)(object_ptr, object->u32_8);
    object->u32_c = 0;
    object->u32_8 = 0;
  }
  GT_STORE_P(object->ptr_0 , gen_tbl_004bb368);
  FUN_00360654(object);
  return;
}
