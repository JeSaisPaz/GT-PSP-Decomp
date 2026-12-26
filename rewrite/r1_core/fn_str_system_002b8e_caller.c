/* GT PSP EBOOT 0x000016f8 - run the event teardown chain for (self, value). */
#include "r1_core.h"

void fn_str_system_002b8e_caller(GtObjectPrefix *self, u32 value)
{
    core_event_chain_000017cc(self, value);
    core_event_chain_00001b1c(self, value);
    core_event_step_00001774();
    core_event_step_00001b88();
    core_event_step_00001b90();
    core_event_step_002bebd8();
    core_event_step_000017a8();
    core_event_step_00001578();
    core_event_step_000017f8();
    core_event_step_002b8e2c();
    core_event_finish_002c0398();
    return;
}
