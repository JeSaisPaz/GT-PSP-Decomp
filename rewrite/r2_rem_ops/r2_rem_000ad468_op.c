/* GT PSP EBOOT 0x000ad468 - dispatch event record through virtual handler */
#include "r2_rem_ops.h"

void *r2_rem_000ad468_op(GenSelf_000ad468 *self, u32 value_word)
{
  u8 value = (u8) value_word;
  GenEvent_000ad468 event;
  GenObj_000ad468 *object = GT_LOAD_P(GenObj_000ad468, self->f_0);

  GT_STORE_P(event.data , r2_data_004bf090);
  event.kind = 1;
  event.value = value;
  return GT_LOAD_FN(GenVfn_000ad468_1, GT_LOAD_P(GenVt_000ad468, object->f_0)->f_30)(object, self->f_4, &event, gt_ptr_from_u32(*((u32 *) (((void *) self) + 0x0))), self);
}
