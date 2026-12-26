/* GT PSP EBOOT 0x00347864 - tail jump into quat multiply */
#include "r7_geom.h"

void geom_quat_mul_inplace_00347864(GtQuat *out, GtQuat *a)
{
  geom_quat_mul_out_003477b4(out, a, out);
}
