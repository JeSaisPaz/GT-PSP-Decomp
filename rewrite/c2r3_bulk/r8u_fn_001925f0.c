/* GT PSP EBOOT 0x001925f0 - translated from EBOOT decompilation */
#include "c2r3_bulk.h"
#include "../include/gt_fpu.h"

extern void r8u_call_0016635c(void * p0, u32 p1, u32 p2, void * p3, void * p4);
extern void r8u_call_001669c4(u32 p0, void * p1, void * p2, void * p3, void * p4);
extern u32 r8u_call_001fc8bc(u32 p0);
extern void * r8u_call_001fcd00(void * p0, u32 p1);

void r8u_fn_001925f0(R8uV001925f0_0 * value)
{
    float size[2] = { 0 };    /* sp+0 */
    float range[4] = { 0 };   /* sp+16, filled by 0x1fcd00 */
    float current[4] = { 0 }; /* sp+32 */

    if (value->f_130 != 0) {
        r8u_call_0016635c(value, 0, 0, &size[0], &size[1]);
        if ((s32)r8u_call_001fc8bc(value->f_130) < 1) {
            current[2] = size[0];
            current[3] = size[1];
        } else {
            r8u_call_001fcd00(range, value->f_130);
            current[0] = range[0];
            current[1] = range[1];
            current[2] = range[2];
            current[3] = range[3];
        }
        r8u_call_001669c4(value->f_130, &current[0], &current[1], &current[2], &current[3]);
        value->f_138 = gt_fpu_bits(current[1]);
        value->f_134 = gt_fpu_bits(current[0]);
        value->f_148 = size[1] - current[3];
        value->f_144 = size[0] - current[2];
    }
}
