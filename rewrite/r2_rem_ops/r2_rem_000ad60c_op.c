/* GT PSP EBOOT 0x000ad60c - dispatch event record through virtual handler */
#include "r2_rem_ops.h"

void *r2_rem_000ad60c_op(GenSelf_000ad60c *self, u32 value)
{
  GenEvent_000ad60c event;
  GenObj_000ad60c *object = GT_LOAD_P(GenObj_000ad60c, self->f_0);

  GT_STORE_P(event.data , r2_data_004bf050);
  event.kind = 5;
  event.value = value;
  return GT_LOAD_FN(GenVfn_000ad60c_1, GT_LOAD_P(GenVt_000ad60c, object->f_0)->f_30)(object, self->f_4, &event, gt_ptr_from_u32(*((u32 *) (((void *) self) + 0x0))), self);
}
