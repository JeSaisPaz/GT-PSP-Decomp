/* GT PSP EBOOT 0x003745bc - translate an fopen mode string into access flags */
#include "r7_libc.h"

u32 libc_fopen_mode_flags_003745bc(u32 *error, const s8 *mode, u32 *flags_out)
{
    s8 first;
    u32 access;
    u32 flags;
    u32 base;

    first = mode[0];
    if (first == 'r') {
        access = 4;
        flags = 0;
        base = 0;
    } else if (first == 'w') {
        access = 8;
        flags = 1;
        base = 0x600;
    } else {
        if (first != 'a') {
            *error = 0x16;
            return 0;
        }
        access = 0x108;
        flags = 1;
        base = 0x208;
    }
    if (mode[1] == '\0' || (mode[1] != '+' && mode[2] != '+')) {
        *flags_out = base | flags;
    } else {
        access = 0x10;
        *flags_out = base | 2;
    }
    return access;
}
