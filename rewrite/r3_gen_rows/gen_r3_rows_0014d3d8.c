/* GT PSP EBOOT 0x0014d3d8 - leaf helper */
#include "r3_gen_rows.h"

void gen_r3_rows_0014d3d8(void)
{
  u8 word;
  u8 word2;
  u8 word3;
  u8 word4;
  float *cursor;
  u8 *cursor2;
  u8 *cursor3;
  float *cursor4;
  u8 *cursor5;
  float *cursor6;
  u8 *cursor7;
  float *cursor8;
  cursor2 = gen_arru8_004da0dc;
  cursor8 = gen_arrfloat_004da0c0;
  cursor7 = gen_arru8_004da0d8;
  cursor6 = gen_arrfloat_004da0b8;
  cursor5 = gen_arru8_004da0d4;
  cursor4 = gen_arrfloat_004da0b0;
  cursor3 = gen_arru8_004da0d0;
  cursor = gen_arrfloat_004da0a8;
  do
  {
    word = *cursor2;
    cursor2 = cursor2 + 1;
    word2 = *cursor7;
    cursor7 = cursor7 + 1;
    word3 = *cursor5;
    cursor5 = cursor5 + 1;
    word4 = *cursor3;
    cursor3 = cursor3 + 1;
    *cursor8 = gt_fpu_div((float) word, 100.0f);
    cursor8 = cursor8 + 1;
    *cursor6 = gt_fpu_div((float) word2, 100.0f);
    cursor6 = cursor6 + 1;
    *cursor4 = gt_fpu_div((float) word3, 100.0f);
    cursor4 = cursor4 + 1;
    *cursor = gt_fpu_div((float) word4, 100.0f);
    cursor = cursor + 1;
  }
  while (cursor2 != gen_arru8_004da0de);
  return;
}

