/* GT PSP EBOOT 0x001c4c70 - leaf helper */
#include "p2r8_b07_00.h"
void fn_str_mgpbdata_001c4c70(s32 value, u32 *object2, u32 *object3)
{
  Frame_001c4c70 frame;
  void *aux_ptr;
  LocalView_p2r8_b07_00_001c4c70_tmp2 *object_ptr;
  s32 state;
  s32 status;
  u32 *temp_ptr;
  u32 offset;
  u32 delta;
  s32 mode;
  s32 flag;
  mode = value + 0x48;
  FUN_003304e0(gen_arru8_004f0e98);
  aux_ptr = fn_str_undefined_00345634(gen_data_00565524);
  FUN_4a7a_0033367c(frame.slot_b8, 0x80, gen_str_004a2664, *object2, aux_ptr, *object3);
  FUN_00381eb8(&frame.slot_d0, frame.slot_b8, frame.slot_dc);
  flag = FUN_003fcdb4(mode, &frame.slot_d0);
  if (GenNeedsDestroy(GT_LOAD_P(u8, frame.slot_d0), gen_arru8_00570fd0))
  {
    FUN_0038142c(GT_LOAD_P(u8, frame.slot_d0) + (-0xc), &frame.slot_de);
  }
  if ((value + 0x4c) != flag)
    goto label_1;
  FUN_001ecaa4(&frame.slot_cc);
  flag = frame.slot_cc;
  if (frame.slot_cc == 0)
  {
    FUN_00257b7c(gen_str_004a238c);
  }
  FUN_001ecaf4(flag, frame.slot_b8);
  FUN_00381eb8(&frame.slot_d4, frame.slot_b8, &frame.slot_dd);
  flag = FUN_003fcd14(mode, &frame.slot_d4);
  if ((value + 0x4c) == flag)
  {
    label_2:
    FUN_73c9_001ecaa4(frame.slot_d8);

    FUN_00384f44(&frame.slot_c0, &frame.slot_d4);
    thunk_FUN_00257a78(frame.slot_bc, frame.slot_d8);
    object_ptr = FUN_003fd95c(mode, flag, &frame.slot_c0);
    FUN_002579ec(frame.slot_bc);
    if (GenNeedsDestroy(GT_LOAD_P(LocalView_p2r8_b07_00_001c4c70_tmp2, frame.slot_c0), gen_arru8_00570fd0))
    {
      FUN_0038142c(((LocalView_p2r8_b07_00_001c4c70_tmp2 *) ((void *) GT_LOAD_P(LocalView_p2r8_b07_00_001c4c70_tmp2, frame.slot_c0) + (-0xc))), &frame.slot_df);
    }
    FUN_002579ec(frame.slot_d8);
  }
  else
  {
    object_ptr = gt_ptr_from_u32((u32) flag);
    offset = *((u32 *) (GT_LOAD_P(u8, frame.slot_d4) + (-0xc)));
    frame.slot_c8 = offset;
    delta = *((u32 *) (GT_LOAD_P(u8, object_ptr->ptr_10) + (-0xc)));
    temp_ptr = &frame.slot_c4;
    if (offset <= delta)
    {
      temp_ptr = &frame.slot_c8;
    }
    frame.slot_c4 = delta;
    status = FUN_a961_00332170(GT_LOAD_P(u8, frame.slot_d4), GT_LOAD_P(u8, object_ptr->ptr_10), *temp_ptr);
    state = offset - delta;
    if (status != 0)
    {
      state = status;
    }
    if (state < 0)
      goto label_2;
  }
  if ((((void *) object_ptr) + 0x14) != (&frame.slot_cc))
  {
    FUN_56a5_00257ad8(((void *) object_ptr) + 0x14, frame.slot_cc);
  }
  if (GenNeedsDestroy(GT_LOAD_P(u8, frame.slot_d4), gen_arru8_00570fd0))
  {
    FUN_0038142c(GT_LOAD_P(u8, frame.slot_d4) + (-0xc), &frame.slot_e0);
  }
  FUN_4202_002579ec(&frame.slot_cc);
  label_1:
  FUN_73c9_0033057c(gen_arru8_004f0e98);

  return;
}
