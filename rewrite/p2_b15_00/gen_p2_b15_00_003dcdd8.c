/* GT PSP EBOOT 0x003dcdd8 - leaf helper */
#include "p2_b15_00.h"
void gen_p2_b15_00_003dcdd8(Arg0Object_dd4f50 *object)
{
  s32 offset;
  LocalView_p2_b15_00_003dcdd8_ptr *object_ptr;
  object_ptr = GT_LOAD_P(LocalView_p2_b15_00_003dcdd8_ptr, object->ptr_2c);
  GT_STORE_P(object->ptr_0 , gen_tbl_004c2888);
  if (object_ptr != 0)
  {
    offset = object_ptr->s32_4;
    object_ptr->s32_4 = offset + (-1);
    if (offset != 1)
    {
      object_ptr = GT_LOAD_P(LocalView_p2_b15_00_003dcdd8_ptr, object->ptr_24);
      goto label_1;
    }
    GT_LOAD_FN(Vcall_003dcdd8_1, GT_LOAD_P(Vtable_003dcdd8_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr);
    offset = object_ptr->s32_8;
    object_ptr->s32_8 = offset + (-1);
    if (offset != 1)
    {
      object_ptr = GT_LOAD_P(LocalView_p2_b15_00_003dcdd8_ptr, object->ptr_24);
      goto label_1;
    }
    GT_LOAD_FN(Vcall_003dcdd8_1, GT_LOAD_P(Vtable_003dcdd8_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
  }
  object_ptr = GT_LOAD_P(LocalView_p2_b15_00_003dcdd8_ptr, object->ptr_24);
  label_1:
  if ((object_ptr != 0) && ((offset = object_ptr->s32_8, object_ptr->s32_8 = offset + (-1), offset == 1)))
  {
    GT_LOAD_FN(Vcall_003dcdd8_1, GT_LOAD_P(Vtable_003dcdd8_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
  }

  GT_STORE_P(object->ptr_0 , gen_tbl_004bf000);
  return;
}
