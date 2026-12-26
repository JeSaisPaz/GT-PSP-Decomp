/* GT PSP EBOOT 0x0046c078 - validate stream method result and clear ios state. */
#include "r8u_t33.h"

void r8u_t33_0046c078(struct R8uT33IosObject *object, u32 unused, s32 expected)
{
  struct R8uT33IosBase *base;
  s32 status;
  (void)unused;

  base = (struct R8uT33IosBase *)((u8 *)object + GT_LOAD_P(const s32, object->f_0)[-3]);
  status = GT_LOAD_FN(GtFn_R8uT33Vt30_f_30, GT_LOAD_P(struct R8uT33Vt30, GT_LOAD_P(struct R8uT33Stream, base->f_78)->f_0)->f_30)(GT_LOAD_P(struct R8uT33Stream, base->f_78), gt_ptr_from_u32(unused), gt_ptr_from_u32(expected));
  if (status != expected)
    r8u_t33_clear_00450cfc(base, base->f_14 | 1u);
}
