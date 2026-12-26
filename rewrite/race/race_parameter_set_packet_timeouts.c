/* GT PSP EBOOT 0x000D1AC8 - race_parameter_set_packet_timeouts. */
#include "race.h"

void race_parameter_set_packet_timeouts(RaceParameterHandle *h, u32 interval, u32 latency, u32 lag)
{
    RaceParameter *rp = GT_LOAD_P(RaceParameter, h->data);
    rp->packet_timeout_interval = be16_store((u16)interval);
    rp->packet_timeout_latency = be16_store((u16)latency);
    rp->packet_timeout_lag = be16_store((u16)lag);
}
