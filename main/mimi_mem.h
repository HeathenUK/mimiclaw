#pragma once

/*
 * Portable memory allocation for MimiClaw.
 *
 * When PSRAM is available (CONFIG_SPIRAM), large buffers are placed there.
 * When running without PSRAM, allocations fall back to internal SRAM with
 * reduced buffer sizes (see mimi_config.h).
 */

#include "esp_heap_caps.h"

#ifdef CONFIG_SPIRAM

/* PSRAM available — allocate large buffers from external RAM */
static inline void *mimi_alloc(size_t size)
{
    return heap_caps_calloc(1, size, MALLOC_CAP_SPIRAM);
}

static inline void *mimi_realloc(void *ptr, size_t size)
{
    return heap_caps_realloc(ptr, size, MALLOC_CAP_SPIRAM);
}

#define MIMI_HAS_PSRAM 1

#else /* !CONFIG_SPIRAM */

/* No PSRAM — use internal SRAM (prefer 8-bit capable for general buffers) */
static inline void *mimi_alloc(size_t size)
{
    return heap_caps_calloc(1, size, MALLOC_CAP_8BIT);
}

static inline void *mimi_realloc(void *ptr, size_t size)
{
    return heap_caps_realloc(ptr, size, MALLOC_CAP_8BIT);
}

#define MIMI_HAS_PSRAM 0

#endif /* CONFIG_SPIRAM */
