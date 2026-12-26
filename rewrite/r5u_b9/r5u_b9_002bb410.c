/* GT PSP EBOOT 0x002bb410 - destroy pools, reset vtables and free the object. */
#include "r5u_b9.h"

void r5u_b9_002bb410(R5uB9DestrObj_002baf54 *object)
{
  s32 index;
  GT_STORE_P(object->f_0 , r5u_data_004d2390);
  r5u_callee_002bb6c0(&object->f_144);
  r5u_callee_00324dc4(&object->f_11c);
  for (index = 15; index >= 0; index--)
  {
    R5uB9Pool_002bad84 *pool;
    pool = &object->f_1c[index];
    pool->f_4 = 0;
    r5u_b9_clear_pool_002bad84(pool);
  }
  GT_STORE_P(object->f_0 , r5u_data_004d23d8);
  r5u_callee_00360654(object);
}
