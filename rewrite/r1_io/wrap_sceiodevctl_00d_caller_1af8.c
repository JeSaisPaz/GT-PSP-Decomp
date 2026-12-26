/* GT PSP EBOOT 0x00001af8 - run the first two no-argument io steps then the teardown chain. */
#include "r1_io.h"

extern u32 fn_00315fa4(void);
extern void fn_00315f60(u32 value);
extern void fn_00001c0c(void);

void wrap_sceiodevctl_00d_caller_1af8(void)
{
    u32 first = fn_00315fa4();

    fn_00315f60(first);
    fn_00001c0c();
}
