/* GT PSP EBOOT 0x002c86b4 - tail wrapper around 0x002c8640. */
#include "r5u_b5.h"

s32 r5u_b5_002c86b4(R5uB5Holder_002c86b4 *holder)
{
 return r5u_callee_002c8640(GT_LOAD_P(R5uB5Obj_002c8640, holder->f_0));
}
