/* GT PSP EBOOT 0x00352e20 - leaf helper */
#include "p2r9g_b13_00.h"
s32 p2r9g_p2r9g_b13_00_00352e20(Arg0Object_94ad75 *value, u32 value2)
{
  s32 result;
  switch (value2)
  {
    case 0:
      return value->s32_d00;

    case 1:
      return value->s32_d04;

    case 2:
      return value->s32_d08;

    case 3:
      return value->s32_d0c;

    case 4:
      result = FUN_00352c34(value);
      return result;

    case 5:
      result = FUN_00352c94(value);
      return result;

    case 6:
      return (s32) ((__INTPTR_TYPE__) (((void *) value) + 0x700));

    case 7:
      result = FUN_00352f34(value);
      return result;

    case 8:
      result = FUN_00352cf4(value);
      return result;

    case 9:
      result = FUN_00352a88(value);
      return result;

    case 10:
      result = FUN_00352d4c(value);
      return result;

    case 0xb:
      result = FUN_00352dc0(value);
      return result;

    case 0xc:
      result = FUN_00352b10(value);
      return result;

    default:
      return 0;

    case 0xf:
      return (s32) ((__INTPTR_TYPE__) (((void *) value) + 0x8c0));

  }

}
/* gt-local-literal: compiler-generated switch jump table */
