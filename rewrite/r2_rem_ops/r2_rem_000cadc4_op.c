/* GT PSP EBOOT 0x000cadc4 - leaf helper */
#include "r2_rem_ops.h"
#pragma GCC diagnostic ignored "-Wuninitialized"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wtype-limits"

void r2_rem_000cadc4_op(GenObj_rem_arg0_282986 *object)
{
  object->f_130 = 0x78;
  object->f_0 = 0;
  object->f_4 = 0;
  object->f_8 = 0;
  object->f_c = 0;
  object->f_10 = 0;
  object->f_98 = 0;
  object->f_9c = 0;
  object->f_94 = 0;
  object->f_95 = 0;
  object->f_134 = 0;
  object->f_124 = 0;
  gen_callee_cfebd5_000caa34(object);
  gen_callee_b24bcb_000caa60(object);
  object->f_13c = GenBitsF32((u32) 0x3f800000);
  object->f_140 = 0;
  object->f_144 = 0;
  object->f_148 = 0;
  object->f_14c = 0;
  object->f_150 = 0;
  object->f_154 = 0;
  object->f_158 = 0;
  gen_callee_0ba9d2_000caa7c(object, gen_arru8_004d921c);
  object->f_a0 = 0;
  object->f_a4 = 0;
  object->f_a5 = 0;
  gen_callee_c2d49b_000cad68(object);
  return;
}
