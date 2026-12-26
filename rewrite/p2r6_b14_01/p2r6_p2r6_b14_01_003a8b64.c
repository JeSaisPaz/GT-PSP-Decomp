/* GT PSP EBOOT 0x003a8b64 - leaf helper */
#include "p2r6_b14_01.h"
void p2r6_p2r6_b14_01_003a8b64(VtableObject_p2r6_b14_01_004bd730 *value)
{
  Frame_003a8b64 frame;
  void *aux_ptr;
  VtableObject_p2r6_b14_01_004bd730 *object_ptr;
  VtableObject_p2r6_b14_01_004bd730 *item_ptr;
  VtableObject_p2r6_b14_01_004bd730 *node_ptr;
  VtableObject_p2r6_b14_01_004bd730 *record_ptr;
  record_ptr = GT_LOAD_P(VtableObject_p2r6_b14_01_004bd730, value->ptr_c);
  if (record_ptr == 0)
  {
    return;
  }
  item_ptr = GT_LOAD_P(VtableObject_p2r6_b14_01_004bd730, record_ptr->ptr_68);
  if ((((item_ptr != 0) && (GT_LOAD_P(VtableObject_p2r6_b14_01_004bd730, record_ptr->ptr_20) != 0)) && ((object_ptr = GT_LOAD_P(void, GT_LOAD_P(VtableObject_p2r6_b14_01_004bd730, record_ptr->ptr_20)->voidptr_8), object_ptr != 0))) && (item_ptr->s32_48 == object_ptr->s32_48))
  {
    item_ptr->u32_48 = 0;
  }
  GT_STORE_P(record_ptr->ptr_b74 , (void *) gen_tbl_004bd730);
  FUN_1eba_002ee0e8(&record_ptr->voidptr_b74);
  GT_STORE_P(record_ptr->ptr_b68 , (void *) gen_tbl_004bd730);
  FUN_1eba_002ee0e8(&record_ptr->voidptr_b68);
  GT_STORE_P(record_ptr->ptr_b58 , (void *) gen_tbl_004bd730);
  FUN_1eba_002ee0e8(&record_ptr->voidptr_b58);
  GT_STORE_P(record_ptr->ptr_b4c , (void *) gen_tbl_004bd730);
  FUN_1eba_002ee0e8(&record_ptr->voidptr_b4c);
  GT_STORE_P(record_ptr->ptr_b40 , (void *) gen_tbl_004bd730);
  FUN_1eba_002ee0e8(&record_ptr->voidptr_b40);
  GT_STORE_P(record_ptr->ptr_b30 , (void *) gen_tbl_004bd730);
  FUN_1eba_002ee0e8(&record_ptr->voidptr_b30);
  GT_STORE_P(record_ptr->ptr_b20 , (void *) gen_tbl_004bd730);
  FUN_1eba_002ee0e8((VtableObject_p2r6_b14_01_004bd730 *) (((u8 *) record_ptr) + 0xb20));
  GT_STORE_P(record_ptr->ptr_b14 , (void *) gen_tbl_004be2b0);
  FUN_002f46dc((VtableObject_p2r6_b14_01_004bd730 *) (((u8 *) record_ptr) + 0xb14));
  GT_STORE_P(record_ptr->ptr_b0c , (void *) gen_tbl_004be288);
  FUN_002f46dc((VtableObject_p2r6_b14_01_004bd730 *) (((u8 *) record_ptr) + 0xb0c));
  FUN_003a8238(record_ptr->u32_8e0, record_ptr->u32_8e4, frame.slot_20);
  if (record_ptr->s32_8e0 != 0)
  {
    FUN_00331254(record_ptr->s32_8e0);
  }
  FUN_00105d98((VtableObject_p2r6_b14_01_004bd730 *) (((u8 *) record_ptr) + 0x60));
  node_ptr = GT_LOAD_P(VtableObject_p2r6_b14_01_004bd730, record_ptr->ptr_5c);
  if ((node_ptr != 0) && ((item_ptr = GT_LOAD_P(VtableObject_p2r6_b14_01_004bd730, node_ptr->ptr_4), GT_STORE_P(node_ptr->ptr_4 , (VtableObject_p2r6_b14_01_004bd730 *) (((u8 *) item_ptr) + (-1))), item_ptr == ((void *) 1))))
  {
    GT_LOAD_FN(Vcall_003a8b64_1, GT_LOAD_P(Vtable_003a8b64_ptr, node_ptr->ptr_0)->ptr_8)(node_ptr);
    item_ptr = GT_LOAD_P(VtableObject_p2r6_b14_01_004bd730, node_ptr->ptr_8);
    GT_STORE_P(node_ptr->ptr_8 , (VtableObject_p2r6_b14_01_004bd730 *) (((u8 *) item_ptr) + (-1)));
    if (item_ptr == ((void *) 1))
    {
      GT_LOAD_FN(Vcall_003a8b64_1, GT_LOAD_P(Vtable_003a8b64_ptr, node_ptr->ptr_0)->ptr_c)(node_ptr);
    }
  }
  if (record_ptr != ((void *) ((__INTPTR_TYPE__) (-0x38))))
  {
    item_ptr = (VtableObject_p2r6_b14_01_004bd730 *) (((u8 *) record_ptr) + 0x48);
    object_ptr = (VtableObject_p2r6_b14_01_004bd730 *) (((u8 *) record_ptr) + 0x58);
    while (aux_ptr = item_ptr, ((void *) object_ptr) != ((VtableObject_p2r6_b14_01_004bd730 *) (((u8 *) record_ptr) + 0x38)))
    {
      FUN_00105d98(aux_ptr);
      item_ptr = (VtableObject_p2r6_b14_01_004bd730 *) (((u8 *) aux_ptr) + (-0x10));
      object_ptr = aux_ptr;
    }

  }
  FUN_00105d98((VtableObject_p2r6_b14_01_004bd730 *) (((u8 *) record_ptr) + 0x28));
  node_ptr = GT_LOAD_P(VtableObject_p2r6_b14_01_004bd730, record_ptr->ptr_24);
  if (node_ptr == 0)
  {
    label_1:
    node_ptr = GT_LOAD_P(VtableObject_p2r6_b14_01_004bd730, record_ptr->ptr_1c);

  }
  else
  {
    item_ptr = GT_LOAD_P(VtableObject_p2r6_b14_01_004bd730, node_ptr->ptr_4);
    GT_STORE_P(node_ptr->ptr_4 , (VtableObject_p2r6_b14_01_004bd730 *) (((u8 *) item_ptr) + (-1)));
    if (item_ptr == ((void *) 1))
    {
      GT_LOAD_FN(Vcall_003a8b64_1, GT_LOAD_P(Vtable_003a8b64_ptr, node_ptr->ptr_0)->ptr_8)(node_ptr);
      item_ptr = GT_LOAD_P(VtableObject_p2r6_b14_01_004bd730, node_ptr->ptr_8);
      GT_STORE_P(node_ptr->ptr_8 , ((void *) item_ptr) + (-1));
      if (item_ptr == ((void *) 1))
      {
        GT_LOAD_FN(Vcall_003a8b64_1, GT_LOAD_P(Vtable_003a8b64_ptr, node_ptr->ptr_0)->ptr_c)(node_ptr);
        goto label_1;
      }
      node_ptr = GT_LOAD_P(VtableObject_p2r6_b14_01_004bd730, record_ptr->ptr_1c);
    }
    else
    {
      node_ptr = GT_LOAD_P(VtableObject_p2r6_b14_01_004bd730, record_ptr->ptr_1c);
    }
  }
  if (node_ptr == 0)
  {
    label_2:
    node_ptr = GT_LOAD_P(VtableObject_p2r6_b14_01_004bd730, record_ptr->ptr_14);

  }
  else
  {
    item_ptr = GT_LOAD_P(VtableObject_p2r6_b14_01_004bd730, node_ptr->ptr_4);
    GT_STORE_P(node_ptr->ptr_4 , ((void *) item_ptr) + (-1));
    if (item_ptr == ((void *) 1))
    {
      GT_LOAD_FN(Vcall_003a8b64_1, GT_LOAD_P(Vtable_003a8b64_ptr, node_ptr->ptr_0)->ptr_8)(node_ptr);
      item_ptr = GT_LOAD_P(VtableObject_p2r6_b14_01_004bd730, node_ptr->ptr_8);
      GT_STORE_P(node_ptr->ptr_8 , ((void *) item_ptr) + (-1));
      if (item_ptr == ((void *) 1))
      {
        GT_LOAD_FN(Vcall_003a8b64_1, GT_LOAD_P(Vtable_003a8b64_ptr, node_ptr->ptr_0)->ptr_c)(node_ptr);
        goto label_2;
      }
      node_ptr = GT_LOAD_P(VtableObject_p2r6_b14_01_004bd730, record_ptr->ptr_14);
    }
    else
    {
      node_ptr = GT_LOAD_P(VtableObject_p2r6_b14_01_004bd730, record_ptr->ptr_14);
    }
  }
  if (node_ptr == 0)
  {
    label_3:
    node_ptr = GT_LOAD_P(VtableObject_p2r6_b14_01_004bd730, record_ptr->ptr_c);

  }
  else
  {
    item_ptr = GT_LOAD_P(VtableObject_p2r6_b14_01_004bd730, node_ptr->ptr_4);
    GT_STORE_P(node_ptr->ptr_4 , ((void *) item_ptr) + (-1));
    if (item_ptr == ((void *) 1))
    {
      GT_LOAD_FN(Vcall_003a8b64_1, GT_LOAD_P(Vtable_003a8b64_ptr, node_ptr->ptr_0)->ptr_8)(node_ptr);
      item_ptr = GT_LOAD_P(VtableObject_p2r6_b14_01_004bd730, node_ptr->ptr_8);
      GT_STORE_P(node_ptr->ptr_8 , ((void *) item_ptr) + (-1));
      if (item_ptr == ((void *) 1))
      {
        GT_LOAD_FN(Vcall_003a8b64_1, GT_LOAD_P(Vtable_003a8b64_ptr, node_ptr->ptr_0)->ptr_c)(node_ptr);
        goto label_3;
      }
      node_ptr = GT_LOAD_P(VtableObject_p2r6_b14_01_004bd730, record_ptr->ptr_c);
    }
    else
    {
      node_ptr = GT_LOAD_P(VtableObject_p2r6_b14_01_004bd730, record_ptr->ptr_c);
    }
  }
  if (node_ptr != 0)
  {
    item_ptr = GT_LOAD_P(VtableObject_p2r6_b14_01_004bd730, node_ptr->ptr_4);
    GT_STORE_P(node_ptr->ptr_4 , (void *) (((u8 *) item_ptr) + (-1)));
    if (item_ptr != ((void *) 1))
    {
      node_ptr = GT_LOAD_P(VtableObject_p2r6_b14_01_004bd730, record_ptr->ptr_4);
      goto label_4;
    }
    GT_LOAD_FN(Vcall_003a8b64_1, GT_LOAD_P(Vtable_003a8b64_ptr, node_ptr->ptr_0)->ptr_8)(node_ptr);
    item_ptr = GT_LOAD_P(VtableObject_p2r6_b14_01_004bd730, node_ptr->ptr_8);
    GT_STORE_P(node_ptr->ptr_8 , (void *) (((u8 *) item_ptr) + (-1)));
    if (item_ptr != ((void *) 1))
    {
      node_ptr = GT_LOAD_P(VtableObject_p2r6_b14_01_004bd730, record_ptr->ptr_4);
      goto label_4;
    }
    GT_LOAD_FN(Vcall_003a8b64_1, GT_LOAD_P(Vtable_003a8b64_ptr, node_ptr->ptr_0)->ptr_c)(node_ptr);
  }
  node_ptr = GT_LOAD_P(VtableObject_p2r6_b14_01_004bd730, record_ptr->ptr_4);
  label_4:
  if ((node_ptr != 0) && ((item_ptr = GT_LOAD_P(VtableObject_p2r6_b14_01_004bd730, node_ptr->ptr_4), GT_STORE_P(node_ptr->ptr_4 , ((void *) item_ptr) + (-1)), item_ptr == ((void *) 1))))
  {
    GT_LOAD_FN(Vcall_003a8b64_1, GT_LOAD_P(Vtable_003a8b64_ptr, node_ptr->ptr_0)->ptr_8)(node_ptr);
    item_ptr = GT_LOAD_P(VtableObject_p2r6_b14_01_004bd730, node_ptr->ptr_8);
    GT_STORE_P(node_ptr->ptr_8 , ((void *) item_ptr) + (-1));
    if (item_ptr == ((void *) 1))
    {
      GT_LOAD_FN(Vcall_003a8b64_1, GT_LOAD_P(Vtable_003a8b64_ptr, node_ptr->ptr_0)->ptr_c)(node_ptr);
    }
  }

  FUN_00360654(record_ptr);
  return;
}
