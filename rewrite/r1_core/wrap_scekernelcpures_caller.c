/* GT PSP EBOOT 0x00001b1c - run the cpu-resume sequence on a wrapper object. */
#include "r1_core.h"

void wrap_scekernelcpures_caller(GtCoreCpuResumeState *self, u32 value)
{
    u32 context[2];
    u32 result;

    core_wait_0032a434(self, value);
    core_wait_00332264(GT_LOAD_P(void, self->object), value);
    core_wait_00001c70();
    result = core_wait_00315fa4();
    context[0] = 0u;
    context[1] = 0u;
    core_wait_00315f10(result, context, 0u);
    return;
}
