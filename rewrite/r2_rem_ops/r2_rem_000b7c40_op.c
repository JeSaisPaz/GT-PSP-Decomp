/* GT PSP EBOOT 0x000b7c40 - virtual call through object slot 0x1c */
#include "r2_rem_ops.h"

u32 r2_rem_000b7c40_op(GenSelf_000b7c40 *self)
{
  GenObj_000b7c40 *object = GT_LOAD_P(GenObj_000b7c40, self->f_1c);

  return GT_LOAD_FN(GenVfn_000b7c40_1, GT_LOAD_P(GenVt_000b7c40, object->f_0)->f_18)(object, GT_LOAD_P(GenObj_000b7c40_arg, self->f_24)->f_10, gt_ptr_from_u32(*((u32 *) (((void *) gt_ptr_from_u32(*((u32 *) (((void *) self) + 0x1c)))) + 0x0))));
}
