/* GT PSP EBOOT 0x000ad3cc - dispatch event record through virtual handler */
#include "r2_rem_ops.h"

void *r2_rem_000ad3cc_op(GenSelf_000ad3cc *self, u32 value_word)
{
  u8 value = (u8) value_word;
  GenEvent_000ad3cc event;
  GenObj_000ad3cc *object = GT_LOAD_P(GenObj_000ad3cc, self->f_0);

  GT_STORE_P(event.data , r2_data_004bf020);
  event.kind = 7;
  event.value = value;
  return GT_LOAD_FN(GenVfn_000ad3cc_1, GT_LOAD_P(GenVt_000ad3cc, object->f_0)->f_30)(object, self->f_4, &event, gt_ptr_from_u32(*((u32 *) (((void *) self) + 0x0))), self);
}
