/* GT PSP EBOOT 0x002ebb40 - leaf helper */
#include "p2_b11_00.h"
void gen_p2_b11_00_002ebb40(u32 value, u32 value2)
{
  u32 result;
  (void) value;
  switch (value2)
  {
    case 0:
      FUN_0038043c(1, 0);
      FUN_003804d0(0, 0);
      return;

    case 1:
      result = 0;
      break;

    case 2:
      result = 1;
      break;

    case 3:
      result = 2;
      break;

    case 4:
      result = 3;
      break;

    case 5:
      result = 4;
      break;

    case 6:
      result = 5;
      break;

    case 7:
      result = 6;
      break;

    case 8:
      result = 7;
      break;

    case 9:
      result = 8;
      break;

    default:
      goto label_1;

  }

  FUN_00380564(result);
  FUN_0038043c(1, 1);
  FUN_003804d0(gen_data_0053df70, gen_data_0053df74);
  FUN_003805e8(gen_data_0053df78, gen_data_0053df7c);
  label_1:
  return;

}
