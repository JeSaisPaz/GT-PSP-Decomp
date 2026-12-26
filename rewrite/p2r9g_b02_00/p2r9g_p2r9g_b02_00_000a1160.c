/* GT PSP EBOOT 0x000a1160 - leaf helper */
#include "p2r9g_b02_00.h"
void p2r9g_p2r9g_b02_00_000a1160(VtableObject_p2r9g_b02_00_004bec30 *object)
{
  Frame_000a1160 frame;
  VtableObject_p2r9g_b02_00_004bec30 *object_ptr;
  VtableObject_p2r9g_b02_00_004bec30 *item_ptr;
  u32 result;
  VtableObject_p2r9g_b02_00_004bec30 *node_ptr;
  s32 offset;
  u8 *object_bytes = (u8 *) object;
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004be9a8);
  FUN_0009f750(object);
  GT_STORE_P(object->ptr_318 , (void *) gen_tbl_004bec30);
  GT_STORE_P(object->ptr_31c , (void *) gen_tbl_004bec4c);
  FUN_000a4420(&object->voidptr_318);
  FUN_003aa078(object->u32_338, object->u32_33c, frame.slot_2f);
  if (object->u32_338 == 0)
  {
    result = object->u32_32c;
  }
  else
  {
    FUN_5ca4_00331254(object->u32_338);
    result = object->u32_32c;
  }
  FUN_003a8238(result, object->u32_330, &frame.slot_30);
  if (object->u32_32c != 0)
  {
    FUN_5ca4_00331254(object->u32_32c);
  }
  GT_STORE_P(object->ptr_31c , (void *) gen_tbl_004bea98);
  GT_STORE_P(object->ptr_318 , (void *) gen_tbl_004beab0);
  node_ptr = (void *) GT_LOAD_P(void, object->voidptr_274);
  if (node_ptr != 0)
  {
    GT_LOAD_FN(Vcall_000a08c8_1, GT_LOAD_P(Vtable_000a08c8_ptr3, node_ptr->ptr_0)->ptr_0)(node_ptr, object->u32_270);
    object->u32_274 = 0;
    object->u32_270 = 0;
  }
  GT_STORE_P(object->ptr_20 , (void *) gen_tbl_004becb8);
  GT_STORE_P(object->ptr_24 , (void *) gen_tbl_004beddc);
  if ((((void *) object) != ((u32 *) ((__INTPTR_TYPE__) ((s32) 0xfffffecc)))) && ((node_ptr = ((void *) object) + 0x164, (((void *) object) + 0x134) != node_ptr)))
  {
    item_ptr = ((void *) object) + 0x158;
    offset = 4;
    object_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_0);
    while (1)
    {
      node_ptr = ((void *) node_ptr) + (-12);
      offset = offset + (-1);
      item_ptr = ((void *) item_ptr) + (-12);
      GT_LOAD_FN(Vcall_000a08c8_1, GT_LOAD_P(Vtable_000a08c8_ptr3, *(GT_PTR32(Vtable_000a08c8_ptr3) *) node_ptr)->ptr_0)(node_ptr, 0);
      if (offset == 0)
        break;
      object_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_0);
    }

  }
  node_ptr = (VtableObject_p2r9g_b02_00_004bec30 *) (object_bytes + 308);
  if ((((void *) object) != ((u32 *) ((__INTPTR_TYPE__) 0xffffff3c))) && ((object_ptr = (VtableObject_p2r9g_b02_00_004bec30 *) (object_bytes + 280), ((void *) (object_bytes + 196)) != node_ptr)))
  {
    offset = 4;
    item_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_0);
    while (1)
    {
      node_ptr = (VtableObject_p2r9g_b02_00_004bec30 *) (((u8 *) node_ptr) + (-28));
      offset = offset + (-1);
      object_ptr = (VtableObject_p2r9g_b02_00_004bec30 *) (((u8 *) object_ptr) + (-28));
      GT_LOAD_FN(Vcall_000a08c8_1, GT_LOAD_P(Vtable_000a08c8_ptr3, *(GT_PTR32(Vtable_000a08c8_ptr3) *) node_ptr)->ptr_0)(node_ptr, 0);
      if (offset == 0)
        break;
      item_ptr = (void *) GT_LOAD_P(void, object_ptr->voidptr_0);
    }

  }
  GT_STORE_P(object->ptr_20 , (void *) gen_tbl_004bb428);
  GT_STORE_P(object->ptr_24 , (void *) gen_tbl_004bd6a0);
  GT_STORE_P(object->ptr_10 , (void *) gen_tbl_004bead8);
  FUN_000a3548((VtableObject_p2r9g_b02_00_004bec30 *) (object_bytes + 8));
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004beae8);
  return;
}
