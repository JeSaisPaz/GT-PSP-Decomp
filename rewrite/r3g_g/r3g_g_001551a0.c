/* GT PSP EBOOT 0x001551a0 - leaf helper */
#include "r3g_g.h"
#include "../include/gt_div.h"

u32 r3g_g_001551a0(u32 value, u32 value2, R4uObj_001551a0_object3 *object3, R4uObj_001551a0_object4 *object4, R4uObj_001551a0_object5 *object5, R4uObj_001551a0_object6 *object6, R4uObj_001551a0_object7 *object7, R4uObj_001551a0_object8 *object8)
{
  u32 tmp;
  R4uObj_001551a0_tmp2 *tmp2;
  s32 tmp3;
  u32 tmp4;
  (void) value;
  (void) value2;
  tmp2 = r3g_callee_00155180(gt_ptr_from_u32(value), value2);
  tmp3 = tmp2->f_a4;
  tmp4 = 0;
  tmp = tmp3 * 3;
  if (tmp3 != 0)
  {
    tmp4 = 1;
    object3->f_0 = gt_udiv(tmp2->f_ac, tmp);
    object4->f_0 = tmp2->f_b0 / 3;
    object5->f_0 = gt_udiv(tmp2->f_b8, tmp);
    object6->f_0 = tmp2->f_bc / 3;
    if (tmp3 < 2)
    {
      object7->f_0 = 0;
      tmp4 = 1;
      object8->f_0 = 0;
    }
    else
    {
      object7->f_0 = gt_udiv(tmp2->f_c4, tmp - 3);
      object8->f_0 = tmp2->f_c8 / 3;
    }
  }
  return tmp4;
}
