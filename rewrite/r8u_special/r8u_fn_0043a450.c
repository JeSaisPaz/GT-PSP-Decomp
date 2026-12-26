/* GT PSP EBOOT 0x0043a450 - walks a record range from the end, rotating the first record into each last slot */
#include "r8u_special.h"

extern void r8u_call_0043a380(R8uRec0043a450 *p0, u32 p1, u32 p2, u32 p3,
                              u32 p4, u32 p5, R8uRec0043a450 *p6);

void r8u_fn_0043a450(R8uRec0043a450 *self, R8uRec0043a450 *end, u32 unused3, u32 value4)
{
    s32 diff = (s32)((u8 *)end - (u8 *)self);

    (void)unused3;
    if (0xf < diff) {
        do {
            R8uRec0043a450 *prev = end - 1;
            u32 first_hi = self->f_4;
            u32 last_lo = prev->f_0;
            u32 last_hi = prev->f_4;

            diff -= 8;
            prev->f_0 = self->f_0;
            prev->f_4 = first_hi;
            r8u_call_0043a380(self, 0, (u32)(diff >> 3), value4,
                              last_lo, last_hi, prev);
            end = prev;
        } while (0xf < diff);
    }
}
