/* GT PSP EBOOT 0x001256dc - leaf helper */
#include "p2r3_b04_00.h"
u32 gen_p2r3_b04_00_001256dc(Arg0Object_1db263 *value)
{
  LocalView_p2r3_b04_00_001256dc_tmp *aux_ptr;
  u32 word;
  u32 data_word;
  u32 field_value;
  u32 raw_word;
  u32 bits;
  u32 code_word;
  LocalView_p2r3_b04_00_001256dc_tmp *result;
  result = (LocalView_p2r3_b04_00_001256dc_tmp *) FUN_e041_001237b4(value->u32_8);
  bits = result->u32_ac;
  field_value = 4;
  code_word = 8;
  if ((bits & 0x2000) == 0)
  {
    field_value = 0;
  }
  if ((bits & 0x100) == 0)
  {
    code_word = 0;
  }
  raw_word = 0x10;
  if ((bits & 0x200) == 0)
  {
    raw_word = 0;
  }
  word = 0x20;
  if ((bits & 0x400) == 0)
  {
    word = 0;
  }
  result = (LocalView_p2r3_b04_00_001256dc_tmp *) FUN_e041_001237b4(value->u32_8);
  data_word = 0;
  if (!((0.0f) < (result->f32_a4)))
  {
    data_word = 2;
  }
  return ((((data_word | word) | raw_word) | code_word) | ((bits & 0x7fff) >> 0xe)) | field_value;
}
