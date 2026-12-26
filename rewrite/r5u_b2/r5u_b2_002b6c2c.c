/* GT PSP EBOOT 0x002b6c2c - destroy paired object and unregister */
#include "r5u_b2.h"

void r5u_b2_002b6c2c(void *manager, R5uB2Arg_002b6c2c *arg, u32 value3, u32 value4, u32 value5, float fvalue6, float fvalue7)
{
  (void) value3;
  R5uB2Holder_002b6c2c *holder;
  R5uB2Obj_002b6c2c *object;
  holder = GT_LOAD_P(R5uB2Holder_002b6c2c, arg->f_8);
  if (holder == 0)
  {
    return;
  }
  object = GT_LOAD_P(R5uB2Obj_002b6c2c, holder->f_0);
  GT_LOAD_FN(GtFn_R5uB2Vt_002b6c2c_f_34, GT_LOAD_P(R5uB2Vt_002b6c2c, object->f_0)->f_34)(object, holder, gt_ptr_from_u32(*((u32 *) (((void *) gt_ptr_from_u32(*((u32 *) (((void *) gt_ptr_from_u32(*((u32 *) (((void *) gt_ptr_from_u32(*((u32 *) (((void *) arg) + 0x8)))) + 0x0)))) + 0x0)))) + 0x34))), gt_ptr_from_u32(value4), gt_ptr_from_u32(value5), fvalue6, fvalue7);
  r5u_callee_002b6b9c(manager, arg);
}
