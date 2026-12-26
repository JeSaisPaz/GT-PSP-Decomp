/* GT PSP EBOOT 0x003be224 - leaf helper */
#include "p2r4_b14_01.h"
void gen_p2r4_b14_01_003be224(VtableObject_p2r4_b14_01_004c0250 *object, u32 value2, u32 value3, float fvalue4)
{
  s32 offset;
  VtableObject_p2r4_b14_01_004c0250 *object_ptr;
  object_ptr = GT_LOAD_P(VtableObject_p2r4_b14_01_004c0250, object->ptr_14);
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004c0200);
  GT_STORE_P(object->ptr_8 , (void *) gen_tbl_004c0250);
  GT_STORE_P(object->ptr_c , (void *) gen_tbl_004c0264);
  if ((object_ptr != 0) && ((offset = object_ptr->s32_4, object_ptr->s32_4 = offset + (-1), offset == 1)))
  {
    GT_LOAD_FN(Vcall_003be224_1, GT_LOAD_P(Vtable_003be224_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr, gt_ptr_from_u32(value2), gt_ptr_from_u32(value3), fvalue4);
    offset = object_ptr->s32_8;
    object_ptr->s32_8 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(Vcall_003be224_1, GT_LOAD_P(Vtable_003be224_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr, 0, 0, 0.0f);
    }
  }
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004bb518);
  GT_STORE_P(object->ptr_c , (void *) gen_tbl_004bb560);
  GT_STORE_P(object->ptr_8 , (void *) gen_tbl_004bb548);
  return;
}
