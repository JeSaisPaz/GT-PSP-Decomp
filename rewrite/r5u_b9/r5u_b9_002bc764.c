/* GT PSP EBOOT 0x002bc764 - create worker and connect state sink callbacks. */
#include "r5u_b9.h"

void r5u_b9_002bc764(R5uB9State_002bc764 *state, u32 value, void *key, u8 flag, R5uB9Dims_002bc764 *dims, void *context)
{
  u32 id;
  R5uB9Worker *worker;

  state->f_c = 0;
  state->f_d = 0;
  id = GT_LOAD_FN(GtFn_R5uB9StateVt_002bc764_f_14, GT_LOAD_P(R5uB9StateVt_002bc764, state->f_0)->f_14)(state, gt_ptr_from_u32(value), key, gt_ptr_from_u32(flag), dims, context);
  worker = r5u_callee_002bc674(key, id, state);
  GT_STORE_P(state->f_8 , worker);
  if (worker == 0)
  {
    return;
  }
  if (GT_LOAD_P(R5uB9Inner_002bc764, worker->f_54) == 0)
  {
    r5u_callee_0030c29c(worker);
    GT_STORE_P(state->f_8 , 0);
    return;
  }
  GT_LOAD_P(R5uB9Inner_002bc764, worker->f_54)->f_14 = flag;
  worker->f_7c = value;
  r5u_callee_00309e84(worker, dims);
  GT_LOAD_FN(GtFn_R5uB9StateVt_002bc764_f_8, GT_LOAD_P(R5uB9StateVt_002bc764, state->f_0)->f_8)(state, 0);
  state->f_e = 1;
  GT_LOAD_FN(GtFn_R5uB9StateVt_002bc764_f_c, GT_LOAD_P(R5uB9StateVt_002bc764, state->f_0)->f_c)(state, context);
  GT_LOAD_FN(GtFn_R5uB9WorkerVt_002bc674_f_8, GT_LOAD_P(R5uB9WorkerVt_002bc674, worker->f_0)->f_8)(worker);
}
