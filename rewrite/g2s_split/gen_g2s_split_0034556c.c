/* GT PSP EBOOT 0x0034556c - leaf helper */
#include "g2s_split.h"
void gen_g2s_split_0034556c(void)
{
  s32 word;
  s32 value;
  LocalView_g2s_split_0034556c_ptr *object_ptr;
  s32 offset;
  if (gen_u8_00565598 == '\0')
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
    gen_u8_00565598 = '\x01';
  }
  return;
}
