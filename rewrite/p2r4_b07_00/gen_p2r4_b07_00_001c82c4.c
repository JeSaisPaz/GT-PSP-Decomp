/* GT PSP EBOOT 0x001c82c4 - leaf helper */
#include "p2r4_b07_00.h"
void gen_p2r4_b07_00_001c82c4(s32 value, Arg1Object_682b06 *object2)
{
  Frame_001c82c4 frame;
  s32 state;
  u32 *aux_ptr;
  u8 *temp_ptr;
  temp_ptr = &frame.slot_30;
  FUN_003304e0(gen_arru8_004f0f40);
  if ((*((s32 *) (((u8 *) GT_LOAD_P(void, object2->voidptr_0)) + (-0xc)))) == 0)
  {
    GT_STORE_P(frame.slot_28[0] , (void *) gen_arru8_00570fdc);
    FUN_70d5_003eaf60(frame.slot_28, value + 0x14);
    aux_ptr = (void *) (GT_LOAD_P(u8, frame.slot_28[0]) + (-0xc));
    if (aux_ptr == gen_arru32_00570fd0)
      goto label_1;
    state = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_28[0]) + (-4), 0xffffffff);
    temp_ptr = &frame.slot_2f;
  }
  else
  {
    FUN_56fb_00381eb8(&frame.slot_2c, object2->s32_0, frame.slot_2e);
    FUN_650c_003815e0(value + 0x14, &frame.slot_2c);
    aux_ptr = (void *) (GT_LOAD_P(u8, frame.slot_2c) + (-0xc));
    if (aux_ptr == gen_arru32_00570fd0)
      goto label_1;
    state = FUN_9ed2_0035c804(GT_LOAD_P(u8, frame.slot_2c) + (-4), 0xffffffff);
  }
  if (state < 1)
  {
    FUN_0038142c(aux_ptr, temp_ptr);
  }
  label_1:
  FUN_73c9_0033057c(gen_arru8_004f0f40);

  return;
}
