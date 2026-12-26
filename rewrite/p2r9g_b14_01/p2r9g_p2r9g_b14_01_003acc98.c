/* GT PSP EBOOT 0x003acc98 - leaf helper */
#include "p2r9g_b14_01.h"
#include "../include/gt_pmf.h"
u64 p2r9g_p2r9g_b14_01_003acc98(s32 *object, s32 *object2, Arg2Object_c07377 *object3)
{
  GtPmf pmf = *(const GtPmf *) (const void *) object3;
  void *receiver;
  for (; object != object2; object++)
  {
    receiver = gt_pmf_receiver(gt_ptr_from_u32((u32) *object), &pmf);
    ((FnPtr_003acc98_ptr_0) gt_pmf_code(receiver, &pmf))(receiver);
  }
  return ((u64) pmf.adjust << 32) | pmf.function;
}
