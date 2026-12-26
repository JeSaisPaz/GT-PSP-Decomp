/* GT PSP EBOOT 0x00154974 - slew the car's longitudinal acceleration toward a speed-limited target. */
#include "r3_gen_rows.h"

void gen_r3_rows_00154974(R3CarHolder *holder)
{
  R3CarPhysics *car = GT_LOAD_P(R3CarPhysics, holder->car);
  float pull;
  float bound;
  float rate;
  float dt;
  float current;

  if ((r3_fn_00154904(holder) != 0) && (car->byte_780 != 0))
  {
    if (gen_data_004ef524 < car->value_6C4)
    {
      pull = gt_fpu_mul(car->value_520, gen_data_004ef52c);
      bound = gen_data_004ef53c;
      rate = gen_data_004ef534;
    }
    else
    {
      pull = 0.0f;
      bound = 0.0f;
      rate = gen_data_004ef530;
      if (gen_data_004ef520 < car->value_6C4)
      {
        pull = gt_fpu_mul(car->value_520, gen_data_004ef528);
        bound = gen_data_004ef538;
      }
    }
    dt = r3_fn_0015149c(holder);
    if ((pull <= bound) && ((bound = gt_fpu_neg(bound), bound <= pull)))
    {
      bound = pull;
    }
    current = car->float_77C;
    if (current < bound)
    {
      current = gt_fpu_add(gt_fpu_mul(rate, dt), current);
      car->float_77C = current;
      if (current <= bound)
      {
        return;
      }
    }
    else
    {
      current = gt_fpu_sub(current, gt_fpu_mul(rate, dt));
      car->float_77C = current;
      if (bound <= current)
      {
        return;
      }
    }
    car->float_77C = bound;
  }
}
