/* GT PSP EBOOT 0x001b04e4 - leaf helper */
#include "p2_b06_00.h"
void fn_str_s_s_rtext_rt2_001b04e4(s32 value)
{
  Frame_001b04e4 frame;
  u32 offset;
  void *aux_ptr;
  s32 state;
  FUN_001af9dc(&frame.slot_9c, value);
  if ((*((s32 *) (GT_LOAD_P(u8, frame.slot_9c) + (-0xc)))) != 0)
  {
    offset = FUN_003f9224(&frame.slot_9c, 0x2f, 0xffffffff);
    if (offset != 0xffffffff)
    {
      if ((*((u32 *) (GT_LOAD_P(u8, frame.slot_9c) + (-0xc)))) < offset)
      {
        FUN_00356edc(gen_str_004a16e8);
      }
      FUN_0038234c(&frame.slot_9c, offset, (*((u32 *) (GT_LOAD_P(u8, frame.slot_9c) + (-0xc)))) - offset, 0);
    }
    aux_ptr = fn_str_undefined_00345634(gen_data_00565524);
    FUN_30ae_0033367c(frame.slot_98, 0x80, gen_str_004a16fc, GT_LOAD_P(u8, frame.slot_9c), aux_ptr);
    FUN_00344a74(value + 0x120, frame.slot_98, 0, 0xffffffff);
  }
  if (((GT_LOAD_P(u8, frame.slot_9c) + (-0xc)) != gen_arru8_00570fd0) && ((state = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_9c) + (-4), 0xffffffff), state < 1)))
  {
    FUN_0038142c(GT_LOAD_P(u8, frame.slot_9c) + (-0xc), frame.slot_a0);
  }
  return;
}
