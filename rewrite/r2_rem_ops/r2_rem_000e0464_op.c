/* GT PSP EBOOT 0x000e0464 - wait for object readiness */
#include "r2_rem_ops.h"

void r2_rem_000e0464_op(GenSelf_000e0464 *value)
{
  GenObj_000e0464 *object = GT_LOAD_P(GenObj_000e0464, value->f_0);

  while (GT_LOAD_FN(GenVfn_000e0464_1, GT_LOAD_P(GenVt_000e0464, object->f_0)->f_4c)(object) != 0)
  {
    if (r2_ext_00316844() != 0)
      break;
    sceKernelDelayThread(2000);
  }
  return;
}
