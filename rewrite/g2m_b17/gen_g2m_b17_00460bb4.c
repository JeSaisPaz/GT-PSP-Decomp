/* GT PSP EBOOT 0x00460bb4 - leaf helper */
#include "g2m_b17.h"
u64 gen_g2m_b17_00460bb4(u32 value, Arg1Object_cd63f9 *object2, Arg1Object_cd63f9 *object3, s8 value4, u32 value5, void *value6, u32 value7)
{
  Frame_00460bb4 frame;
  u8 *aux_ptr;
  s32 state;
  u32 *temp_ptr;
  GenStoreLE(&frame.slot_44, 4, 4, (u64) object2->u32_4);
  GenStoreLE(&frame.slot_44, 0, 4, (u64) object2->u32_0);
  frame.slot_4c = object3->u32_0;
  frame.slot_48 = object3->u32_4;
  GT_STORE_P(frame.slot_58 , (void *) gen_arru8_005734a4);
  if (value4 == '\0')
  {
    frame.slot_44 = FUN_0045dc54(value, &frame.slot_44, &frame.slot_4c, value5, value6, &frame.slot_58);
  }
  else
  {
    frame.slot_44 = FUN_0045f7bc(value, &frame.slot_44, &frame.slot_4c, value5, value6, &frame.slot_58);
  }
  aux_ptr = (void *) GT_LOAD_P(u8, frame.slot_58);
  frame.slot_30 = frame.slot_44;
  frame.slot_5c = FUN_00358230();
  FUN_0035da80(aux_ptr, value7, value6, &frame.slot_5c);
  temp_ptr = (void *) (GT_LOAD_P(u8, frame.slot_58) + (-0xc));
  frame.slot_54 = frame.slot_44;
  if (temp_ptr != gen_arru32_00573498)
  {
    state = FUN_0035c804(GT_LOAD_P(u8, frame.slot_58) + (-4), 0xffffffff);
    if (state < 1)
    {
      thunk_FUN_fc43_00360654(temp_ptr, frame.slot_60);
    }
  }
  return frame.slot_54;
}
