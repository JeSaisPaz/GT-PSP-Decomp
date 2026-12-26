/* GT PSP EBOOT 0x0032d41c - leaf helper */
#include "p2_b12_00.h"
void gen_p2_b12_00_0032d41c(Arg0Object_a0fd59 *value, u32 value2, void *value3, s32 value4, Arg4Object_31e67e *object5)
{
  u8 state;
  u8 status;
  switch (value2)
  {
    default:
      break;

    case 2:
      if (value->u8_6 == '\0')
    {
      if ((((value->s32_963c < 0) || (value4 != 8)) || (object5->s32_0 != value->s32_9638)) || (object5->s32_4 != value->s32_963c))
      {
        FUN_0032bbec(value, value3, 0, 0);
        return;
      }
      state = value->u8_7;
    }
    else
    {
      state = value->u8_7;
    }
      status = '\0';
      if (state != '\0')
    {
      FUN_0032be44(value, value3, 0, 0);
      status = value->u8_7;
    }
      if (status != '\0')
    {
      return;
    }
      break;

    case 3:

    case 8:

    case 10:
      FUN_0032b5d0(value, value3);
      FUN_0032d150(value, value3);
      FUN_0032d20c(value);
      return;

    case 7:
      FUN_0032ba04(value, value3);
      FUN_0032d20c(value);
      FUN_0032d328(value, value3);
      break;

    case 9:
      FUN_0032b70c(value, 8);
      return;

  }

  FUN_0032ca6c(value, value2, value3, value4, object5);
  return;
}
