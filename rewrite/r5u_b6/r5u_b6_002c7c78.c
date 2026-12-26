/* GT PSP EBOOT 0x002c7c78 - start inner object once under lock. */
#include "r5u_b6.h"

u32 r5u_b6_002c7c78(R5uB6Holder_002c7c78 *holder, u32 value)
{
 R5uB6Inner_002c7c78 *inner;
 u8 *lock;
 u32 result;
 result = 0;
 inner = GT_LOAD_P(R5uB6Inner_002c7c78, holder->f_0);
 lock = &inner->f_lock[0];
 r5u_callee_00330888(lock);
 r5u_callee_002c7c10(GT_LOAD_P(R5uB6Inner_002c7c78, holder->f_0));
 inner = GT_LOAD_P(R5uB6Inner_002c7c78, holder->f_0);
 if (inner->f_a5 != 0 || inner->f_a4 != 0)
 {
  r5u_callee_00330b24(lock);
  return 0;
 }
 result = 1;
 r5u_callee_002c7788(inner, value);
 GT_LOAD_FN(GtFn_R5uB6Vt_002c7c78_f_1c, GT_LOAD_P(R5uB6Vt_002c7c78, GT_LOAD_P(R5uB6Inner_002c7c78, holder->f_0)->f_0)->f_1c)(GT_LOAD_P(R5uB6Inner_002c7c78, holder->f_0));
 GT_LOAD_P(R5uB6Inner_002c7c78, holder->f_0)->f_a5 = 1;
 r5u_callee_00330b24(lock);
 return result;
}
