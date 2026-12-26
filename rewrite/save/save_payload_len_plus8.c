/* 0x003263B8: container total length is payload length plus 8. */
#include "save.h"

u32 save_payload_len_plus8(u32 len)
{
    return len + 8;
}
