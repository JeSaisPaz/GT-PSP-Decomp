/* GT PSP EBOOT 0x0004b734 - run the lock initialiser and decrement the global counter. */
#include "r1_core.h"

u32 wrap_scekernellocklw_caller_b734_2(u32 value1)
{
    u32 value;

    core_lock_init_00331254(value1);
    value = core_counter_004decec - 1u;
    core_counter_004decec = value;
    return value;
}
