/* GT PSP EBOOT 0x001c0738 - leaf helper */
#include "b07_proj_r2_00.h"
void gen_b07_proj_r2_00_001c0738(u32 value, Arg1Object_dcc0bc *object2, u32 value3_word)
{
  u8 value3 = (u8) value3_word;
  Frame_001c0738 frame;
  u32 word;
  u32 result;
  u32 data_word;
  LocalView_b07_proj_r2_00_001c0738_ptr *object_ptr;
  LocalView_b07_proj_r2_00_001c0738_ptr *item_ptr;
  u32 *aux_ptr;
  (void) value;
  result = 0x80;
  if (value3 == '\0')
  {
    result = 0;
  }
  FUN_003543d0(1, result, 0x80);
  FUN_00354388(0x8000, 0x8000, 0x8023);
  frame.slot_50 = object2->f32_0;
  frame.slot_4c = object2->f32_4;
  frame.slot_44 = GenAddF(frame.slot_4c, object2->f32_c);
  frame.slot_48 = GenAddF(frame.slot_50, object2->f32_8);
  object_ptr = (void *) gen_arru32_00488c30;
  item_ptr = (void *) frame.slot_40;
  do
  {
    result = object_ptr->u32_4;
    word = object_ptr->u32_8;
    data_word = object_ptr->u32_c;
    item_ptr->u32_0 = object_ptr->u32_0;
    object_ptr = ((void *) object_ptr) + 0x10;
    aux_ptr = ((void *) item_ptr) + 0x10;
    item_ptr->u32_4 = result;
    item_ptr->u32_8 = word;
    item_ptr->u32_c = data_word;
    item_ptr = (void *) aux_ptr;
  }
  while (((void *) object_ptr) != gen_arru32_00488c50);
  *aux_ptr = gen_data_00488c50;
  FUN_00355838();
  FUN_0034f898(6, frame.slot_40, 2, &frame.slot_50);
  return;
}
