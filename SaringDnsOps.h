/*
 * SPDX-FileCopyrightText: The Yasvara Project
 * SPDX-License-Identifier: Apache-2.0
 */

#pragma once

#include <sys/types.h>

#include <cstddef>
#include <cstdint>

namespace android::net {

// Mirrors vendor/yasvara/saring/src/ffi.rs (SaringDnsOps). Handed across the APEX seam once in
// resolv_init() via evaluate_domain_name so libnetd_resolv's ABI and stubs stay unchanged.
struct SaringDnsOps {
    uint32_t version;
    ssize_t (*resolve)(uint32_t netid, uint32_t mark, uint32_t uid, uint32_t flags,
                       const uint8_t* query, size_t query_len, uint8_t* answer, size_t answer_cap,
                       int32_t* rcode);
    ssize_t (*inspect_answer)(uint32_t netid, uint32_t mark, const uint8_t* query, size_t query_len,
                              uint8_t* answer, size_t answer_len, size_t answer_cap,
                              int32_t* rcode);
    void (*flush_net)(uint32_t netid);
};

inline constexpr uint32_t kSaringOpsMagic = 0x53524E47u;  // "SRNG"

extern const SaringDnsOps* gSaringDnsOps;

}  // namespace android::net
