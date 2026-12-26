/* GT PSP EBOOT 0x003455c8 - leaf helper */
#include "g2x_extra.h"
void gen_g2x_extra_003455c8(u32 *object)
{
  s32 word;
  s32 value;
  LocalView_g2x_extra_003455c8_ptr *object_ptr;
  s32 offset;
  *object = gen_data_0056559c;
  if (gen_data_00565598 == '\0')
  {
    object_ptr = (void *) gen_arrs32_0049150c;
    offset = 0;
    do
    {
      word = object_ptr->s32_0;
      value = object_ptr->s32_4;
      offset = offset + 1;
      *((s32 *) (((u8 *) gen_arrs32_0056552c) + (word * 8))) = object_ptr->s32_8;
      object_ptr = ((void *) object_ptr) + 0xc;
      ((u32 *) gen_arru8_00565528)[word * 2] = value;
    }
    while (offset != 0xe);
    gen_data_00565598 = '\x01';
  }
  return;
}
