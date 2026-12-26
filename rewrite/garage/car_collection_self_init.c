/* GT PSP EBOOT 0x00017f1c - resolve self as a collection HValue (variant). */
#include "gtgarage.h"

void car_collection_self_init(GtHValue *out, GtAdhocContext *ctx)
{
    gt_hvalue_init(out, &DAT_004f2ed8);
    (void)car_collection_self_check(out, &ctx->self);
}
