/* GT PSP EBOOT 0x000017cc - run three no-argument initialisers and the final no-argument step. */
#include "r1_core.h"

void wrap_scekernelcpures_caller_17cc(void)
{
    core_cpu_noarg_0031a278();
    core_cpu_noarg_00319f7c();
    core_cpu_noarg_0032a250();
    core_cpu_noarg_003272e4();
    return;
}
