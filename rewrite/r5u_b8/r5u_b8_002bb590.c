/* GT PSP EBOOT 0x002bb590 - clear sixteen element pools under the manager lock. */
#include "r5u_b8.h"

u32 r5u_b8_002bb590(R5uB8Mgr_002bb590 *manager)
{
  s32 index;
  r5u_callee_003304e0(&manager->f_11c);
  for (index = 0; index < 16; index++)
  {
    R5uB8Pool_002bb590 *pool;
    pool = &manager->f_1c[index];
    pool->f_4 = 0;
    if (GT_LOAD_P(GT_PTR32(R5uB8Elem_002bb590), pool->f_c) != 0 && GT_LOAD_P(R5uB8Elem_002bb590, pool->f_8) != 0)
    {
      R5uB8Elem_002bb590 *base;
      R5uB8Elem_002bb590 *elem;
      base = GT_LOAD_P(R5uB8Elem_002bb590, pool->f_8);
      elem = base + ((s32 *)base)[-1];
      if (base != elem)
      {
        do
        {
          elem--;
          GT_LOAD_FN(GtFn_R5uB8ElemVt_002bb590_f_0, GT_LOAD_P(R5uB8ElemVt_002bb590, elem->f_0)->f_0)(elem);
        } while (elem != base);
      }
      r5u_callee_00360654((u8 *)base - 4);
      if (GT_LOAD_P(GT_PTR32(R5uB8Elem_002bb590), pool->f_c) == 0)
      {
        GT_STORE_P(pool->f_8 , 0);
      }
      else
      {
        r5u_callee_00360654(GT_LOAD_P(GT_PTR32(R5uB8Elem_002bb590), pool->f_c));
        GT_STORE_P(pool->f_8 , 0);
      }
      GT_STORE_P(pool->f_c , 0);
    }
  }
  return r5u_callee_0033057c(&manager->f_11c);
}
