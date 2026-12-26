/* GT PSP EBOOT 0x004656cc - leaf helper */
#include "g2m_b17.h"
u64 gen_g2m_b17_004656cc(u32 value, Arg2Object_cd63f9 *object2, Arg2Object_cd63f9 *object3, u32 value4, void *value5, u32 value6)
{
  Frame_004656cc frame;
  u8 *aux_ptr;
  s32 state;
  u32 *temp_ptr;
  frame.slot_5c = object3->u32_0;
  GenStoreLE(&frame.slot_54, 4, 4, (u64) object2->u32_4);
  GenStoreLE(&frame.slot_54, 0, 4, (u64) object2->u32_0);
  frame.slot_58 = object3->u32_4;
  GT_STORE_P(frame.slot_68 , (void *) gen_arru8_005734a4);
  FUN_00471840(&frame.slot_68, 0x20);
  frame.slot_54 = fn_str_xx0123456789abcdefabcdef_004644a4(value, &frame.slot_54, &frame.slot_5c, value4, value5, &frame.slot_68);
  aux_ptr = (void *) GT_LOAD_P(u8, frame.slot_68);
  frame.slot_40 = frame.slot_54;
  frame.slot_6c = FUN_00358230();
  FUN_0035dcdc(aux_ptr, value6, value5, &frame.slot_6c);
  temp_ptr = (void *) (GT_LOAD_P(u8, frame.slot_68) + (-0xc));
  frame.slot_64 = frame.slot_54;
  if (temp_ptr != gen_arru32_00573498)
  {
    state = FUN_0035c804(GT_LOAD_P(u8, frame.slot_68) + (-4), 0xffffffff);
    if (state < 1)
    {
      thunk_FUN_fc43_00360654(temp_ptr, frame.slot_70);
    }
  }
  return frame.slot_64;
}
