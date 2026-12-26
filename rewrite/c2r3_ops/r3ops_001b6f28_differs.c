/* GT PSP EBOOT 0x001b6f28 - nonzero when the word at +0x58 differs from the shared marker. */
#include "c2r3_ops.h"
u32 r3ops_001b6f28_differs(R3OpsFlagsObj *obj)
{
    return (obj->compared_word ^ r3_marker_004f2fdc) != 0u ? 1u : 0u;
}
