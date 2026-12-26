/* GT PSP EBOOT 0x002f9540 - test whether two objects are within collision range and pass either orientation check */
#include "gen_bulk2_2c_retry.h"

u32 gen_2c_retry_002f9540(GenObj_2c_retry_arg0_dfa462 *value, GenObj_2c_retry_arg1_dfa462 *value2)
{
  u8 range_vector[12];
  u8 orientation_vector[12];
  u64 corner_distance;
  GenObj_2c_retry_002f9540_tmp *entry;
  GenObj_2c_retry_002f9540_tmp *entry2;
  float radius_sum;
  float distance_squared;

  entry = GT_LOAD_P(GenObj_2c_retry_002f9540_tmp, value->f_d8);
  entry2 = GT_LOAD_P(GenObj_2c_retry_002f9540_tmp, value2->f_d8);
  corner_distance = gen_callee_61a5ed_003a8270((u8 *)value + 0x20, (u8 *)value2 + 0x20);
  gen_callee_2efd5c_003a8428(range_vector, (s32)corner_distance, (s32)(corner_distance >> 0x20));
  radius_sum = GenAddF(entry->f_20, entry2->f_20);
  distance_squared = (float)gen_callee_487fd8_003b7ec4(range_vector, range_vector);
  if (distance_squared <= GenMulF(radius_sum, radius_sum))
  {
    corner_distance = gen_callee_8abd84_00441e80((u8 *)value2 + 0xa4, (u8 *)value + 0x98);
    gen_callee_555aa2_004425ec(orientation_vector, (s32)corner_distance, (s32)(corner_distance >> 0x20));
    entry = gen_callee_6b9f99_004420a8(orientation_vector);
    if (entry == 0)
    {
      corner_distance = gen_callee_8abd84_00441e80((u8 *)value + 0xa4, (u8 *)value2 + 0x98);
      gen_callee_555aa2_004425ec(orientation_vector, (s32)corner_distance, (s32)(corner_distance >> 0x20));
      entry = gen_callee_6b9f99_004420a8(orientation_vector);
      if (entry == 0)
      {
        return 1;
      }
    }
  }
  return 0;
}
