/*
 * Copyright © 2026 Collabora, Ltd.
 * SPDX-License-Identifier: MIT
 */

#ifndef PANFROST_KBASE_KMOD_UTILS_H
#define PANFROST_KBASE_KMOD_UTILS_H

#include <stdbool.h>
#include <stdint.h>

/*
 * Round size up to a power-of-two alignment without allowing the addition
 * in the usual ALIGN_POT expression to wrap. On failure, aligned_size is
 * left untouched.
 */
static inline bool
kbase_kmod_align_size(uint64_t size, uint64_t alignment,
                      uint64_t *aligned_size)
{
   if (!aligned_size || !alignment ||
       (alignment & (alignment - 1)) ||
       size > UINT64_MAX - (alignment - 1))
      return false;

   *aligned_size = (size + alignment - 1) & ~(alignment - 1);
   return true;
}

#endif
