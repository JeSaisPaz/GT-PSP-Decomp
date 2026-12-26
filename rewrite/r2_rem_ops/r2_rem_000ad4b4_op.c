/* GT PSP EBOOT 0x000ad4b4 - dispatch event record through virtual handler */
#include "r2_rem_ops.h"

void *r2_rem_000ad4b4_op(GenSelf_000ad4b4 *self, u32 value_word)
{
  u8 value = (u8) value_word;
  GenEvent_000ad4b4 event;
  GenObj_000ad4b4 *object = GT_LOAD_P(GenObj_000ad4b4, self->f_0);

  GT_STORE_P(event.data , r2_data_004bf080);
  event.kind = 2;
  event.value = value;
  return GT_LOAD_FN(GenVfn_000ad4b4_1, GT_LOAD_P(GenVt_000ad4b4, object->f_0)->f_30)(object, self->f_4, &event, gt_ptr_from_u32(*((u32 *) (((void *) self) + 0x0))), self);
}
