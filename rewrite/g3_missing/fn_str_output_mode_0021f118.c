/* GT PSP EBOOT 0x0021f118 - leaf helper */
#include "g3_missing.h"
void fn_str_output_mode_0021f118(s32 *object, u32 value2, s32 value3, Arg3Object_d4a8b9 *object4)
{
  Frame_0021f118 frame;
  LocalView_g3_missing_0021f118_ptr *object_ptr;
  u32 result;
  s32 state;
  void *aux_ptr;
  u32 *temp_ptr;
  u32 *call_ptr;
  LocalView_g3_missing_0021f118_ptr4 *item_ptr;
  u32 *data_ptr;
  void *work_ptr;
  (void) value2;
  if (0 < value3)
  {
    temp_ptr = (void *) frame.slot_c0;
    call_ptr = (void *) frame.slot_c0;
    do
    {
      *call_ptr = 0;
      object_ptr = (LocalView_g3_missing_0021f118_ptr *) (((u8 *) temp_ptr) + 4);
      aux_ptr = (void *) ((__INTPTR_TYPE__) 3);
      do
      {
        aux_ptr = ((u8 *) aux_ptr) + (-1);
        object_ptr->u32_0 = 0;
        object_ptr->u32_4 = 0;
        object_ptr->u32_8 = 0;
        object_ptr->u32_c = 0;
        object_ptr = ((void *) object_ptr) + 0x10;
      }
      while (aux_ptr != ((void *) ((__INTPTR_TYPE__) (-1))));
      temp_ptr = (u32 *) (((u8 *) temp_ptr) + 68);
      call_ptr = (u32 *) (((u8 *) call_ptr) + 68);
    }
    while (temp_ptr != frame.slot_38);
    aux_ptr = (void *) FUN_002b82b8(gen_str_004a6c44);
    if ((aux_ptr != 0) && ((aux_ptr = (void *) FUN_002b8608(aux_ptr, frame.slot_c0), aux_ptr != 0)))
    {
      item_ptr = (void *) GT_LOAD_P(LocalView_g3_missing_0021f118_ptr4, object4->ptr_0);
      if (item_ptr == 0)
      {
        FUN_00257b7c(gen_str_004a6a48);
        aux_ptr = GT_LOAD_P(void, gen_ptr_00000000);
      }
      else
      {
        aux_ptr = (void *) GT_LOAD_P(void, item_ptr->voidptr_0);
      }
      aux_ptr = (void *) ((__INTPTR_TYPE__) GT_LOAD_FN(Vcall_0021f118_1, GT_LOAD_P(Vtable_0021f118_ptr4, item_ptr->ptr_0)->ptr_3c)(item_ptr));
      FUN_00294c1c(&frame.slot_c4, 5);
      work_ptr = (void *) GT_LOAD_P(void, ((GT_PTR32(void) *) frame.slot_c0)[((s32) ((__INTPTR_TYPE__) aux_ptr)) * 0x11]);
      data_ptr = (void *) GT_LOAD_P(void, GT_LOAD_P(LocalView_g3_missing_NestedView_0021f118_1, frame.slot_c4)->voidptr_14);
      FUN_00281b1c(&frame.slot_c8, ((u32) ((__UINTPTR_TYPE__) work_ptr)) & 0x3ff);
      if (data_ptr != (&frame.slot_c8))
      {
        FUN_00257ad8(data_ptr, frame.slot_c8);
      }
      FUN_002579ec(&frame.slot_c8);
      data_ptr = (void *) (((u8 *) GT_LOAD_P(void, GT_LOAD_P(LocalView_g3_missing_NestedView_0021f118_1, frame.slot_c4)->voidptr_14)) + 4);
      FUN_00281b1c(&frame.slot_cc, (((u32) ((__UINTPTR_TYPE__) work_ptr)) & 0xffff) >> 10);
      if (data_ptr != (&frame.slot_cc))
      {
        FUN_00257ad8(data_ptr, frame.slot_cc);
      }
      FUN_002579ec(&frame.slot_cc);
      data_ptr = (void *) (((u8 *) GT_LOAD_P(void, GT_LOAD_P(LocalView_g3_missing_NestedView_0021f118_1, frame.slot_c4)->voidptr_14)) + 8);
      result = FUN_fix2ef134_0031c968(gen_arru32_004f24c4, ((u32 *) frame.slot_c0)[(((s32) ((__INTPTR_TYPE__) aux_ptr)) * 0x11) + 1]);
      FUN_d690_00381eb8(&frame.slot_d4, result, frame.slot_df);
      FUN_002692d4(&frame.slot_d0, &frame.slot_d4);
      if (data_ptr != (&frame.slot_d0))
      {
        FUN_00257ad8(data_ptr, frame.slot_d0);
      }
      FUN_002579ec(&frame.slot_d0);
      if (GenNeedsDestroy(GT_LOAD_P(u8, frame.slot_d4), gen_arru8_00570fd0))
      {
        FUN_0038142c(GT_LOAD_P(u8, frame.slot_d4) + (-0xc), &frame.slot_e0);
      }
      data_ptr = (void *) (((u8 *) GT_LOAD_P(void, GT_LOAD_P(LocalView_g3_missing_NestedView_0021f118_1, frame.slot_c4)->voidptr_14)) + 0xc);
      FUN_6c6e_fix9c1d11_00281b1c(&frame.slot_d8, ((u32 *) frame.slot_c0)[(((s32) ((__INTPTR_TYPE__) aux_ptr)) * 0x11) + 2]);
      if (data_ptr != (&frame.slot_d8))
      {
        FUN_00257ad8(data_ptr, frame.slot_d8);
      }
      FUN_002579ec(&frame.slot_d8);
      data_ptr = (void *) (((u8 *) GT_LOAD_P(void, GT_LOAD_P(LocalView_g3_missing_NestedView_0021f118_1, frame.slot_c4)->voidptr_14)) + 0x10);
      FUN_6c6e_fix3b9b91_00283eec(gt_fpu_from_bits(((u32 *) frame.slot_c0)[(((s32) ((__INTPTR_TYPE__) aux_ptr)) * 0x11) + 4]), &frame.slot_dc);
      if (data_ptr != (&frame.slot_dc))
      {
        FUN_00257ad8(data_ptr, frame.slot_dc);
      }
      FUN_002579ec(&frame.slot_dc);
      if (((void *) object) != (&frame.slot_c4))
      {
        FUN_b3b3_00257ad8(object, GT_LOAD_P(LocalView_g3_missing_NestedView_0021f118_1, frame.slot_c4));
      }
      FUN_002579ec(&frame.slot_c4);
    }
  }
  return;
}
