/* GT PSP EBOOT 0x000a618c - interpolate a quaternion from an object and angle */
#include "r2_tail_ops.h"
void r2_tail_000a618c_op(R2TailInterpInput *input, float *out)
{
  if (input->object_c != 0)
  {
    float x = r2_ext_00152200(input->object_c, input->angle_34);
    float y = r2_ext_001522d0(input->object_c, input->angle_34);
    float z = r2_ext_00152268(input->object_c, input->angle_34);
    float quat[4] __attribute__((aligned(16)));
    r2_ext_00348bdc(x, y, gt_fpu_neg(z), quat);
    out[0] = quat[0];
    out[1] = quat[1];
    out[2] = quat[2];
    out[3] = quat[3];
  }
}

