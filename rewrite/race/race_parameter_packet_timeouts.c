/* GT PSP EBOOT 0x000D1D54 - race_parameter_packet_timeouts. */
#include "race.h"

void race_parameter_packet_timeouts(const RaceParameterHandle *h, u16 *interval, u16 *latency, u16 *lag)
{
    const RaceParameter *rp = GT_LOAD_P(RaceParameter, h->data);
    *interval = be16_load(rp->packet_timeout_interval);
    *latency = be16_load(rp->packet_timeout_latency);
    *lag = be16_load(rp->packet_timeout_lag);
}
