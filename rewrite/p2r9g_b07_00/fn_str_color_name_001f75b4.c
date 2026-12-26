/* GT PSP EBOOT 0x001f75b4 - leaf helper */
#include "p2r9g_b07_00.h"
void fn_str_color_name_001f75b4(Arg0Object_ac3235 *value, Arg1Object_47e3c3 *object2)
{
  Frame_001f75b4 frame;
  u32 offset;
  void *aux_ptr;
  u32 *temp_ptr;
  void *call_ptr;
  u32 *data_ptr;
  void *cursor;
  u32 result;
  u8 *scan_ptr;
  s32 state;
  s32 delta;
  state = value->s32_8;
  GT_STORE_P(frame.slot_40 , (void *) value);
  if (state < 1)
  {
    FUN_00384f44(&frame.slot_b4, ((void *) value) + 4);
    FUN_b23f_00381eb8(&frame.slot_b8, gen_str_004a46a0, &frame.slot_bd);
    scan_ptr = (void *) GT_LOAD_P(u8, frame.slot_b4);
    aux_ptr = GT_LOAD_P(void, *((GT_PTR32(void) *) (GT_LOAD_P(u8, frame.slot_b4) + (-0xc))));
    frame.slot_b0 = (u32) ((__UINTPTR_TYPE__) aux_ptr);
    offset = *((u32 *) (GT_LOAD_P(u8, frame.slot_b8) + (-0xc)));
    frame.slot_ac = offset;
    temp_ptr = &frame.slot_ac;
    if (((u32) ((__UINTPTR_TYPE__) aux_ptr)) <= offset)
    {
      temp_ptr = &frame.slot_b0;
    }
    cursor = gt_ptr_from_u32((u32) FUN_1a73_00332170(GT_LOAD_P(u8, frame.slot_b4), GT_LOAD_P(u8, frame.slot_b8), *temp_ptr));
    call_ptr = ((u8 *) aux_ptr) - offset;
    if (cursor != 0)
    {
      call_ptr = cursor;
    }
    if ((GT_LOAD_P(u8, frame.slot_b8) + (-0xc)) != gen_arru8_00570fd0)
    {
      state = FUN_0035c804(GT_LOAD_P(u8, frame.slot_b8) + (-4), 0xffffffff);
      if (state < 1)
      {
        FUN_0038142c(GT_LOAD_P(u8, frame.slot_b8) + (-0xc), &frame.slot_be);
        scan_ptr = (void *) GT_LOAD_P(u8, frame.slot_b4);
      }
      else
      {
        scan_ptr = (void *) GT_LOAD_P(u8, frame.slot_b4);
      }
    }
    if (((scan_ptr + (-0xc)) != gen_arru8_00570fd0) && ((cursor = (void *) FUN_f2d4_0035c804(scan_ptr + (-4), 0xffffffff), ((s32) ((__INTPTR_TYPE__) cursor)) < 1)))
    {
      FUN_0038142c(scan_ptr + (-0xc), &frame.slot_bf);
    }
    if (call_ptr == 0)
    {
      GT_STORE_P(frame.slot_a8 , (void *) gen_arru8_00570fdc);
      FUN_6c6e_00183a74(object2, &frame.slot_a8);
      state = FUN_1250_00183a74(object2, &frame.slot_a8);
      if (state == 0x102)
      {
        result = GT_LOAD_P(Arg0Object_ac3235, frame.slot_40)->u32_c;
        FUN_001f7374(frame.slot_9c, &frame.slot_a8);
        FUN_5d39_001f7570(result, frame.slot_9c);
        FUN_001f5b74(frame.slot_9c);
      }
      FUN_8cdc_0018282c(object2, 1);
      data_ptr = (void *) (GT_LOAD_P(u8, frame.slot_a8) + (-0xc));
      if (GenNeedsDestroy(GT_LOAD_P(u8, frame.slot_a8), gen_arru32_00570fd0))
      {
        FUN_0038142c(data_ptr, &frame.slot_c0);
      }
    }
  }
  else
  {
    delta = state * 0x20;
    GT_STORE_P(frame.slot_a8 , 0);
    cursor = 0;
    GT_STORE_P(frame.slot_a4 , 0);
    GT_STORE_P(frame.slot_a0 , 0);
    GT_STORE_P(frame.slot_a8 , (void *) fn_str_pdi_ablock_edc6_00331840(0x10, delta));
    GT_STORE_P(frame.slot_a0 , (void *) (GT_LOAD_P(u8, frame.slot_a8) + delta));
    frame.slot_50 = 0xffffffff;
    frame.slot_60 = 0x3f800000;
    frame.slot_54 = 0x3f800000;
    frame.slot_58 = 0x3f800000;
    frame.slot_5c = 0x3f800000;
    GT_STORE_P(frame.slot_a4 , (void *) GT_LOAD_P(u8, frame.slot_a8));
    FUN_994a_003e2028(GT_LOAD_P(u8, frame.slot_a8), state, &frame.slot_60, frame.slot_ba);
    GT_STORE_P(frame.slot_a4 , (void *) (GT_LOAD_P(u8, frame.slot_a8) + delta));
    do
    {
      GT_STORE_P(frame.slot_70 , gt_ptr_from_u32(gt_u32_from_ptr(GT_LOAD_P(u8, frame.slot_a8)) + (u32) (((s32) ((__INTPTR_TYPE__) cursor)) * 0x20)));
      frame.slot_74 = 0xffffffff;
      GT_STORE_P(frame.slot_7c , (void *) gen_tbl_004ca190);
      GT_STORE_P(frame.slot_78 , (void *) gen_arru8_00570fdc);
      cursor = cursor + 1;
      GT_LOAD_FN(Vcall_001f75b4_1, GT_LOAD_P(Vtable_001f75b4_object2, object2->ptr_0)->ptr_8)(object2, &frame.slot_7c, 0, gt_ptr_from_u32(*((u32 *) (((void *) object2) + 0x0))));
      GT_STORE_P(frame.slot_7c , (void *) gen_tbl_004c9990);
      data_ptr = (void *) (GT_LOAD_P(u8, frame.slot_78) + (-0xc));
      if (data_ptr != gen_arru32_00570fd0)
      {
        delta = FUN_0035c804(GT_LOAD_P(u8, frame.slot_78) + (-4), 0xffffffff);
        if (delta < 1)
        {
          FUN_0038142c(data_ptr, &frame.slot_bb);
        }
      }
    }
    while (((u32) state) != ((u32) ((__UINTPTR_TYPE__) cursor)));
    result = GT_LOAD_P(Arg0Object_ac3235, frame.slot_40)->u32_c;
    FUN_6c6e_001f6398(frame.slot_8c, &frame.slot_a8);
    FUN_5d39_001f7570(result, frame.slot_8c);
    FUN_001f5b74(frame.slot_8c);
    FUN_b23f_003e1888(GT_LOAD_P(u8, frame.slot_a8), GT_LOAD_P(u8, frame.slot_a4), &frame.slot_bc);
    if (GT_LOAD_P(u8, frame.slot_a8) != 0)
    {
      FUN_00331254((s32) ((__INTPTR_TYPE__) GT_LOAD_P(u8, frame.slot_a8)));
    }
  }
  return;
}
