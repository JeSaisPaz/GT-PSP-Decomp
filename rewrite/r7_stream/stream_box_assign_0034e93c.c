/* GT PSP EBOOT 0x0034e93c - fill the four words of a box record */
#include "r7_stream.h"

void stream_box_assign_0034e93c(R7StreamBox *box, s32 origin_a, s32 origin_b, s32 delta_a, s32 delta_b)
{
    box->end_b = origin_b + delta_b;
    box->end_a = origin_a + delta_a;
    box->origin_a = origin_a;
    box->origin_b = origin_b;
}
