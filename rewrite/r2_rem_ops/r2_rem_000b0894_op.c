/* GT PSP EBOOT 0x000b0894 - reset telemetry buffers and check speed limit */
#include "r2_rem_ops.h"

void r2_rem_000b0894_op(GenSelf_000b0894 *self)
{
  GenRec_000b0894 *record;
  GenObj_000b0894 *object;

  r2_ext_00332018(self->f_f0.bytes, 0, 200);
  gen_callee_000bf7c0(&self->f_4);
  object = GT_LOAD_P(GenObj_000b0894, self->f_38);
  GT_LOAD_FN(GenVfn_000b0894_1, GT_LOAD_P(GenVt_000b0894, object->f_0)->f_c)(object, &self->f_4);
  record = GT_LOAD_P(GenRec_000b0894, self->f_c);
  if (record->f_6c4 >= r2_bits_f32(0x415e38e4u))
  {
    GenRec2_000b0894 *record2 = GT_LOAD_P(GenRec2_000b0894, self->f_28);
    record2->f_8 = 180000;
  }
  if (r2_ext_000ad9f4(self->f_4) == 0)
    self->f_f0.s.f_30 = 1.0f;
  return;
}
