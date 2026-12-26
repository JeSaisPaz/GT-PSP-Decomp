/* GT PSP EBOOT 0x001f4b2c - leaf helper */
#include "p2r9g_b07_00.h"
void fn_str_mfacecolorsection_001f4b2c(Arg0Object_402260 *value, u32 value2)
{
  Frame_001f4b2c frame;
  u8 word;
  void *aux_ptr;
  void *temp_ptr;
  u8 *cursor;
  u32 offset;
  void *call_ptr;
  u32 *data_ptr;
  u32 *work_ptr;
  void *state_ptr;
  void *value_ptr;
  FUN_00384f44(&frame.slot_3c, ((void *) value) + 4);
  FUN_b23f_00381eb8(&frame.slot_44, gen_str_004a44ec, frame.slot_4a);
  state_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (GT_LOAD_P(u8, frame.slot_3c) + (-0xc))));
  frame.slot_34 = (u32) ((__UINTPTR_TYPE__) state_ptr);
  offset = *((u32 *) (GT_LOAD_P(u8, frame.slot_44) + (-0xc)));
  frame.slot_38 = offset;
  data_ptr = &frame.slot_38;
  if (((u32) ((__UINTPTR_TYPE__) state_ptr)) <= offset)
  {
    data_ptr = &frame.slot_34;
  }
  value_ptr = gt_ptr_from_u32((u32) FUN_1a73_00332170(GT_LOAD_P(u8, frame.slot_3c), GT_LOAD_P(u8, frame.slot_44), *data_ptr));
  cursor = ((u8 *) state_ptr) - offset;
  if (value_ptr != 0)
  {
    cursor = value_ptr;
  }
  if (GenNeedsDestroy(GT_LOAD_P(u8, frame.slot_44), gen_arru8_00570fd0))
  {
    FUN_0038142c(GT_LOAD_P(u8, frame.slot_44) + (-0xc), &frame.slot_4b);
  }
  word = 1;
  if (cursor != 0)
  {
    FUN_00384f44(&frame.slot_40, ((void *) value) + 4);
    FUN_b23f_00381eb8(&frame.slot_48, gen_str_004a456c, &frame.slot_4c);
    cursor = (void *) GT_LOAD_P(u8, frame.slot_40);
    state_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (GT_LOAD_P(u8, frame.slot_40) + (-0xc))));
    frame.slot_38 = (u32) ((__UINTPTR_TYPE__) state_ptr);
    offset = *((u32 *) (GT_LOAD_P(u8, frame.slot_48) + (-0xc)));
    data_ptr = &frame.slot_34;
    if (((u32) ((__UINTPTR_TYPE__) state_ptr)) <= offset)
    {
      data_ptr = &frame.slot_38;
    }
    frame.slot_34 = offset;
    temp_ptr = gt_ptr_from_u32((u32) FUN_1a73_00332170(GT_LOAD_P(u8, frame.slot_40), GT_LOAD_P(u8, frame.slot_48), *data_ptr));
    aux_ptr = ((u8 *) state_ptr) - offset;
    if (temp_ptr != 0)
    {
      aux_ptr = temp_ptr;
    }
    if ((GT_LOAD_P(u8, frame.slot_48) + (-0xc)) != gen_arru8_00570fd0)
    {
      if (gt_gen_xadd_0035c804(GT_LOAD_P(u8, frame.slot_48) + (-4), 0xffffffff) < 1)
      {
        FUN_0038142c(GT_LOAD_P(u8, frame.slot_48) + (-0xc), &frame.slot_4d);
        cursor = (void *) GT_LOAD_P(u8, frame.slot_40);
      }
      else
      {
        cursor = (void *) GT_LOAD_P(u8, frame.slot_40);
      }
    }
    word = aux_ptr == 0;
    if (((cursor + (-0xc)) != gen_arru8_00570fd0) && ((value_ptr = (void *) FUN_f2d4_0035c804(cursor + (-4), 0xffffffff), ((s32) ((__INTPTR_TYPE__) value_ptr)) < 1)))
    {
      FUN_0038142c(cursor + (-0xc), &frame.slot_4e);
    }
  }
  if (GenNeedsDestroy(GT_LOAD_P(u8, frame.slot_3c), gen_arru8_00570fd0))
  {
    FUN_0038142c(GT_LOAD_P(u8, frame.slot_3c) + (-0xc), &frame.slot_4f);
  }
  if (word)
  {
    GT_STORE_P(frame.slot_30[0] , (void *) gen_arru8_00570fdc);
    FUN_00183a74(value2, frame.slot_30);
    while (cursor = (void *) FUN_dcd8_00183a74(value2, frame.slot_30), (cursor != ((void *) ((__INTPTR_TYPE__) (-1)))) && (cursor != ((void *) ((__INTPTR_TYPE__) 0x7d))))
    {
      cursor = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_001f4b2c_1, GT_LOAD_P(Vtable_001f4b2c_obj1, ((LocalView_p2r9g_b07_00_001f4b2c_obj1 *) GT_LOAD_P(void, value->voidptr_c))->ptr_0)->ptr_8)(GT_LOAD_P(void, value->voidptr_c), value2, frame.slot_30));
      if (cursor == 0)
      {
        FUN_0018282c(value2, 0);
      }
    }

    work_ptr = (void *) (GT_LOAD_P(u8, frame.slot_30[0]) + (-0xc));
    if (GenNeedsDestroy(GT_LOAD_P(u8, frame.slot_30[0]), gen_arru32_00570fd0))
    {
      FUN_0038142c(work_ptr, &frame.slot_50);
    }
  }
  return;
}
