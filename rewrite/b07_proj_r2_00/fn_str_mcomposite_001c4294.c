/* GT PSP EBOOT 0x001c4294 - leaf helper */
#include "b07_proj_r2_00.h"
void fn_str_mcomposite_001c4294(u32 value, void *object2)
{
  (void) object2;
  Frame_001c4294 frame;
  s32 state;
  u32 *aux_ptr;
  s32 status;
  thunk_FUN_cbec_00257a78(frame.slot_38, object2);
  if (GT_LOAD_P(LocalView_b07_proj_r2_00_NestedView_001c4294_1, frame.slot_38[0]) == 0)
  {
    FUN_00257b7c(gen_str_004a25fc);
    status = -0x70410000;
  }
  else
  {
    status = GT_LOAD_P(LocalView_b07_proj_r2_00_NestedView_001c4294_1, frame.slot_38[0])->s32_f4;
  }
  if (status != 0)
  {
    do
    {
      FUN_001b66cc(status, 0);
      FUN_00381eb8(&frame.slot_3c, gen_arru8_00488c2c, frame.slot_3f);
      FUN_267e_001c39f0(value, 4, status, &frame.slot_3c);
      aux_ptr = (void *) (GT_LOAD_P(u8, frame.slot_3c) + (-0xc));
      if ((aux_ptr != gen_arru32_00570fd0) && ((state = FUN_0035c804(GT_LOAD_P(u8, frame.slot_3c) + (-4), 0xffffffff), state < 1)))
      {
        FUN_0038142c(aux_ptr, &frame.slot_40);
      }
      status = FUN_6e44_00164a38(status);
    }
    while (status != 0);
  }
  FUN_002579ec(frame.slot_38);
  return;
}
