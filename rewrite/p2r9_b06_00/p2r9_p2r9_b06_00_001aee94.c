/* GT PSP EBOOT 0x001aee94 - leaf helper */
#include "p2r9_b06_00.h"
void p2r9_p2r9_b06_00_001aee94(Arg0Object_b70f73 *value, u32 value2)
{
  Frame_001aee94 frame;
  s32 state;
  u8 *cursor;
  u32 *aux_ptr;
  u32 offset;
  u32 delta;
  u32 *temp_ptr;
  s32 status;
  u32 result;
  u64 call_result;
  s32 mode;
  FUN_00384f44(&frame.slot_58, ((void *) value) + 4);
  FUN_00381eb8(&frame.slot_5c, gen_str_004a15c0, &frame.slot_5d);
  cursor = GT_LOAD_P(u8, frame.slot_58);
  delta = *((u32 *) (GT_LOAD_P(u8, frame.slot_58) + (-0xc)));
  frame.slot_54 = delta;
  offset = *((u32 *) (GT_LOAD_P(u8, frame.slot_5c) + (-0xc)));
  frame.slot_50 = offset;
  temp_ptr = &frame.slot_50;
  if (delta <= offset)
  {
    temp_ptr = &frame.slot_54;
  }
  state = FUN_a961_00332170(GT_LOAD_P(u8, frame.slot_58), GT_LOAD_P(u8, frame.slot_5c), *temp_ptr);
  status = delta - offset;
  if (state != 0)
  {
    status = state;
  }
  if ((GT_LOAD_P(u8, frame.slot_5c) + (-0xc)) != gen_arru8_00570fd0)
  {
    if (gt_gen_xadd_0035c804(GT_LOAD_P(u8, frame.slot_5c) + (-4), 0xffffffff) < 1)
    {
      FUN_0038142c(GT_LOAD_P(u8, frame.slot_5c) + (-0xc), &frame.slot_5e);
      cursor = GT_LOAD_P(u8, frame.slot_58);
    }
    else
    {
      cursor = GT_LOAD_P(u8, frame.slot_58);
    }
  }
  if (((cursor + (-0xc)) != gen_arru8_00570fd0) && ((mode = FUN_9ed2_0035c804(cursor + (-4), 0xffffffff), mode < 1)))
  {
    FUN_0038142c(cursor + (-0xc), &frame.slot_5f);
  }
  if (status == 0)
  {
    GT_STORE_P(frame.slot_4c , (void *) gen_arru8_00570fdc);
    FUN_00183a74(value2, &frame.slot_4c);
    aux_ptr = (void *) frame.slot_48;
    GT_STORE_P(frame.slot_48[0], GT_LOAD_P(void, gen_ptr_004888e4));
    GT_STORE_P(frame.slot_48[1], GT_LOAD_P(void, gen_ptr_004888e8));
    GT_STORE_P(frame.slot_48[2], GT_LOAD_P(void, gen_ptr_004888ec));
    GT_STORE_P(frame.slot_48[3], GT_LOAD_P(void, gen_ptr_004888f0));
    do
    {
      cursor = FUN_dcd8_00183a74(value2, &frame.slot_4c);
      if (cursor == ((void *) ((__INTPTR_TYPE__) (-1))))
        break;
      if (cursor == ((void *) 0x7d))
      {
        aux_ptr = (void *) GT_LOAD_P(LocalView_p2r9_b06_00_NestedView_001aee94_1, value->ptr_c);
        goto label_1;
      }
      call_result = FUN_00373bf4(GT_LOAD_P(u8, frame.slot_4c));
      result = gt_fpu_bits(FUN_0036dec8((s32) call_result, (s32) (((u64) call_result) >> 0x20)));
      *aux_ptr = result;
      aux_ptr = (u32 *) (((u8 *) aux_ptr) + 4);
    }
    while (frame.slot_38 != aux_ptr);
    FUN_0018282c(value2, 1);
    aux_ptr = (void *) GT_LOAD_P(LocalView_p2r9_b06_00_NestedView_001aee94_1, value->ptr_c);
    label_1:
    *aux_ptr = ((u32 *) frame.slot_48)[0];

    GT_STORE_P(GT_LOAD_P(LocalView_p2r9_b06_00_NestedView_001aee94_1, value->ptr_c)->ptr_4 , (void *) GT_LOAD_P(void, frame.slot_48[1]));
    GT_STORE_P(GT_LOAD_P(LocalView_p2r9_b06_00_NestedView_001aee94_1, value->ptr_c)->ptr_8 , (void *) GT_LOAD_P(void, frame.slot_48[2]));
    GT_STORE_P(GT_LOAD_P(LocalView_p2r9_b06_00_NestedView_001aee94_1, value->ptr_c)->ptr_c , (void *) GT_LOAD_P(void, frame.slot_48[3]));
    aux_ptr = (void *) (GT_LOAD_P(u8, frame.slot_4c) + (-0xc));
    if (GenNeedsDestroy(GT_LOAD_P(u8, frame.slot_4c), gen_arru32_00570fd0))
    {
      FUN_0038142c(aux_ptr, &frame.slot_60);
    }
  }
  return;
}
