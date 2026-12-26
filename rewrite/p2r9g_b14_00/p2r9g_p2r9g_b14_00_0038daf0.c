/* GT PSP EBOOT 0x0038daf0 - leaf helper */
#include "p2r9g_b14_00.h"
u32 p2r9g_p2r9g_b14_00_0038daf0(VtableObject_p2r9g_b14_00_004bb654 *object)
{
  Frame_0038daf0 frame;
  u8 word;
  VtableObject_p2r9g_b14_00_004bb654 *object_ptr;
  s32 offset;
  u32 result;
  VtableObject_p2r9g_b14_00_004bb654 *item_ptr;
  VtableObject_p2r9g_b14_00_004bb654 *node_ptr;
  u32 *cursor;
  s32 *aux_ptr;
  u8 *object_bytes = (u8 *) object;
  GT_STORE_P(object->ptr_0 , (void *) gen_tbl_004bb5e8);
  GT_STORE_P(object->ptr_64 , (void *) gen_tbl_004bb654);
  FUN_0038cdb0(&object->u32_4270, GT_LOAD_P(void, object->voidptr_4270), GT_LOAD_P(void, object->voidptr_4274));
  FUN_0038cdb0(&object->u32_427c, GT_LOAD_P(void, object->voidptr_427c), GT_LOAD_P(void, object->voidptr_4280));
  node_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b14_00_004bb654, object->ptr_469c);
  GT_STORE_P(object->ptr_4658 , (void *) gen_tbl_004c2850);
  if ((node_ptr != 0) && ((offset = node_ptr->s32_4, node_ptr->s32_4 = offset + (-1), offset == 1)))
  {
    GT_LOAD_FN(Vcall_0038ce50_1, GT_LOAD_P(Vtable_0038ce50_ptr, node_ptr->ptr_0)->ptr_8)(node_ptr);
    offset = node_ptr->s32_8;
    node_ptr->s32_8 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(Vcall_0038ce50_1, GT_LOAD_P(Vtable_0038ce50_ptr, node_ptr->ptr_0)->ptr_c)(node_ptr);
    }
  }
  GT_STORE_P(object->ptr_4658 , (void *) gen_tbl_004c2838);
  sceKernelDeleteLwMutex_00324dc4(((void *) object) + 0x4670);
  node_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b14_00_004bb654, object->ptr_4668);
  if (node_ptr == 0)
  {
    label_1:
    node_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b14_00_004bb654, object->ptr_4660);

  }
  else
  {
    offset = node_ptr->s32_4;
    node_ptr->s32_4 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(Vcall_0038ce50_1, GT_LOAD_P(Vtable_0038ce50_ptr, node_ptr->ptr_0)->ptr_8)(node_ptr);
      offset = node_ptr->s32_8;
      node_ptr->s32_8 = offset + (-1);
      if (offset == 1)
      {
        GT_LOAD_FN(Vcall_0038ce50_1, GT_LOAD_P(Vtable_0038ce50_ptr, node_ptr->ptr_0)->ptr_c)(node_ptr);
        goto label_1;
      }
      node_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b14_00_004bb654, object->ptr_4660);
    }
    else
    {
      node_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b14_00_004bb654, object->ptr_4660);
    }
  }
  if (node_ptr == 0)
  {
    label_2:
    result = object->u32_45dc;

  }
  else
  {
    offset = node_ptr->s32_4;
    node_ptr->s32_4 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(Vcall_0038ce50_1, GT_LOAD_P(Vtable_0038ce50_ptr, node_ptr->ptr_0)->ptr_8)(node_ptr);
      offset = node_ptr->s32_8;
      node_ptr->s32_8 = offset + (-1);
      if (offset == 1)
      {
        GT_LOAD_FN(Vcall_0038ce50_1, GT_LOAD_P(Vtable_0038ce50_ptr, node_ptr->ptr_0)->ptr_c)(node_ptr);
        goto label_2;
      }
      result = object->u32_45dc;
    }
    else
    {
      result = object->u32_45dc;
    }
  }
  FUN_0038acac(result, object->u32_45e0, frame.slot_29);
  if (object->u32_45dc != 0)
  {
    FUN_00331254(object->u32_45dc);
  }
  GT_STORE_P(object->ptr_45d4 , (void *) gen_tbl_004bb368);
  FUN_000ee078(((void *) object) + 0x45c4);
  GT_STORE_P(object->ptr_45b4 , (void *) gen_tbl_004bff08);
  item_ptr = (void *) GT_LOAD_P(void, object->voidptr_45c0);
  if (item_ptr != 0)
  {
    GT_LOAD_FN(Vcall_0038ce50_2, GT_LOAD_P(Vtable_0038ce50_ptr, item_ptr->ptr_0)->ptr_0)(item_ptr, object->u32_45bc);
    object->u32_45c0 = 0;
    object->u32_45bc = 0;
  }
  GT_STORE_P(object->ptr_45a4 , (void *) gen_tbl_004bfbf8);
  GT_STORE_P(object->ptr_45b4 , (void *) gen_tbl_004bb518);
  item_ptr = (void *) GT_LOAD_P(void, object->voidptr_45b0);
  if (item_ptr != 0)
  {
    GT_LOAD_FN(Vcall_0038ce50_2, GT_LOAD_P(Vtable_0038ce50_ptr, item_ptr->ptr_0)->ptr_0)(item_ptr, object->u32_45ac);
    object->u32_45b0 = 0;
    object->u32_45ac = 0;
  }
  GT_STORE_P(object->ptr_45a4 , (void *) gen_tbl_004bb518);
  GT_STORE_P(object->ptr_4594 , (void *) gen_tbl_004c0250);
  GT_STORE_P(object->ptr_4598 , (void *) gen_tbl_004c0264);
  node_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b14_00_004bb654, object->ptr_45a0);
  GT_STORE_P(object->ptr_458c , (void *) gen_tbl_004c0200);
  if ((node_ptr != 0) && ((offset = node_ptr->s32_4, node_ptr->s32_4 = offset + (-1), offset == 1)))
  {
    GT_LOAD_FN(Vcall_0038ce50_1, GT_LOAD_P(Vtable_0038ce50_ptr, node_ptr->ptr_0)->ptr_8)(node_ptr);
    offset = node_ptr->s32_8;
    node_ptr->s32_8 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(Vcall_0038ce50_1, GT_LOAD_P(Vtable_0038ce50_ptr, node_ptr->ptr_0)->ptr_c)(node_ptr);
    }
  }
  GT_STORE_P(object->ptr_458c , (void *) gen_tbl_004bb518);
  GT_STORE_P(object->ptr_4598 , (void *) gen_tbl_004bb560);
  GT_STORE_P(object->ptr_4594 , (void *) gen_tbl_004bb548);
  item_ptr = (void *) GT_LOAD_P(void, object->voidptr_4588);
  if (item_ptr == 0)
  {
    node_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b14_00_004bb654, object->ptr_4578);
  }
  else
  {
    GT_LOAD_FN(Vcall_0038ce50_2, GT_LOAD_P(Vtable_0038ce50_ptr, item_ptr->ptr_0)->ptr_0)(item_ptr, object->u32_4584);
    object->u32_4588 = 0;
    object->u32_4584 = 0;
    node_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b14_00_004bb654, object->ptr_4578);
  }
  GT_STORE_P(object->ptr_455c , (void *) gen_tbl_004bd8e0);
  if (node_ptr == 0)
  {
    label_3:
    result = object->u32_4564;

  }
  else
  {
    offset = node_ptr->s32_4;
    node_ptr->s32_4 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(Vcall_0038ce50_1, GT_LOAD_P(Vtable_0038ce50_ptr, node_ptr->ptr_0)->ptr_8)(node_ptr);
      offset = node_ptr->s32_8;
      node_ptr->s32_8 = offset + (-1);
      if (offset == 1)
      {
        GT_LOAD_FN(Vcall_0038ce50_1, GT_LOAD_P(Vtable_0038ce50_ptr, node_ptr->ptr_0)->ptr_c)(node_ptr);
        goto label_3;
      }
      result = object->u32_4564;
    }
    else
    {
      result = object->u32_4564;
    }
  }
  FUN_0038a5d8(result, object->u32_4568, &frame.slot_2a);
  if (object->u32_4564 != 0)
  {
    FUN_00331254(object->u32_45dc);
  }
  GT_STORE_P(object->ptr_455c , (void *) gen_tbl_004bb518);
  GT_STORE_P(object->ptr_4558 , (void *) gen_tbl_004bb500);
  GT_STORE_P(object->ptr_4554 , (void *) gen_tbl_004bb4d0);
  GT_STORE_P(object->ptr_4538 , (void *) gen_tbl_004bd950);
  GT_STORE_P(object->ptr_4540 , (void *) gen_tbl_004bd98c);
  FUN_0038a594(object->u32_4544, object->u32_4548, &frame.slot_2b);
  if (object->u32_4544 != 0)
  {
    FUN_00331254(object->u32_45dc);
  }
  GT_STORE_P(object->ptr_4540 , (void *) gen_tbl_004bb578);
  GT_STORE_P(object->ptr_4538 , (void *) gen_tbl_004bb518);
  GT_STORE_P(object->ptr_4534 , (void *) gen_tbl_004bb4a0);
  GT_STORE_P(object->ptr_4524 , (void *) gen_tbl_004d30f8);
  FUN_0038a4d0(object->u32_4528, object->u32_452c, &frame.slot_2c);
  if (object->u32_4528 != 0)
  {
    FUN_00331254(object->u32_45dc);
  }
  GT_STORE_P(object->ptr_4524 , (void *) gen_tbl_004d3118);
  FUN_0010b10c(((void *) object) + 0x4518);
  node_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b14_00_004bb654, object->ptr_4514);
  if (node_ptr == 0)
  {
    label_4:
    node_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b14_00_004bb654, object->ptr_450c);

  }
  else
  {
    offset = node_ptr->s32_4;
    node_ptr->s32_4 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(Vcall_0038ce50_1, GT_LOAD_P(Vtable_0038ce50_ptr, node_ptr->ptr_0)->ptr_8)(node_ptr);
      offset = node_ptr->s32_8;
      node_ptr->s32_8 = offset + (-1);
      if (offset == 1)
      {
        GT_LOAD_FN(Vcall_0038ce50_1, GT_LOAD_P(Vtable_0038ce50_ptr, node_ptr->ptr_0)->ptr_c)(node_ptr);
        goto label_4;
      }
      node_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b14_00_004bb654, object->ptr_450c);
    }
    else
    {
      node_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b14_00_004bb654, object->ptr_450c);
    }
  }
  if (node_ptr == 0)
  {
    label_5:
    result = object->u32_44fc;

  }
  else
  {
    offset = node_ptr->s32_4;
    node_ptr->s32_4 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(Vcall_0038ce50_1, GT_LOAD_P(Vtable_0038ce50_ptr, node_ptr->ptr_0)->ptr_8)(node_ptr);
      offset = node_ptr->s32_8;
      node_ptr->s32_8 = offset + (-1);
      if (offset == 1)
      {
        GT_LOAD_FN(Vcall_0038ce50_1, GT_LOAD_P(Vtable_0038ce50_ptr, node_ptr->ptr_0)->ptr_c)(node_ptr);
        goto label_5;
      }
      result = object->u32_44fc;
    }
    else
    {
      result = object->u32_44fc;
    }
  }
  FUN_0038be44(result, object->u32_4500, &frame.slot_2d);
  if (object->u32_44fc == 0)
  {
    node_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b14_00_004bb654, object->ptr_44f8);
  }
  else
  {
    FUN_00331254(object->u32_45dc);
    node_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b14_00_004bb654, object->ptr_44f8);
  }
  if (node_ptr == 0)
  {
    label_6:
    node_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b14_00_004bb654, object->ptr_44f0);

  }
  else
  {
    offset = node_ptr->s32_4;
    node_ptr->s32_4 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(Vcall_0038ce50_1, GT_LOAD_P(Vtable_0038ce50_ptr, node_ptr->ptr_0)->ptr_8)(node_ptr);
      offset = node_ptr->s32_8;
      node_ptr->s32_8 = offset + (-1);
      if (offset == 1)
      {
        GT_LOAD_FN(Vcall_0038ce50_1, GT_LOAD_P(Vtable_0038ce50_ptr, node_ptr->ptr_0)->ptr_c)(node_ptr);
        goto label_6;
      }
      node_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b14_00_004bb654, object->ptr_44f0);
    }
    else
    {
      node_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b14_00_004bb654, object->ptr_44f0);
    }
  }
  if (node_ptr == 0)
  {
    node_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b14_00_004bb654, object->ptr_44e8);
  }
  else
  {
    offset = node_ptr->s32_4;
    node_ptr->s32_4 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(Vcall_0038ce50_1, GT_LOAD_P(Vtable_0038ce50_ptr, node_ptr->ptr_0)->ptr_8)(node_ptr);
      offset = node_ptr->s32_8;
      node_ptr->s32_8 = offset + (-1);
      if (offset == 1)
      {
        GT_LOAD_FN(Vcall_0038ce50_1, GT_LOAD_P(Vtable_0038ce50_ptr, node_ptr->ptr_0)->ptr_c)(node_ptr);
        node_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b14_00_004bb654, object->ptr_44e8);
      }
      else
      {
        node_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b14_00_004bb654, object->ptr_44e8);
      }
    }
    else
    {
      node_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b14_00_004bb654, object->ptr_44e8);
    }
  }
  if (node_ptr == 0)
  {
    node_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b14_00_004bb654, object->ptr_44e0);
  }
  else
  {
    offset = node_ptr->s32_4;
    node_ptr->s32_4 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(Vcall_0038ce50_1, GT_LOAD_P(Vtable_0038ce50_ptr, node_ptr->ptr_0)->ptr_8)(node_ptr);
      offset = node_ptr->s32_8;
      node_ptr->s32_8 = offset + (-1);
      if (offset == 1)
      {
        GT_LOAD_FN(Vcall_0038ce50_1, GT_LOAD_P(Vtable_0038ce50_ptr, node_ptr->ptr_0)->ptr_c)(node_ptr);
        node_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b14_00_004bb654, object->ptr_44e0);
      }
      else
      {
        node_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b14_00_004bb654, object->ptr_44e0);
      }
    }
    else
    {
      node_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b14_00_004bb654, object->ptr_44e0);
    }
  }
  if (node_ptr == 0)
  {
    node_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b14_00_004bb654, object->ptr_44d8);
  }
  else
  {
    offset = node_ptr->s32_4;
    node_ptr->s32_4 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(Vcall_0038ce50_1, GT_LOAD_P(Vtable_0038ce50_ptr, node_ptr->ptr_0)->ptr_8)(node_ptr);
      offset = node_ptr->s32_8;
      node_ptr->s32_8 = offset + (-1);
      if (offset == 1)
      {
        GT_LOAD_FN(Vcall_0038ce50_1, GT_LOAD_P(Vtable_0038ce50_ptr, node_ptr->ptr_0)->ptr_c)(node_ptr);
        node_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b14_00_004bb654, object->ptr_44d8);
      }
      else
      {
        node_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b14_00_004bb654, object->ptr_44d8);
      }
    }
    else
    {
      node_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b14_00_004bb654, object->ptr_44d8);
    }
  }
  if (node_ptr == 0)
  {
    label_7:
    node_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b14_00_004bb654, object->ptr_44d0);

  }
  else
  {
    offset = node_ptr->s32_4;
    node_ptr->s32_4 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(Vcall_0038ce50_1, GT_LOAD_P(Vtable_0038ce50_ptr, node_ptr->ptr_0)->ptr_8)(node_ptr);
      offset = node_ptr->s32_8;
      node_ptr->s32_8 = offset + (-1);
      if (offset == 1)
      {
        GT_LOAD_FN(Vcall_0038ce50_1, GT_LOAD_P(Vtable_0038ce50_ptr, node_ptr->ptr_0)->ptr_c)(node_ptr);
        goto label_7;
      }
      node_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b14_00_004bb654, object->ptr_44d0);
    }
    else
    {
      node_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b14_00_004bb654, object->ptr_44d0);
    }
  }
  if (node_ptr == 0)
  {
    node_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b14_00_004bb654, object->ptr_44c8);
  }
  else
  {
    offset = node_ptr->s32_4;
    node_ptr->s32_4 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(Vcall_0038ce50_1, GT_LOAD_P(Vtable_0038ce50_ptr, node_ptr->ptr_0)->ptr_8)(node_ptr);
      offset = node_ptr->s32_8;
      node_ptr->s32_8 = offset + (-1);
      if (offset == 1)
      {
        GT_LOAD_FN(Vcall_0038ce50_1, GT_LOAD_P(Vtable_0038ce50_ptr, node_ptr->ptr_0)->ptr_c)(node_ptr);
        node_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b14_00_004bb654, object->ptr_44c8);
      }
      else
      {
        node_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b14_00_004bb654, object->ptr_44c8);
      }
    }
    else
    {
      node_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b14_00_004bb654, object->ptr_44c8);
    }
  }
  if (node_ptr == 0)
  {
    label_8:
    node_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b14_00_004bb654, object->ptr_44c0);

  }
  else
  {
    offset = node_ptr->s32_4;
    node_ptr->s32_4 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(Vcall_0038ce50_1, GT_LOAD_P(Vtable_0038ce50_ptr, node_ptr->ptr_0)->ptr_8)(node_ptr);
      offset = node_ptr->s32_8;
      node_ptr->s32_8 = offset + (-1);
      if (offset == 1)
      {
        GT_LOAD_FN(Vcall_0038ce50_1, GT_LOAD_P(Vtable_0038ce50_ptr, node_ptr->ptr_0)->ptr_c)(node_ptr);
        goto label_8;
      }
      node_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b14_00_004bb654, object->ptr_44c0);
    }
    else
    {
      node_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b14_00_004bb654, object->ptr_44c0);
    }
  }
  if (node_ptr == 0)
  {
    node_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b14_00_004bb654, object->ptr_44b8);
  }
  else
  {
    offset = node_ptr->s32_4;
    node_ptr->s32_4 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(Vcall_0038ce50_1, GT_LOAD_P(Vtable_0038ce50_ptr, node_ptr->ptr_0)->ptr_8)(node_ptr);
      offset = node_ptr->s32_8;
      node_ptr->s32_8 = offset + (-1);
      if (offset == 1)
      {
        GT_LOAD_FN(Vcall_0038ce50_1, GT_LOAD_P(Vtable_0038ce50_ptr, node_ptr->ptr_0)->ptr_c)(node_ptr);
        node_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b14_00_004bb654, object->ptr_44b8);
      }
      else
      {
        node_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b14_00_004bb654, object->ptr_44b8);
      }
    }
    else
    {
      node_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b14_00_004bb654, object->ptr_44b8);
    }
  }
  aux_ptr = ((void *) object) + 0x44a0;
  if (node_ptr == 0)
  {
    label_9:
    node_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b14_00_004bb654, object->ptr_44b0);

  }
  else
  {
    offset = node_ptr->s32_4;
    node_ptr->s32_4 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(Vcall_0038ce50_1, GT_LOAD_P(Vtable_0038ce50_ptr, node_ptr->ptr_0)->ptr_8)(node_ptr);
      offset = node_ptr->s32_8;
      node_ptr->s32_8 = offset + (-1);
      if (offset == 1)
      {
        GT_LOAD_FN(Vcall_0038ce50_1, GT_LOAD_P(Vtable_0038ce50_ptr, node_ptr->ptr_0)->ptr_c)(node_ptr);
        goto label_9;
      }
      node_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b14_00_004bb654, object->ptr_44b0);
    }
    else
    {
      node_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b14_00_004bb654, object->ptr_44b0);
    }
  }
  if (node_ptr == 0)
  {
    label_10:
    offset = *aux_ptr;

  }
  else
  {
    offset = node_ptr->s32_4;
    node_ptr->s32_4 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(Vcall_0038ce50_1, GT_LOAD_P(Vtable_0038ce50_ptr, node_ptr->ptr_0)->ptr_8)(node_ptr);
      offset = node_ptr->s32_8;
      node_ptr->s32_8 = offset + (-1);
      if (offset == 1)
      {
        GT_LOAD_FN(Vcall_0038ce50_1, GT_LOAD_P(Vtable_0038ce50_ptr, node_ptr->ptr_0)->ptr_c)(node_ptr);
        goto label_10;
      }
      offset = *aux_ptr;
    }
    else
    {
      offset = *aux_ptr;
    }
  }
  FUN_0038be44(offset, object->u32_44a4, &frame.slot_2e);
  if ((*aux_ptr) == 0)
  {
    node_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b14_00_004bb654, object->ptr_449c);
  }
  else
  {
    FUN_00331254(object->u32_45dc);
    node_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b14_00_004bb654, object->ptr_449c);
  }
  if (node_ptr == 0)
  {
    label_11:
    node_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b14_00_004bb654, object->ptr_4494);

  }
  else
  {
    offset = node_ptr->s32_4;
    node_ptr->s32_4 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(Vcall_0038ce50_1, GT_LOAD_P(Vtable_0038ce50_ptr, node_ptr->ptr_0)->ptr_8)(node_ptr);
      offset = node_ptr->s32_8;
      node_ptr->s32_8 = offset + (-1);
      if (offset == 1)
      {
        GT_LOAD_FN(Vcall_0038ce50_1, GT_LOAD_P(Vtable_0038ce50_ptr, node_ptr->ptr_0)->ptr_c)(node_ptr);
        goto label_11;
      }
      node_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b14_00_004bb654, object->ptr_4494);
    }
    else
    {
      node_ptr = (void *) GT_LOAD_P(VtableObject_p2r9g_b14_00_004bb654, object->ptr_4494);
    }
  }
  if (node_ptr != 0)
  {
    offset = node_ptr->s32_4;
    node_ptr->s32_4 = offset + (-1);
    if (offset != 1)
    {
      result = object->u32_427c;
      goto label_12;
    }
    GT_LOAD_FN(Vcall_0038ce50_1, GT_LOAD_P(Vtable_0038ce50_ptr, node_ptr->ptr_0)->ptr_8)(node_ptr);
    offset = node_ptr->s32_8;
    node_ptr->s32_8 = offset + (-1);
    if (offset != 1)
    {
      result = object->u32_427c;
      goto label_12;
    }
    GT_LOAD_FN(Vcall_0038ce50_1, GT_LOAD_P(Vtable_0038ce50_ptr, node_ptr->ptr_0)->ptr_c)(node_ptr);
  }
  result = object->u32_427c;
  label_12:
  FUN_0038a584(result, object->u32_4280, &frame.slot_2f);

  if (object->u32_427c == 0)
  {
    result = object->u32_4270;
  }
  else
  {
    FUN_00331254(object->u32_45dc);
    result = object->u32_4270;
  }
  FUN_0038a584(result, object->u32_4274, &frame.slot_30);
  if (object->u32_4270 != 0)
  {
    FUN_00331254(object->u32_45dc);
  }
  FUN_00062398((VtableObject_p2r9g_b14_00_004bb654 *) (object_bytes + 16412));
  item_ptr = (VtableObject_p2r9g_b14_00_004bb654 *) (object_bytes + 16396);
  if (((void *) object) != ((u32 *) ((__INTPTR_TYPE__) 0xffffc014)))
  {
    while (cursor = (void *) item_ptr, item_ptr = (VtableObject_p2r9g_b14_00_004bb654 *) (((u8 *) cursor) + (-8)), ((void *) cursor) != ((VtableObject_p2r9g_b14_00_004bb654 *) (object_bytes + 16364)))
    {
      object_ptr = (VtableObject_p2r9g_b14_00_004bb654 *) ((__INTPTR_TYPE__) cursor[-1]);
      if (object_ptr != 0)
      {
        GT_LOAD_FN(Vcall_0038ce50_2, GT_LOAD_P(Vtable_0038ce50_ptr, object_ptr->ptr_0)->ptr_0)(object_ptr, item_ptr->u32_0);
        cursor[-1] = 0;
        item_ptr->u32_0 = 0;
      }
    }

  }
  item_ptr = (void *) GT_LOAD_P(void, object->voidptr_3fe8);
  if (item_ptr != 0)
  {
    GT_LOAD_FN(Vcall_0038ce50_2, GT_LOAD_P(Vtable_0038ce50_ptr, item_ptr->ptr_0)->ptr_0)(item_ptr, object->u32_3fe4);
    object->u32_3fe8 = 0;
    object->u32_3fe4 = 0;
  }
  item_ptr = (void *) GT_LOAD_P(void, object->voidptr_3fe0);
  if (item_ptr != 0)
  {
    GT_LOAD_FN(Vcall_0038ce50_2, GT_LOAD_P(Vtable_0038ce50_ptr, item_ptr->ptr_0)->ptr_0)(item_ptr, object->u32_3fdc);
    object->u32_3fe0 = 0;
    object->u32_3fdc = 0;
  }
  FUN_0008fcc0((VtableObject_p2r9g_b14_00_004bb654 *) (object_bytes + 16272));
  FUN_00090028((VtableObject_p2r9g_b14_00_004bb654 *) (object_bytes + 16264));
  item_ptr = (void *) GT_LOAD_P(void, object->voidptr_3f84);
  if (item_ptr != 0)
  {
    GT_LOAD_FN(Vcall_0038ce50_2, GT_LOAD_P(Vtable_0038ce50_ptr, item_ptr->ptr_0)->ptr_0)(item_ptr, object->u32_3f80);
    object->u32_3f84 = 0;
    object->u32_3f80 = 0;
  }
  FUN_00061ee4((VtableObject_p2r9g_b14_00_004bb654 *) (object_bytes + 16216));
  item_ptr = (void *) GT_LOAD_P(void, object->voidptr_604);
  if (item_ptr != 0)
  {
    GT_LOAD_FN(Vcall_0038ce50_2, GT_LOAD_P(Vtable_0038ce50_ptr, item_ptr->ptr_0)->ptr_0)(item_ptr, object->u32_600);
    object->u32_604 = 0;
    object->u32_600 = 0;
  }
  item_ptr = (VtableObject_p2r9g_b14_00_004bb654 *) (object_bytes + 832);
  FUN_00114998((VtableObject_p2r9g_b14_00_004bb654 *) (object_bytes + 1484));
  FUN_0031e540(item_ptr);
  if (((void *) object) != ((u32 *) ((__INTPTR_TYPE__) 0xffffff28)))
  {
    while (word = ((void *) item_ptr) != ((VtableObject_p2r9g_b14_00_004bb654 *) (object_bytes + 216)), item_ptr = (VtableObject_p2r9g_b14_00_004bb654 *) (((u8 *) item_ptr) + (-616)), word)
    {
      GT_LOAD_FN(Vcall_0038ce50_2, GT_LOAD_P(Vtable_0038ce50_ptr, item_ptr->ptr_0)->ptr_0)(item_ptr, 0);
    }

  }
  FUN_0031eaf0((VtableObject_p2r9g_b14_00_004bb654 *) (object_bytes + 160));
  GT_STORE_P(object->ptr_64 , (void *) gen_tbl_004bb428);
  FUN_002cbfc4(object);
  FUN_00360654(object);
  return 0;
}
