/* GT PSP EBOOT 0x00257b7c - empty compiler-generated method. */
#include "r4_core.h"
#include "../include/gt_script.h"

void r4_empty_00257b7c(void)
{
#if !GT_GUEST_LAYOUT
    gt_script_assert(); /* the callers go on into a null object */
#endif
}
