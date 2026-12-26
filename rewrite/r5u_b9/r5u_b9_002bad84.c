/* GT PSP EBOOT 0x002bad84 - walk table nodes and recycle marked entries into pools. */
#include "r5u_b9.h"

void r5u_b9_002bad84(R5uB9Mgr_002bad84 *manager)
{
  R5uB9List_002bad84 *list;
  R5uB9Node_002bad84 *node;
  R5uB9Node_002bad84 *next;

  list = &manager->f_144;
  node = r5u_callee_002bb868(list);
  if (node == 0)
  {
    return;
  }
  do
  {
    next = r5u_callee_002bb6f0(list, node);
    if ((node->f_4 & 0x8000u) != 0)
    {
      u8 slot_index;
      R5uB9Pool_002bad84 *pool;
      s32 count;
      r5u_callee_002bb7ec(list, node);
      slot_index = (u8)node->f_4;
      r5u_callee_003304e0(&manager->f_11c);
      pool = &manager->f_1c[slot_index];
      count = pool->f_4 - 1;
      pool->f_4 = count;
      GT_STORE_P(GT_LOAD_P(GT_PTR32(void), pool->f_c)[count], node);
      if (pool->f_4 == 0)
      {
        pool->f_4 = 0;
        r5u_b9_clear_pool_002bad84(pool);
      }
      r5u_callee_0033057c(&manager->f_11c);
    }
    node = next;
  } while (next != 0);
}
