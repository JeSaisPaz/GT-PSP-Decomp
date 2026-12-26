/* GT PSP EBOOT 0x002b944c - move callback pairs from manager queue into temporary ring and run them. */
#include "r5u_b8.h"

u32 r5u_b8_002b944c(R5uB8Manager_002b944c *manager)
{
  R5uB8LocalRing_002b944c ring;
  R5uB8Callback_002b944c callback;

  r5u_callee_004384e0(&ring.f_q, ring.f_storage, 4);
  while (manager->f_20.f_c != 0)
  {
    GT_STORE_P(callback.f_0 , 0);
    callback.f_4 = 0;
    r5u_callee_003304e0(&manager->f_3c);
    r5u_callee_00375a88(&callback,
                        GT_LOAD_P(u8, manager->f_20.f_10) + manager->f_20.f_8 * manager->f_20.f_14,
                        manager->f_20.f_14);
    r5u_callee_00320a60(&manager->f_20, 1);
    r5u_callee_0033057c(&manager->f_3c);
    r5u_callee_00375a88(GT_LOAD_P(u8, ring.f_q.f_10) + ring.f_q.f_4 * ring.f_q.f_14,
                        &callback,
                        ring.f_q.f_14);
    r5u_callee_00320a8c(&ring.f_q, 1);
  }
  while (ring.f_q.f_c != 0)
  {
    GT_STORE_P(callback.f_0 , 0);
    callback.f_4 = 0;
    r5u_callee_00375a88(&callback,
                        GT_LOAD_P(u8, ring.f_q.f_10) + ring.f_q.f_8 * ring.f_q.f_14,
                        ring.f_q.f_14);
    r5u_callee_00320a60(&ring.f_q, 1);
    if (GT_LOAD_FN(GtFn_R5uB8Callback_002b944c_f_0, callback.f_0) != 0)
    {
      GT_LOAD_FN(GtFn_R5uB8Callback_002b944c_f_0, callback.f_0)(callback.f_4);
    }
  }
  return r5u_callee_00438518(&ring.f_q);
}
