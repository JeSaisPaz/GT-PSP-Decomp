/* GT PSP EBOOT 0x00239718 - jump thunk to 0x00307630 */
#include "c1_core.h"

extern void ext_00307630(void *);

void core_thunks_00239718(void *object1)
{
    ext_00307630(object1);
    return;
}
