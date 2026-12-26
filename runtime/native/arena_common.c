/* Platform-independent part of the guest arena: size parsing, --ram lookup, status text. */
#include "gt_arena.h"

#include <string.h>

static int ascii_lower(int c)
{
    return (c >= 'A' && c <= 'Z') ? c - 'A' + 'a' : c;
}

gt_arena_status gt_arena_parse_size(const char *text, uint64_t *size)
{
    if (text == NULL || size == NULL || *text == '\0')
        return GT_ARENA_ERR_SIZE;
    uint64_t base = 10u, value = 0u;
    const char *p = text;
    if (p[0] == '0' && (p[1] == 'x' || p[1] == 'X')) {
        base = 16u;
        p += 2;
    }
    const char *digits = p;
    for (;; ++p) {
        const int c = ascii_lower((unsigned char)*p);
        uint64_t d;
        if (c >= '0' && c <= '9')
            d = (uint64_t)(c - '0');
        else if (base == 16u && c >= 'a' && c <= 'f')
            d = (uint64_t)(c - 'a' + 10);
        else
            break;
        if (value > (UINT64_MAX - d) / base)
            return GT_ARENA_ERR_SIZE;
        value = value * base + d;
    }
    if (p == digits)
        return GT_ARENA_ERR_SIZE;
    unsigned shift = 0u;
    if (*p != '\0') {
        switch (ascii_lower((unsigned char)*p)) {
        case 'k': shift = 10u; break;
        case 'm': shift = 20u; break;
        case 'g': shift = 30u; break;
        default: return GT_ARENA_ERR_SIZE;
        }
        ++p;
        if (ascii_lower((unsigned char)*p) == 'i')
            ++p;
        if (ascii_lower((unsigned char)*p) == 'b')
            ++p;
        if (*p != '\0')
            return GT_ARENA_ERR_SIZE;
    }
    if (shift != 0u && value > (UINT64_MAX >> shift))
        return GT_ARENA_ERR_SIZE;
    *size = value << shift;
    return GT_ARENA_OK;
}

gt_arena_status gt_arena_ram_arg(int argc, char *const argv[], uint64_t *size)
{
    if (size == NULL)
        return GT_ARENA_ERR_SIZE;
    *size = GT_ARENA_DEFAULT_SIZE;
    for (int i = 1; i < argc; ++i) {
        const char *arg = argv[i];
        const char *value = NULL;
        if (strcmp(arg, "--ram") == 0) {
            if (i + 1 >= argc)
                return GT_ARENA_ERR_SIZE;
            value = argv[i + 1];
        } else if (strncmp(arg, "--ram=", 6) == 0) {
            value = arg + 6;
        } else {
            continue;
        }
        uint64_t parsed = 0u;
        if (gt_arena_parse_size(value, &parsed) != GT_ARENA_OK || parsed < GT_ARENA_MIN_SIZE ||
            parsed > GT_ARENA_MAX_SIZE)
            return GT_ARENA_ERR_SIZE;
        *size = parsed;
        return GT_ARENA_OK;
    }
    return GT_ARENA_OK;
}

const char *gt_arena_status_str(gt_arena_status status)
{
    switch (status) {
    case GT_ARENA_OK: return "ok";
    case GT_ARENA_ERR_SIZE: return "arena size invalid (expected 32M..3584M, e.g. --ram 512M)";
    case GT_ARENA_ERR_OCCUPIED: return "guest arena range already mapped";
    case GT_ARENA_ERR_NOMEM: return "OS refused the guest arena";
    case GT_ARENA_ERR_STATE: return "guest arena in the wrong state for this call";
    case GT_ARENA_ERR_RANGE: return "range outside the guest arena";
    case GT_ARENA_ERR_IMAGE: return "executable image reaches the guest arena (link non-PIE, low image base)";
    case GT_ARENA_ERR_UNSUPPORTED: return "shared guest mappings not supported by this arena backend";
    }
    return "unknown arena status";
}
