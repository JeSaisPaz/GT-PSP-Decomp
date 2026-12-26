/* GT PSP EBOOT 0x0017b6a4 - leaf helper */
#include "p2r9g_b05_00.h"
void p2r9g_p2r9g_b05_00_0017b6a4(Arg0Object_e0ac16 *value, Arg1Object_682b06 *object2)
{
  Frame_0017b6a4 frame;
  u8 *aux_ptr;
  LocalView_p2r9g_b05_00_0017b6a4_tmp *object_ptr;
  void *temp_ptr;
  void *call_ptr;
  u32 offset;
  u32 *data_ptr;
  u32 *work_ptr;
  u32 result;
  s32 state;
  FUN_003304e0(gen_arru8_004f0100);
  if (GT_LOAD_P(void, value->voidptr_1e4) == (&value->s32_1e4))
  {
    GT_STORE_P(frame.slot_34 , (void *) gen_arru8_00570fdc);
  }
  else
  {
    FUN_422e_00384f44(&frame.slot_34, (void *) (((u8 *) GT_LOAD_P(void, value->voidptr_1e4)) + 8));
  }
  if ((*((s32 *) (((u8 *) GT_LOAD_P(void, object2->voidptr_0)) + (-0xc)))) == 0)
  {
    GT_STORE_P(frame.slot_38 , (void *) gen_arru8_00570fdc);
    result = value->u32_1e4;
    object_ptr = (void *) FUN_00257c20(0xc, 4);
    if (((__UINTPTR_TYPE__) (&object_ptr->ptr_8)) != 0)
    {
      FUN_00384f44(&object_ptr->ptr_8, &frame.slot_38);
    }
    FUN_8cdc_00358078(object_ptr, result);
    work_ptr = (void *) (((u8 *) GT_LOAD_P(LocalView_p2r9g_b05_00_0017b6a4_tmp, frame.slot_38)) + (-0xc));
    if (work_ptr == gen_arru32_00570fd0)
    {
      object_ptr = (void *) GT_LOAD_P(void, value->voidptr_1e4);
    }
    else
    {
      if (gt_gen_xadd_0035c804(((u8 *) GT_LOAD_P(LocalView_p2r9g_b05_00_0017b6a4_tmp, frame.slot_38)) + (-4), 0xffffffff) < 1)
      {
        FUN_0038142c(work_ptr, &frame.slot_3e);
        object_ptr = (void *) GT_LOAD_P(void, value->voidptr_1e4);
      }
      else
      {
        object_ptr = (void *) GT_LOAD_P(void, value->voidptr_1e4);
      }
    }
  }
  else
  {
    FUN_56fb_00381eb8(&frame.slot_3c, object2->s32_0, &frame.slot_3d);
    result = value->u32_1e4;
    object_ptr = (void *) FUN_00257c20(0xc, 4);
    if (((__UINTPTR_TYPE__) (&object_ptr->ptr_8)) != 0)
    {
      FUN_00384f44(&object_ptr->ptr_8, &frame.slot_3c);
    }
    FUN_8cdc_00358078(object_ptr, result);
    if (((void *) (((LocalView_p2r9g_b05_00_0017b6a4_tmp *) ((void *) GT_LOAD_P(LocalView_p2r9g_b05_00_0017b6a4_tmp, frame.slot_3c) + (-0xc))))) == gen_arru8_00570fd0)
    {
      object_ptr = (void *) GT_LOAD_P(void, value->voidptr_1e4);
    }
    else
    {
      if (gt_gen_xadd_0035c804(((LocalView_p2r9g_b05_00_0017b6a4_tmp *) ((void *) GT_LOAD_P(LocalView_p2r9g_b05_00_0017b6a4_tmp, frame.slot_3c) + (-4))), 0xffffffff) < 1)
      {
        FUN_0038142c(((LocalView_p2r9g_b05_00_0017b6a4_tmp *) ((void *) GT_LOAD_P(LocalView_p2r9g_b05_00_0017b6a4_tmp, frame.slot_3c) + (-0xc))), &frame.slot_3f);
        object_ptr = (void *) GT_LOAD_P(void, value->voidptr_1e4);
      }
      else
      {
        object_ptr = (void *) GT_LOAD_P(void, value->voidptr_1e4);
      }
    }
  }
  aux_ptr = (void *) GT_LOAD_P(u8, frame.slot_34);
  work_ptr = (void *) (GT_LOAD_P(u8, frame.slot_34) + (-0xc));
  offset = *((u32 *) (GT_LOAD_P(u8, object_ptr->ptr_8) + (-0xc)));
  frame.slot_30 = offset;
  call_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (GT_LOAD_P(u8, frame.slot_34) + (-0xc))));
  GT_STORE_P(((GT_PTR32(void) *) frame.slot_2c)[0], (void *) call_ptr);
  data_ptr = (void *) frame.slot_2c;
  if (offset <= ((u32) ((__UINTPTR_TYPE__) call_ptr)))
  {
    data_ptr = &frame.slot_30;
  }
  temp_ptr = (void *) FUN_00332170(GT_LOAD_P(u8, object_ptr->ptr_8), GT_LOAD_P(u8, frame.slot_34), *data_ptr);
  object_ptr = (LocalView_p2r9g_b05_00_0017b6a4_tmp *) ((__INTPTR_TYPE__) (offset - ((s32) ((__INTPTR_TYPE__) call_ptr))));
  if (temp_ptr != 0)
  {
    object_ptr = temp_ptr;
  }
  if ((work_ptr != gen_arru32_00570fd0) && ((state = FUN_9ed2_0035c804(aux_ptr + (-4), 0xffffffff), state < 1)))
  {
    FUN_0038142c(work_ptr, &frame.slot_40);
  }
  FUN_0033057c(gen_arru8_004f0100);
  if (object_ptr != 0)
  {
    FUN_0017a2e0(value);
  }
  return;
}
