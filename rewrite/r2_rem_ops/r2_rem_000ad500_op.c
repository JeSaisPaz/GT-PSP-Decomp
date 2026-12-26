/* GT PSP EBOOT 0x000ad500 - dispatch event record with two payload words */
#include "r2_rem_ops.h"

void *r2_rem_000ad500_op(GenSelf_000ad500 *self, u32 unused, u32 value, u32 value2)
{
  GenEvent_000ad500 event;
  GenObj_000ad500 *object = GT_LOAD_P(GenObj_000ad500, self->f_0);

  (void)unused;
  GT_STORE_P(event.data , r2_data_004bf070);
  event.kind = 3;
  event.value = value;
  event.value2 = value2;
  return GT_LOAD_FN(GenVfn_000ad500_1, GT_LOAD_P(GenVt_000ad500, object->f_0)->f_30)(object, self->f_4, &event, gt_ptr_from_u32(value2), self);
}
