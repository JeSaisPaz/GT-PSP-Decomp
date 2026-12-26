/* GT PSP EBOOT 0x00210b14 - leaf helper */
#include "p2r8_b08_00.h"
u32 fn_str_mmanager_00210b14(Arg0Object_1cad73 *value)
{
  Frame_00210b14 frame;
  s32 *aux_ptr;
  LocalView_p2r8_b08_00_00210b14_obj1 *object_ptr;
  void *temp_ptr;
  s32 state;
  u32 *call_ptr;
  void *data_ptr;
  Vtable_00210b14_ptr2 *item_ptr;
  u8 *work_ptr;
  FUN_001c5c34(&frame.slot_c4);
  data_ptr = GT_LOAD_P(void, frame.slot_c4);
  if (GT_LOAD_P(void, frame.slot_c4) == 0)
  {
    FUN_00257b7c(gen_str_004a5a60);
  }
  object_ptr = FUN_001c0fd4(data_ptr);
  value->u8_10c = 0;
  work_ptr = ((void *) value) + 0xac;
  do
  {
    FUN_00324c44(((void *) value) + 0xd8);
    if (value->s32_108 != 0)
    {
      GT_LOAD_FN(Vcall_00210b14_1, GT_LOAD_P(Vtable_00210b14_ptr2, object_ptr->ptr_0)->ptr_12c)(object_ptr);
      FUN_001b0108(&frame.slot_c0);
      FUN_c166_0033367c(frame.slot_bc, 0x80, gen_str_004a5b18, ((void *) value) + 0x10d, ((void *) value) + 0x18d, ((void *) value) + 0x18d);
      temp_ptr = GT_LOAD_P(void, frame.slot_c4);
      if (GT_LOAD_P(void, frame.slot_c4) == 0)
      {
        FUN_00257b7c(gen_str_004a5a60);
      }
      FUN_00381eb8(&frame.slot_c8, frame.slot_bc, frame.slot_cf);
      temp_ptr = fn_str_mproject_001c5f24(temp_ptr, &frame.slot_c0, &frame.slot_c8, 1);
      call_ptr = (void *) (GT_LOAD_P(u8, frame.slot_c8) + (-0xc));
      if (GenNeedsDestroy(GT_LOAD_P(u8, frame.slot_c8), gen_arru32_00570fd0))
      {
        FUN_0038142c(call_ptr, &frame.slot_d0);
      }
      aux_ptr = (void *) GT_LOAD_P(LocalView_p2r8_b08_00_00210b14_obj1, frame.slot_c0);
      if (temp_ptr == 0)
      {
        item_ptr = GT_LOAD_P(Vtable_00210b14_ptr2, object_ptr->ptr_0);
      }
      else
      {
        if (GT_LOAD_P(LocalView_p2r8_b08_00_00210b14_obj1, frame.slot_c0) == 0)
        {
          FUN_00257b7c(gen_str_004a5b24);
          temp_ptr = 0;
        }
        item_ptr = (void *) GT_LOAD_P(Vtable_00210b14_ptr2, GT_LOAD_P(LocalView_p2r8_b08_00_00210b14_obj1, frame.slot_c0)->ptr_0);
        GT_LOAD_FN(Vcall_00210b14_2, item_ptr->ptr_158)(aux_ptr, object_ptr);
        FUN_00177c08(object_ptr);
        aux_ptr = (void *) GT_LOAD_P(LocalView_p2r8_b08_00_00210b14_obj1, frame.slot_c0);
        if (GT_LOAD_P(LocalView_p2r8_b08_00_00210b14_obj1, frame.slot_c0) == 0)
        {
          FUN_00257b7c(gen_str_004a5b24);
          temp_ptr = 0;
        }
        else
        {
          item_ptr = (void *) GT_LOAD_P(Vtable_00210b14_ptr2, GT_LOAD_P(LocalView_p2r8_b08_00_00210b14_obj1, frame.slot_c0)->ptr_0);
        }
        GT_LOAD_FN(Vcall_00210b14_2, item_ptr->ptr_15c)(aux_ptr, object_ptr);
        temp_ptr = GT_LOAD_P(void, frame.slot_c4);
        if (GT_LOAD_P(void, frame.slot_c4) == 0)
        {
          FUN_00257b7c(gen_str_004a5a60);
        }
        fn_str_mproject_001c1a28(temp_ptr, &frame.slot_c0, 1);
        thunk_FUN_d970_00257ab8(&frame.slot_cc, gen_arrs32_004f2ed8);
        FUN_00257ad8(&frame.slot_c0, frame.slot_cc);
        FUN_002579ec(&frame.slot_cc);
        item_ptr = GT_LOAD_P(Vtable_00210b14_ptr2, object_ptr->ptr_0);
      }
      GT_LOAD_FN(Vcall_00210b14_1, GT_LOAD_P(Vtable_00210b14_ptr2, *((GT_PTR32(void) *) (void *) (object_ptr)))->ptr_130)(object_ptr);
      FUN_002579ec(&frame.slot_c0);
    }
    FUN_00330888(work_ptr);
    value->u32_108 = 0;
    FUN_00330ca0(work_ptr);
    FUN_00330b24(work_ptr);
  }
  while (value->u8_10c == '\0');
  return FUN_002579ec(&frame.slot_c4);
}
