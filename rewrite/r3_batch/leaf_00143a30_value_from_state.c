/* GT PSP EBOOT 0x00143A30 - gravity-scale value from the state byte and updated globals. */
#include "r3_batch.h"

float leaf_00143a30_value_from_state(R3StateA30 *self)
{
  float result = r3_bits_f32(0x41598A02u);
  if (self->byte_00 == 7u)
  {
    float doubled;
    r3_fn_001435f0();
    doubled = gt_fpu_add(r3_hot_data_004eeea8, r3_hot_data_004eeea8);
    result = gt_fpu_div(gt_fpu_add(doubled, r3_hot_data_004eeea4), r3_bits_f32(0x3F3C49BAu));
  }
  else
    if (self->byte_12 != 4u)
  {
    result = 0.0f;
  }
  return result;
}

