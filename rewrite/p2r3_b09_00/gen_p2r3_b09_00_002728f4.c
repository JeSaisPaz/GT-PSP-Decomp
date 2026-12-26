/* GT PSP EBOOT 0x002728f4 - leaf helper */
#include "p2r3_b09_00.h"
void gen_p2r3_b09_00_002728f4(u32 value, s8 *object2)
{
  s8 word;
  s32 offset;
  word = *object2;
  while (offset = (s32) word, offset != 0)
  {
    switch (offset)
    {
      case 7:
        FUN_0027277c(value, gen_arru8_004ace10);
        break;

      case 8:
        FUN_0027277c(value, gen_tbl_004ace14);
        break;

      case 9:
        FUN_0027277c(value, gen_arru8_004ace24);
        break;

      case 10:
        FUN_0027277c(value, gen_arru8_004ace1c);
        break;

      case 0xb:
        FUN_0027277c(value, gen_tbl_004ace28);
        break;

      case 0xc:
        FUN_0027277c(value, gen_tbl_004ace18);
        break;

      case 0xd:
        FUN_0027277c(value, gen_arru8_004ace20);
        break;

      default:
        if ((offset - 0x20U) < 0x5f)
      {
        FUN_002727ec(value, gen_tbl_004ace2c);
      }
      else
      {
        FUN_002727ec(value, gen_str_004ace30);
      }

    }

    object2 = (void *) (((u8 *) object2) + 1);
    word = *object2;
  }

  return;
}
