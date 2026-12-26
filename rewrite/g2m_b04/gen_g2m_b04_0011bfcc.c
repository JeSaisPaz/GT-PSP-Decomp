/* GT PSP EBOOT 0x0011bfcc - leaf helper */
#include "g2m_b04.h"
u32 gen_g2m_b04_0011bfcc(Arg0Object_b92b5f *value)
{
  switch (value->u32_1fc)
  {
    case 0:
      return 0;

    case 1:

    case 0x1e:

    case 0x21:
      return 3;

    default:
      return 2;

    case 0x1a:

    case 0x1c:

    case 0x1d:

    case 0x1f:

    case 0x20:
      return 1;

  }

}
/* gt-local-literal: compiler-generated switch jump table */
