/* GT PSP EBOOT 0x002b6c94 - drain callback queue until the stop flag clears. */
#include "r5u_b8.h"

void r5u_b8_002b6c94(R5uB8Mgr_002b6c94 *manager)
{
  while (manager->f_4c != 0)
  {
    r5u_callee_00324c44(&manager->f_14);
    for (;;)
    {
      R5uB8Job_002b6c94 *job;
      R5uB8Job_002b6c94 *next;
      void (*callback)(u32 value);
      u32 argument;

      r5u_callee_00330888(&manager->f_14);
      job = GT_LOAD_P(R5uB8Job_002b6c94, manager->f_44);
      if (job != 0)
      {
        next = GT_LOAD_P(R5uB8Job_002b6c94, job->f_4);
        GT_STORE_P(manager->f_44 , next);
        if (next == 0)
        {
          manager->f_48 = 0;
        }
      }
      r5u_callee_00330b24(&manager->f_14);
      if (job == 0)
      {
        break;
      }
      {
        R5uB8JobObj_002b6c94 *object;
        R5uB8Wrap_002b6c94 *wrap = GT_LOAD_P(R5uB8Wrap_002b6c94, job->f_8);
        object = GT_LOAD_P(R5uB8JobObj_002b6c94, wrap->f_0);
        GT_LOAD_FN(GtFn_R5uB8JobVt_002b6c94_f_38, GT_LOAD_P(R5uB8JobVt_002b6c94, object->f_0)->f_38)(object, wrap);
      }
      r5u_callee_00330888(&manager->f_14);
      callback = GT_LOAD_FN(GtFn_R5uB8Job_002b6c94_f_14, job->f_14);
      argument = job->f_18;
      r5u_callee_002b6914(job);
      r5u_callee_00330b24(&manager->f_14);
      if (callback != 0)
      {
        callback(argument);
      }
    }
  }
}
