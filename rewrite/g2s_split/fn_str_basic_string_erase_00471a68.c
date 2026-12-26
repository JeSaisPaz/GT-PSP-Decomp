/* GT PSP EBOOT 0x00471a68 - leaf helper */
#include "g2s_split.h"
void fn_str_basic_string_erase_00471a68(Arg0Object_9eba0d *object, u32 value2, s32 value3_word)
{
  s8 value3 = (s8) value3_word;
  u32 offset;
  offset = *((u32 *) (((u8 *) GT_LOAD_P(void, object->voidptr_0)) + (-0xc)));
  if (0x3ffffffc < value2)
  {
    FUN_00356ddc(gen_str_004b1934);
  }
  if (offset < value2)
  {
    fn_str_basic_string_erase_0047198c(object, value2 - offset, (s32) value3);
    return;
  }
  if (offset <= value2)
  {
    return;
  }
  if (offset < value2)
  {
    FUN_00356edc(gen_str_004b1908);
  }
  FUN_00470b68(object, value2, offset - value2, 0);
  return;
}
