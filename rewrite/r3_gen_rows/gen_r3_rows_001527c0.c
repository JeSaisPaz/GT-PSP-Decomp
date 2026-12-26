/* GT PSP EBOOT 0x001527c0 - copy chassis/wheel blends and speed/steer values. */
#include "r3_gen_rows.h"

void gen_r3_rows_001527c0(R3CarHolder *holder)
{
  R3CarPhysics *car = GT_LOAD_P(R3CarPhysics, holder->car);
  R3ChassisValues *blend = r3_fn_001511b0(holder);
  R3WheelVectorArray *vectors = GT_LOAD_P(R3WheelVectorArray, holder->wheel_vectors);
  u32 i;

  for (i = 0; i < 3; ++i)
  {
    vectors->bits_14[i] = gt_fpu_bits(car->values_6CC[i]);
  }
  blend->value_34 = car->value_6FC;
  blend->value_38 = car->value_700;
  blend->value_3C = car->value_704;
  blend->value_40 = car->value_708;
  blend->value_44 = car->value_70C;

  for (i = 0; i < 4; ++i)
  {
    const R3WheelState *wheel = r3_fn_00151300(holder, i);
    const R3WheelConfig *config = r3_fn_00138780(holder, i);
    blend->values_48[i] = wheel->value_CC;
    blend->far_58[i] = wheel->value_10;
    blend->far_68[i] = wheel->value_1C;
    blend->far_78[i] = wheel->value_0C;
    blend->far_88[i] = wheel->value_20;
    blend->values_98[i] = wheel->value_AC;
    blend->far_A8[i] = config->value_10;
    blend->far_B8[i] = config->value_14;
    blend->vectors_C8[i].x_00 = config->value_00;
    blend->vectors_C8[i].y_04 = wheel->value_BC;
    blend->vectors_C8[i].z_08 = config->value_08;
    blend->far_F8[i] = wheel->value_F8;
  }
  blend->value_10C = car->steer_758;
  car->value_5E0 = car->throttle_534;
}
