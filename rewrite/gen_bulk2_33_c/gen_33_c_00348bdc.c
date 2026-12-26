/* GT PSP EBOOT 0x00348bdc - leaf helper */
#include "gen_bulk2_33_c.h"

void gen_33_c_00348bdc(float fvalue, float fvalue2, float fvalue3, GenObj_33_c_arg3_dcc0bc *object4)
{
  GenFrame_00348bdc frame;
  gen_callee_003458ac(fvalue * 0.5f, &frame.f_40, &frame.f_3c);
  gen_callee_003458ac(fvalue2 * 0.5f, &frame.f_38, &frame.f_34);
  gen_callee_003458ac(fvalue3 * 0.5f, &frame.f_30, frame.f_2c);
  {
    /* products grouped as the EBOOT computes them */
    float sin_x_cos_y = frame.f_40 * frame.f_34;
    float cos_x_cos_y = frame.f_34 * frame.f_3c;
    float sin_x_sin_y = frame.f_40 * frame.f_38;
    float cos_x_sin_y = frame.f_3c * frame.f_38;
    object4->f_4 = (frame.f_2c[0] * cos_x_sin_y) - (sin_x_cos_y * frame.f_30);
    object4->f_c = (frame.f_2c[0] * cos_x_cos_y) + (frame.f_30 * sin_x_sin_y);
    object4->f_0 = (sin_x_cos_y * frame.f_2c[0]) + (cos_x_sin_y * frame.f_30);
    object4->f_8 = (frame.f_30 * cos_x_cos_y) - (frame.f_2c[0] * sin_x_sin_y);
  }
  return;
}
