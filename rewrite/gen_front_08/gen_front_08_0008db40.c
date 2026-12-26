/* GT PSP EBOOT 0x0008db40 - leaf helper */
#include "gen_front_08.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void gen_front_08_0008db40(GenObj_front_08_arg0_c1210d *object)
{
  u32 offset;
  u32 word;
  if (object->f_11 == '\x01')
  {
    if (((s8) object->f_10) == '\0')
    {
      word = object->f_4;
      offset = (((word / 5) * 2) + 0x7f) & 0xffffff80;
      object->f_4 = offset;
      gen_callee_23c947_0008da74(((void *) object) + 0x14, object->f_0 + offset, (word / 5) * 3);
      object->f_10_u8 = 1;
      object->f_11_u8 = 0;
    }
  }
  else
    if (((s8) object->f_10) == '\x01')
  {
    object->f_4 = object->f_4 << 1;
    gen_callee_23c947_0008da74(((void *) object) + 0x14, 0, 0);
    object->f_11_u8 = 0;
    object->f_10_u8 = 0;
  }
  return;
}
