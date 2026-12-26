/* GT PSP EBOOT 0x002bcf08 - create worker, fill descriptors and attach to context. */
#include "r5u_b9.h"

void r5u_b9_002bcf08(R5uB9Context_002bcf08 *context, void *key, R5uB9Dims_002bc764 *dims, R5uB9Pair_002bcf08 *pair, R5uB9Params_002bcf08 *params, u8 flag)
{
  R5uB9Worker *worker;

  worker = r5u_callee_0030aa48(0, key);
  if (worker != 0)
  {
    worker->f_f8.f_30 = 0;
    worker->f_f8.f_14 = flag;
    worker->f_f8.f_28 = pair->f_0;
    worker->f_f8.f_2c = pair->f_4;
    worker->f_68 = 1;
    worker->f_7c = 0;
    worker->f_6c = params->f_0;
    worker->f_70 = params->f_4;
    GT_STORE_P(worker->f_74 , GT_LOAD_FN(GtFn_R5uB9Params_002bcf08_f_8, params->f_8));
    worker->f_78 = params->f_c;
    r5u_callee_00309e84(worker, dims);
    r5u_callee_0030a560(context, worker);
    return;
  }
  if (GT_LOAD_FN(GtFn_R5uB9Params_002bcf08_f_8, params->f_8) != 0)
  {
    GT_LOAD_FN(GtFn_R5uB9Params_002bcf08_f_8, params->f_8)(params->f_c, 0);
  }
}
