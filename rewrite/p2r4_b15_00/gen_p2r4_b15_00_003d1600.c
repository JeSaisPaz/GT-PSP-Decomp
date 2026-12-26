/* GT PSP EBOOT 0x003d1600 - leaf helper */
#include "p2r4_b15_00.h"
void gen_p2r4_b15_00_003d1600(VtableObject_p2r4_b15_00_004bd730 *object)
{
  u8 *object_bytes = (u8 *) object;
  s32 offset;
  VtableObject_p2r4_b15_00_004bd730 *object_ptr;
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004c1488);
  if (object->u32_13c != 0)
  {
    FUN_002f35a0(object->u32_13c);
  }
  FUN_00105d98(((void *) object) + 0x144);
  object_ptr = GT_LOAD_P(VtableObject_p2r4_b15_00_004bd730, object->ptr_140);
  if ((object_ptr != 0) && ((offset = object_ptr->s32_4, object_ptr->s32_4 = offset + (-1), offset == 1)))
  {
    GT_LOAD_FN(Vcall_003d1394_1, GT_LOAD_P(Vtable_003d1394_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr);
    offset = object_ptr->s32_8;
    object_ptr->s32_8 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(Vcall_003d1394_1, GT_LOAD_P(Vtable_003d1394_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
    }
  }
  GT_STORE_P(object->ptr_110 , (void *) gen_tbl_004bd730);
  FUN_1eba_002ee0e8(&object->voidptr_110);
  GT_STORE_P(object->ptr_e4 , (void *) gen_tbl_004bd730);
  FUN_1eba_002ee0e8(&object->voidptr_e4);
  GT_STORE_P(object->ptr_c8 , (void *) gen_tbl_004bd730);
  FUN_1eba_002ee0e8(&object->voidptr_c8);
  GT_STORE_P(object->ptr_9c , (void *) gen_tbl_004bd730);
  FUN_1eba_002ee0e8(&object->voidptr_9c);
  GT_STORE_P(object->ptr_80 , (void *) gen_tbl_004bd730);
  FUN_1eba_002ee0e8(&object->voidptr_80);
  GT_STORE_P(object->ptr_64 , (void *) gen_tbl_004bd730);
  FUN_1eba_002ee0e8((VtableObject_p2r4_b15_00_004bd730 *) (object_bytes + 100));
  GT_STORE_P(object->ptr_48 , (void *) gen_tbl_004bd730);
  FUN_1eba_002ee0e8((VtableObject_p2r4_b15_00_004bd730 *) (object_bytes + 72));
  GT_STORE_P(object->ptr_1c , (void *) gen_tbl_004bd730);
  FUN_1eba_002ee0e8((VtableObject_p2r4_b15_00_004bd730 *) (object_bytes + 28));
  object_ptr = GT_LOAD_P(VtableObject_p2r4_b15_00_004bd730, object->ptr_18);
  if (object_ptr == 0)
  {
    label_1:
    object_ptr = GT_LOAD_P(VtableObject_p2r4_b15_00_004bd730, object->ptr_10);

  }
  else
  {
    offset = object_ptr->s32_4;
    object_ptr->s32_4 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(Vcall_003d1394_1, GT_LOAD_P(Vtable_003d1394_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr);
      offset = object_ptr->s32_8;
      object_ptr->s32_8 = offset + (-1);
      if (offset == 1)
      {
        GT_LOAD_FN(Vcall_003d1394_1, GT_LOAD_P(Vtable_003d1394_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
        goto label_1;
      }
      object_ptr = GT_LOAD_P(VtableObject_p2r4_b15_00_004bd730, object->ptr_10);
    }
    else
    {
      object_ptr = GT_LOAD_P(VtableObject_p2r4_b15_00_004bd730, object->ptr_10);
    }
  }
  if (object_ptr != 0)
  {
    offset = object_ptr->s32_4;
    object_ptr->s32_4 = offset + (-1);
    if (offset != 1)
    {
      object_ptr = GT_LOAD_P(VtableObject_p2r4_b15_00_004bd730, object->ptr_8);
      goto label_2;
    }
    GT_LOAD_FN(Vcall_003d1394_1, GT_LOAD_P(Vtable_003d1394_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr);
    offset = object_ptr->s32_8;
    object_ptr->s32_8 = offset + (-1);
    if (offset != 1)
    {
      object_ptr = GT_LOAD_P(VtableObject_p2r4_b15_00_004bd730, object->ptr_8);
      goto label_2;
    }
    GT_LOAD_FN(Vcall_003d1394_1, GT_LOAD_P(Vtable_003d1394_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
  }
  object_ptr = GT_LOAD_P(VtableObject_p2r4_b15_00_004bd730, object->ptr_8);
  label_2:
  if ((object_ptr != 0) && ((offset = object_ptr->s32_4, object_ptr->s32_4 = offset + (-1), offset == 1)))
  {
    GT_LOAD_FN(Vcall_003d1394_1, GT_LOAD_P(Vtable_003d1394_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr);
    offset = object_ptr->s32_8;
    object_ptr->s32_8 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(Vcall_003d1394_1, GT_LOAD_P(Vtable_003d1394_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
    }
  }

  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004d3118);
  FUN_00360654(object);
  return;
}
