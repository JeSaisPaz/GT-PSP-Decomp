/* GT PSP EBOOT 0x00275aec - leaf helper */
#include "p2r9g_b09_00.h"
void *fn_str_hiterator_00275aec(void *value, Arg1Object_7dc822 *object2, u32 value3)
{
  (void) value3;
  Frame_00275aec frame;
  LocalView_p2r9g_b09_00_00275aec_ptr *object_ptr;
  LocalView_p2r9g_b09_00_00275aec_tmp *item_ptr;
  LocalView_p2r9g_b09_00_00275aec_ptr2 *node_ptr;
  u32 *aux_ptr;
  s32 offset;
  FnPtr_00275aec_ptr4 word;
  Vtable_00275aec_tmp *record_ptr;
  item_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00275aec_3, GT_LOAD_P(Vtable_00275aec_object2, object2->ptr_0)->ptr_78)(object2));
  if (item_ptr == 0)
  {
    item_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00275aec_3, GT_LOAD_P(Vtable_00275aec_object2, object2->ptr_0)->ptr_90)(object2));
    if (item_ptr == 0)
    {
      FUN_00272aa0(value);
    }
    else
    {
      FUN_0027d3f4(&frame.slot_44);
      GT_LOAD_FN(Vcall_00275aec_4, GT_LOAD_P(Vtable_00275aec_object2, object2->ptr_0)->ptr_a8)(&frame.slot_40, object2);
      while (1)
      {
        item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b09_00_00275aec_ptr2, frame.slot_40);
        if (GT_LOAD_P(LocalView_p2r9g_b09_00_00275aec_ptr2, frame.slot_40) == 0)
        {
          FUN_00257b7c(gen_str_004ace90);
          node_ptr = 0;
        }
        else
        {
          node_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b09_00_00275aec_ptr2, frame.slot_40)->voidptr_14);
        }
        offset = GT_LOAD_FN(Vcall_00275aec_5, GT_LOAD_P(Vtable_00275aec_ptr2, node_ptr->ptr_0)->ptr_8)(node_ptr);
        if (offset == 0)
          break;
        GT_LOAD_FN(Vcall_00275aec_1, GT_LOAD_P(Vtable_00275aec_obj1, ((LocalView_p2r9g_b09_00_00275aec_obj1 *) GT_LOAD_P(void, item_ptr->voidptr_14))->ptr_0)->ptr_c)(((LocalView_p2r9g_b09_00_00275aec_obj1 *) GT_LOAD_P(void, item_ptr->voidptr_14)), &frame.slot_44);
        if (GT_LOAD_P(LocalView_p2r9g_b09_00_00275aec_ptr2, frame.slot_40) == 0)
        {
          FUN_00257b7c(gen_str_004ace90);
          node_ptr = 0;
        }
        else
        {
          node_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b09_00_00275aec_ptr2, frame.slot_40)->voidptr_14);
        }
        thunk_FUN_1a9a_00257a78(frame.slot_3c, ((void *) node_ptr) + 4);
        node_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b09_00_00275aec_ptr2, frame.slot_44);
        if (GT_LOAD_P(LocalView_p2r9g_b09_00_00275aec_ptr2, frame.slot_44) == 0)
        {
          FUN_00257b7c(gen_arru8_004acf20);
          item_ptr = 0;
        }
        else
        {
          record_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b09_00_00275aec_ptr2, frame.slot_44)->voidptr_0);
        }
        object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b09_00_00275aec_tmp, frame.slot_3c[0]);
        word = (FnPtr_00275aec_ptr4) ((__INTPTR_TYPE__) GT_LOAD_FN(FnPtr_00275aec_ptr4, record_ptr->ptr_a0));
        if (GT_LOAD_P(LocalView_p2r9g_b09_00_00275aec_tmp, frame.slot_3c[0]) == 0)
        {
          FUN_00257b7c(gen_str_004ace38);
        }
        GT_LOAD_FN(Vcall_00275aec_2, GT_LOAD_P(Vtable_00275aec_ptr, object_ptr->ptr_0)->ptr_84)(frame.slot_4c, object_ptr, 0);
        object_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b09_00_00275aec_tmp, frame.slot_3c[0]);
        if (GT_LOAD_P(LocalView_p2r9g_b09_00_00275aec_tmp, frame.slot_3c[0]) == 0)
        {
          FUN_00257b7c(gen_str_004ace38);
          item_ptr = 0;
        }
        else
        {
          item_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_p2r9g_b09_00_00275aec_tmp, frame.slot_3c[0])->voidptr_0);
        }
        GT_LOAD_FN(Vcall_00275aec_2, GT_LOAD_P(Vtable_00275aec_tmp, *((GT_PTR32(void) *) (void *) (object_ptr)))->ptr_84)(frame.slot_50, object_ptr, 1);
        (*word)(node_ptr, frame.slot_4c, frame.slot_50);
        FUN_002579ec(frame.slot_50);
        FUN_002579ec(frame.slot_4c);
        FUN_002579ec(frame.slot_3c);
      }

      thunk_FUN_b3b3_00272abc(value, &frame.slot_44);
      FUN_002579ec(&frame.slot_40);
      FUN_002579ec(&frame.slot_44);
    }
  }
  else
  {
    item_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_00275aec_3, GT_LOAD_P(Vtable_00275aec_object2, object2->ptr_0)->ptr_7c)(object2));
    FUN_00294c1c(&frame.slot_44, item_ptr);
    if (item_ptr != 0)
    {
      offset = 0;
      do
      {
        aux_ptr = (void *) ((__INTPTR_TYPE__) (((u32) ((u32 *) GT_LOAD_P(LocalView_p2r9g_b09_00_00275aec_ptr2, frame.slot_44))[5]) + ((offset * 4))));
        GT_LOAD_FN(Vcall_00275aec_2, GT_LOAD_P(Vtable_00275aec_object2, object2->ptr_0)->ptr_84)(&frame.slot_48, object2, offset);
        offset = offset + 1;
        if (aux_ptr != (&frame.slot_48))
        {
          FUN_00257ad8(aux_ptr, frame.slot_48);
        }
        FUN_002579ec(&frame.slot_48);
      }
      while (((u32) ((__UINTPTR_TYPE__) item_ptr)) != ((u32) offset));
    }
    thunk_FUN_b3b3_00272abc(value, &frame.slot_44);
    FUN_002579ec(&frame.slot_44);
  }
  return value;
}
