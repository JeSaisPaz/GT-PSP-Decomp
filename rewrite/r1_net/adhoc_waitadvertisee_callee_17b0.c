/* GT PSP EBOOT 0x000017b0 - run the two no-argument advertise-wait steps. */
#include "r1_net.h"

extern void fn_00327330(void);
extern void fn_0031a2a8(void);

void adhoc_waitadvertisee_callee_17b0(void)
{
    fn_00327330();
    fn_0031a2a8();
}
