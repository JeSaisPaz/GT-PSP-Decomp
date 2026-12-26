/* GT PSP EBOOT 0x0012ae54 - leaf helper */
#include "b04_course_03.h"
void gen_b04_course_03_0012ae54(u32 value)
{
  u32 result;
  u32 *aux_ptr;
  u32 *temp_ptr;
  FUN_00132dbc();
  result = FUN_001323fc();
  FUN_001338d4(result, gen_data_00565524, value);
  temp_ptr = gen_arru32_004ee97c;
  aux_ptr = gen_arru32_004ee96c;
  do
  {
    *temp_ptr = 0;
    temp_ptr = (u32 *) (((u8 *) temp_ptr) + 4);
    *aux_ptr = 0;
    aux_ptr = (u32 *) (((u8 *) aux_ptr) + 4);
  }
  while (temp_ptr != gen_arru32_004ee984);
  return;
}
