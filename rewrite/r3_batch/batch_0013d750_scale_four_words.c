/* GT PSP EBOOT 0x0013D750 - scale four float words in place by the two float arguments. */
#include "r3_batch.h"

void batch_0013d750_scale_four_words(float x12, float x13, float *a, float *b, float *c, float *d)
{
  *a = gt_fpu_mul(*a, x13);
  *c = gt_fpu_mul(x13, *c);
  *b = gt_fpu_mul(*b, x12);
  *d = gt_fpu_mul(x12, *d);
}

