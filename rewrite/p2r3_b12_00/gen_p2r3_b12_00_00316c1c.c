/* GT PSP EBOOT 0x00316c1c - leaf helper */
#include "p2r3_b12_00.h"
u32 gen_p2r3_b12_00_00316c1c(Arg0Object_a27283 *object)
{
  u8 word;
  u32 value;
  u32 data_word;
  u32 field_value;
  u8 *aux_ptr;
  word = GT_LOAD_P(LocalView_p2r3_b12_00_NestedView_00316c1c_1, object->ptr_0)->u8_0;
  data_word = (u32) word;
  aux_ptr = ((u8 *) GT_LOAD_P(LocalView_p2r3_b12_00_NestedView_00316c1c_1, object->ptr_0)) + 1;   /* addiu a3,v1,1 */
  if ((word & 0x80) != 0)
  {
    value = 0x3f;
    field_value = data_word;
    if ((word & 0x40) != 0)
    {
      value = 0xffffffc0;
      do
      {
        data_word = data_word << 1;
        field_value = (field_value << 6) | ((*aux_ptr) & 0x3f);
        aux_ptr = aux_ptr + 1;
        value = value << 5;
      }
      while ((data_word & 0x40) != 0);
      value = ~value;
    }
    data_word = field_value & value;
  }
  GT_STORE_P(object->ptr_0 , (void *) aux_ptr);
  return data_word;
}
