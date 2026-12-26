/* 0x003263B0: container total length is payload length plus 8. */
#include "save.h"

u32 save_payload_len_minus8(u32 len)
{
    return len - 8;
}
