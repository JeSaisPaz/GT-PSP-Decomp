/* GT PSP EBOOT 0x002bc674 - allocate and register a worker object. */
#include "r5u_b9.h"

R5uB9Worker *r5u_b9_002bc674(void *key, u32 value1, void *context)
{
  R5uB9Worker *worker;
  void *status;

  worker = r5u_callee_0035e344(0x138);
  r5u_callee_0030a008(worker);
  GT_STORE_P(worker->f_0 , &r5u_data_004d24b8);
  r5u_callee_00308dc8(&worker->f_f8);
  GT_STORE_P(worker->f_f8.f_18 , r5u_callee_002bc290);
  worker->f_f8.f_1c = 0;
  GT_STORE_P(worker->f_f8.f_0 , r5u_data_004d24e8);
  worker->f_f8.f_38 = 0;
  GT_STORE_P(worker->f_f8.f_3c , 0);
  status = r5u_callee_0030aa48(worker, key);
  if (status == 0)
  {
    GT_LOAD_FN(GtFn_R5uB9WorkerVt_002bc674_f_4, GT_LOAD_P(R5uB9WorkerVt_002bc674, worker->f_0)->f_4)(worker);
    return 0;
  }
  GT_STORE_P(worker->f_30 , r5u_callee_002bc248);
  worker->f_68 = 1;
  worker->f_34 = 0;
  worker->f_f8.f_38 = value1;
  GT_STORE_P(worker->f_f8.f_3c , context);
  return worker;
}
