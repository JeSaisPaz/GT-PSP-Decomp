/* GT PSP EBOOT 0x00358154 - leaf helper */
#include "p2_b13_00.h"
u32 fn_str_locale_s_normalize_category_00358154(u32 value)
{
  if ((value == 0) || (((value & 0x3f) != 0) && ((value & 0xffffffc0) == 0)))
  {
    return value;
  }
  switch (value)
  {
    case 0:
      return 0x3f;

    case 1:
      return 4;

    case 2:
      return 1;

    case 3:
      return 0x10;

    case 4:
      return 2;

    case 5:
      return 8;

    default:
      FUN_00356fdc(gen_str_004b1778);

  }

}
