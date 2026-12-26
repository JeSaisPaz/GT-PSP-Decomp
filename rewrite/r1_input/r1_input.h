/* Gran Turismo PSP EBOOT - Range 1 controller/input rewrites. */
#ifndef GT_R1_INPUT_H
#define GT_R1_INPUT_H
#include "../r1_core/r1_common.h"

/* Adhoc registration slots (EBOOT .bss addresses live behind these externs). */
extern GT_PTR32(GtAdhocClass) r1_input_adhoc_mcontroller_slot_004debf8;

/* Static Adhoc class registration callbacks. */
GtAdhocClass *adhoc_mcontroller(void);

#endif
