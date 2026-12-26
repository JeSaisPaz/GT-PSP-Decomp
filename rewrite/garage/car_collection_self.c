/* GT PSP EBOOT 0x00017d98 - resolve the current script object as a HValue. */
#include "gtgarage.h"

void car_collection_self(GtHValue *out, GtAdhocContext *ctx)
{
    gt_hvalue_init(out, &DAT_004f2ed8);
    (void)car_collection_self_check(out, &ctx->self);
}
