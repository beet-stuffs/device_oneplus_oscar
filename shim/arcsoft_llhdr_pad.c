/*
 * SPDX-FileCopyrightText: 2026 The LineageOS Project
 * SPDX-License-Identifier: Apache-2.0
 */

#include <dlfcn.h>

// libarcsoft_low_light_hdr_for_neon reads past the end of its MMemAlloc buffers.
void* MMemAlloc(void* ctx, long size) {
    static void* (*real)(void*, long);
    if (!real) real = (void* (*)(void*, long))dlsym(RTLD_NEXT, "MMemAlloc");
    return real(ctx, size + 64);
}
