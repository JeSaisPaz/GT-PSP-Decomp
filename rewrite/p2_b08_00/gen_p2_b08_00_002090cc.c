/* GT PSP EBOOT 0x002090cc - leaf helper */
#include "p2_b08_00.h"
void gen_p2_b08_00_002090cc(Arg1Object_b97d4c *value, Arg1Object_b97d4c *value2)
{
  u16 word;
  u16 data_word;
  u16 field_value;
  FUN_001fd3d8(value, value2);
  if (value2 != 0)
  {
    word = value2->u16_118;
    data_word = value2->u16_11a;
    field_value = value2->u16_11c;
    value->u16_11e = value2->u16_11e;
    value->u16_118 = word;
    value->u16_11a = data_word;
    value->u16_11c = field_value;
  }
  return;
}
