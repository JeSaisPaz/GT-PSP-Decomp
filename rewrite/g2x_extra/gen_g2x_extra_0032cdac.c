/* GT PSP EBOOT 0x0032cdac - leaf helper */
#include "g2x_extra.h"
void gen_g2x_extra_0032cdac(Arg0Object_639898 *value, u32 value2, Arg2Object_06fa9e *object3, u32 value4, void *value5)
{
  u64 result;
  switch (value2)
  {
    default:
      goto label_1;

    case 1:
      if (value->u8_7 != '\0')
    {
      if (value->s32_963c < 0)
      {
        FUN_ca7c_0032be44(value, object3, 0, 0);
        return;
      }
      FUN_d5b3_0032be44(value, object3, 8, ((void *) value) + 0x9638);
      value->u8_9648 = 0;
    }
      break;

    case 4:
      FUN_0032b70c(value, 4);
      value->u8_8 = 1;
      break;

    case 7:
      value->u32_a8 = 0;
      value->u32_ac = 0;
      value->u32_a8 = object3->u32_0;
      value->u8_ac = object3->u8_4;
      value->u8_ad = object3->u8_5;
      goto label_1;

    case 8:
      if ((-1) < value->s32_963c)
    {
      result = sceKernelGetSystemTimeWide_0032a05c();
      value->u8_9648 = 1;
      value->u64_9640 = result;
      goto label_1;
    }
      goto label_2;

    case 9:
      label_2:
    FUN_0032b70c(value, 8);

      value->u8_8 = 1;
      break;

    case 10:
      FUN_0032b70c(value, 10);
      value->u8_8 = 1;

  }

  return;
  label_1:
  FUN_f777_0032ca6c(value, value2, object3, value4, value5);

  return;
}
/* gt-local-literal: compiler-generated switch jump table */
