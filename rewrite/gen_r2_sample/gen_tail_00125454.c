/* GT PSP EBOOT 0x00125454 - true tail call to 0x00124154. */
#include "gen_r2_sample.h"
#include "../include/gt_fpu.h"

u32 gen_tail_00125454(GenTailObj_00125454 *value)
{
    return gt_fpu_bits(gen_tailcallee_00125454_00124154(gt_ptr_from_u32(*((u32 *) (((void *) value) + 8)))));
}
