/* GT PSP EBOOT 0x0010dd88 - leaf helper */
#include "p2r9_b04_00.h"
void p2r9_p2r9_b04_00_0010dd88(void *value, Arg1Object_653e0a *object2)
{
  Frame_0010dd88 frame;
  s32 offset;
  LocalView_p2r9_b04_00_0010dd88_ptr *object_ptr;
  LocalView_p2r9_b04_00_0010dd88_ptr2 *item_ptr;
  LocalView_p2r9_b04_00_0010dd88_ptr3 *node_ptr;
  if (object2->s32_0 != 0)
  {
    return;
  }
  FUN_002b46c0(&frame.slot_20, value);
  item_ptr = GT_LOAD_P(LocalView_p2r9_b04_00_0010dd88_ptr2, frame.slot_1c);
  node_ptr = (void *) (&object2->ptr_4);
  object2->s32_0 = frame.slot_20;
  if (((void *) GT_LOAD_P(LocalView_p2r9_b04_00_0010dd88_ptr2, frame.slot_1c)) == ((void *) GT_LOAD_P(LocalView_p2r9_b04_00_0010dd88_ptr3, object2->ptr_4)))
    goto label_1;
  if (GT_LOAD_P(LocalView_p2r9_b04_00_0010dd88_ptr2, frame.slot_1c) == 0)
  {
    object_ptr = GT_LOAD_P(void, node_ptr->voidptr_0);
  }
  else
  {
    ((u32 *) GT_LOAD_P(LocalView_p2r9_b04_00_0010dd88_ptr2, frame.slot_1c))[1] = ((u32 *) GT_LOAD_P(LocalView_p2r9_b04_00_0010dd88_ptr2, frame.slot_1c))[1] + 1;
    object_ptr = GT_LOAD_P(void, node_ptr->voidptr_0);
  }
  if (object_ptr == 0)
  {
    label_2:
    GT_STORE_P(node_ptr->ptr_0 , (void *) ((void *) item_ptr));

  }
  else
  {
    offset = object_ptr->s32_4;
    object_ptr->s32_4 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(Vcall_0010dd88_1, GT_LOAD_P(Vtable_0010dd88_ptr, object_ptr->ptr_0)->ptr_8)(object_ptr);
      offset = object_ptr->s32_8;
      object_ptr->s32_8 = offset + (-1);
      if (offset == 1)
      {
        GT_LOAD_FN(Vcall_0010dd88_1, GT_LOAD_P(Vtable_0010dd88_ptr, object_ptr->ptr_0)->ptr_c)(object_ptr);
        goto label_2;
      }
      GT_STORE_P(node_ptr->ptr_0 , (void *) ((void *) item_ptr));
    }
    else
    {
      GT_STORE_P(node_ptr->ptr_0 , (void *) GT_LOAD_P(LocalView_p2r9_b04_00_0010dd88_ptr2, frame.slot_1c));
    }
  }
  item_ptr = GT_LOAD_P(LocalView_p2r9_b04_00_0010dd88_ptr2, frame.slot_1c);
  label_1:
  if ((item_ptr != 0) && ((offset = item_ptr->s32_4, item_ptr->s32_4 = offset + (-1), offset == 1)))
  {
    GT_LOAD_FN(Vcall_0010dd88_1, GT_LOAD_P(Vtable_0010dd88_ptr2, item_ptr->ptr_0)->ptr_8)(item_ptr);
    offset = item_ptr->s32_8;
    item_ptr->s32_8 = offset + (-1);
    if (offset == 1)
    {
      GT_LOAD_FN(Vcall_0010dd88_1, GT_LOAD_P(Vtable_0010dd88_ptr2, item_ptr->ptr_0)->ptr_c)(item_ptr);
    }
  }

  return;
}
