/* GT PSP EBOOT 0x0024b5c0 - leaf helper */
#include "p2r9g_b09_00.h"
u64 p2r9g_p2r9g_b09_00_0024b5c0(u32 value)
{
  Frame_0024b5c0 frame;
  u8 *aux_ptr;
  u32 *temp_ptr;
  LocalView_p2r9g_b09_00_0024b5c0_ptr3 *object_ptr;
  u32 offset;
  s16 delta;
  u32 word;
  delta = (s16) value;
  aux_ptr = frame.slot_2a + 3;
  offset = ((u32) ((__UINTPTR_TYPE__) aux_ptr)) & 3;
  *((u32 *) (aux_ptr + ((s32) (-offset)))) = ((*((u32 *) (aux_ptr + ((s32) (-offset))))) & (((u32) (0xffffffffull << ((offset + 1) * 8))))) | (gen_data_004db644 >> ((3 - offset) * 8));
  offset = ((u32) ((__UINTPTR_TYPE__) frame.slot_2a)) & 3;
  temp_ptr = (void *) (frame.slot_2a + ((s32) (-offset)));
  *temp_ptr = ((*temp_ptr) & (((u32) (0xffffffffull >> ((4 - offset) * 8))))) | (gen_data_004db644 << (offset * 8));
  frame.slot_26 = gen_u16_004db648;
  GenStoreLE(&frame.slot_2a, 0, 2, (u64) delta);
  GenStoreLE(&frame.slot_2a, 2, 2, (u64) (delta + 1));
  object_ptr = (void *) FUN_00373c14(frame.slot_2a, gen_arru8_004db570, gen_data_004db56c, 6, gen_code_0024b4a8);
  word = 0;
  if (object_ptr == 0)
  {
    if ((((0x5d < (value - 0x3131)) && (0x1c < (value - 0x3200))) && (0x1b < (value - 0x3260))) && (value != 0x327f))
    {
      word = 1;
      offset = 0;
      if ((0x2ba3 < (value - 0xac00)) && (value != 0xffe6))
        goto label_1;
    }
    word = 3;
    offset = 0;
  }
  else
  {
    offset = ((((s32) delta) - ((u32) object_ptr->u16_0)) + ((u32) object_ptr->u16_4)) & 0xffff;
  }
  label_1:
  return (((u64) word) << 32) | ((u32) ((value & 0xffff) | (offset << 0x10)));

}
