/* GT PSP EBOOT 0x00448acc - true tail call to 0x00310188. */
#include "r8u_t22.h"

u32 r8u_tail_00448acc(void *object)
{
    (void)object;
    return r8u_tailcallee_00448acc_00310188((void *)(((object) + -160)));
}
