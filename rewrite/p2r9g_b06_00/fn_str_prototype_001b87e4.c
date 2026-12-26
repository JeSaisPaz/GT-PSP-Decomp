/* GT PSP EBOOT 0x001b87e4 - leaf helper */
#include "p2r9g_b06_00.h"
void fn_str_prototype_001b87e4(Arg0Object_9a61c1 *value, u32 value2, void *value3, Arg3Object_159ccf *object4)
{
  Frame_001b87e4 frame;
  LocalView_p2r9g_b06_00_001b87e4_tmp *object_ptr;
  void *aux_ptr;
  u32 offset;
  void *temp_ptr;
  u32 *call_ptr;
  LocalView_p2r9g_b06_00_001b87e4_ptr2 *item_ptr;
  u32 *data_ptr;
  FUN_0027b3d0(value, value2, value3, object4);
  item_ptr = (void *) GT_LOAD_P(void, object4->voidptr_0);
  if (((void *) item_ptr) == object4)
  {
    if (((GT_LOAD_P(LocalView_p2r9g_b06_00_001b87e4_ptr2, value->ptr_3c) != 0) && (GT_LOAD_P(LocalView_p2r9g_b06_00_001b87e4_ptr2, value->ptr_3c)->s32_4 != 0)) && (GT_LOAD_P(LocalView_p2r9g_b06_00_001b87e4_ptr2, value->ptr_3c) != 0))
    {
      FUN_422e_0026572c(&frame.slot_50, gen_arrs32_004f2f10);
      object_ptr = (void *) FUN_003fa7d0(value3, &frame.slot_50);
      if ((object_ptr == (value3 + 4)) || (frame.slot_50 < object_ptr->u32_10))
      {
        FUN_00259438(frame.slot_64);
        FUN_6c6e_0026572c(frame.slot_44, &frame.slot_50);
        thunk_FUN_00257a78(frame.slot_40, frame.slot_64);
        object_ptr = (void *) FUN_003fabac(value3, object_ptr, frame.slot_44);
        FUN_002579ec(frame.slot_40);
        FUN_00265d68(frame.slot_44);
        FUN_002579ec(frame.slot_64);
      }
      GT_STORE_P(frame.slot_5c , (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_001b87e4_ptr2, value->ptr_3c));
      if ((GT_LOAD_P(LocalView_p2r9g_b06_00_001b87e4_ptr2, frame.slot_5c) == 0) || (GT_LOAD_P(LocalView_p2r9g_b06_00_001b87e4_ptr2, frame.slot_5c)->s32_4 == 0))
      {
        GT_STORE_P(frame.slot_5c , 0);
      }
      thunk_FUN_00257ab8(frame.slot_58, &frame.slot_5c);
      FUN_00277544(&frame.slot_54, &frame.slot_50, frame.slot_58);
      if ((((void *) object_ptr) + 0x14) != (&frame.slot_54))
      {
        FUN_00257ad8(((void *) object_ptr) + 0x14, frame.slot_54);
      }
      FUN_002579ec(&frame.slot_54);
      FUN_002579ec(frame.slot_58);
      FUN_00265d68(&frame.slot_50);
    }
  }
  else
  {
    FUN_00381eb8(&frame.slot_68, gen_str_004a1d44, &frame.slot_6d);
    temp_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (GT_LOAD_P(u8, item_ptr->ptr_8) + (-0xc))));
    frame.slot_4c = (u32) ((__UINTPTR_TYPE__) temp_ptr);
    offset = *((u32 *) (GT_LOAD_P(u8, frame.slot_68) + (-0xc)));
    frame.slot_48 = offset;
    call_ptr = &frame.slot_48;
    if (((u32) ((__UINTPTR_TYPE__) temp_ptr)) <= offset)
    {
      call_ptr = &frame.slot_4c;
    }
    aux_ptr = gt_ptr_from_u32((u32) FUN_00332170(GT_LOAD_P(u8, item_ptr->ptr_8), GT_LOAD_P(u8, frame.slot_68), *call_ptr));
    object_ptr = (LocalView_p2r9g_b06_00_001b87e4_tmp *) (((u8 *) temp_ptr) - offset);
    if (aux_ptr != 0)
    {
      object_ptr = aux_ptr;
    }
    if (GenNeedsDestroy(GT_LOAD_P(u8, frame.slot_68), gen_arru8_00570fd0))
    {
      FUN_0038142c(GT_LOAD_P(u8, frame.slot_68) + (-0xc), &frame.slot_6e);
    }
    if (object_ptr == 0)
    {
      if (((GT_LOAD_P(LocalView_p2r9g_b06_00_001b87e4_ptr2, value->ptr_3c) != 0) && (GT_LOAD_P(LocalView_p2r9g_b06_00_001b87e4_ptr2, value->ptr_3c)->s32_4 != 0)) && (GT_LOAD_P(LocalView_p2r9g_b06_00_001b87e4_ptr2, value->ptr_3c) != 0))
      {
        object_ptr = (void *) GT_LOAD_P(void, *((GT_PTR32(void) *) (void *) object4));
        FUN_00358094(object_ptr);
        data_ptr = (void *) (((u8 *) GT_LOAD_P(void, object_ptr->voidptr_8)) + (-0xc));
        if ((data_ptr != gen_arru32_00570fd0) && ((aux_ptr = (void *) FUN_8419_0035c804((void *) (((u8 *) GT_LOAD_P(void, object_ptr->voidptr_8)) + (-4)), 0xffffffff), ((s32) ((__INTPTR_TYPE__) aux_ptr)) < 1)))
        {
          FUN_0038142c(data_ptr, &frame.slot_6f);
        }
        thunk_FUN_00331254(object_ptr, 0xc, 4);
        item_ptr = (void *) GT_LOAD_P(LocalView_p2r9g_b06_00_001b87e4_ptr2, value->ptr_3c);
        if ((item_ptr == 0) || (item_ptr->s32_4 == 0))
        {
          item_ptr = 0;
          object_ptr = 0;
        }
        else
        {
          (void) object_ptr;
        }
        GT_LOAD_FN(Vcall_001b87e4_1, GT_LOAD_P(Vtable_001b87e4_object4, *(GT_PTR32(Vtable_001b87e4_object4) *) item_ptr)->ptr_100)(item_ptr, value2, value3, object4);
        FUN_00381eb8(&frame.slot_60, gen_str_004a1d44, frame.slot_6c);
        aux_ptr = (void *) GT_LOAD_P(void, object4->voidptr_0);
        object_ptr = (void *) FUN_edc6_00257c20(0xc, 4);
        if (((__UINTPTR_TYPE__) (&object_ptr->voidptr_8)) != 0)
        {
          FUN_00384f44(&object_ptr->voidptr_8, &frame.slot_60);
        }
        FUN_00358078(object_ptr, aux_ptr);
        if (GenNeedsDestroy(GT_LOAD_P(LocalView_p2r9g_b06_00_001b87e4_tmp, frame.slot_60), gen_arru8_00570fd0))
        {
          FUN_0038142c(((LocalView_p2r9g_b06_00_001b87e4_tmp *) ((void *) GT_LOAD_P(LocalView_p2r9g_b06_00_001b87e4_tmp, frame.slot_60) + (-0xc))), &frame.slot_70);
        }
      }
    }
  }
  return;
}
