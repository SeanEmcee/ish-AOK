#ifndef AOK_SUDO_SESSION_CACHE_H
#define AOK_SUDO_SESSION_CACHE_H
#include <stdbool.h>
#include <string.h>

// Host-memory only. The caller serializes operations, and supplies digests of
// the authenticated account/root scope and the current shadow verifier.
#define AOK_SUDO_DIGEST_SIZE 32
#define AOK_SUDO_SESSION_SLOTS 32
struct aok_sudo_session_entry {
    bool valid;
    unsigned char scope[AOK_SUDO_DIGEST_SIZE];
    unsigned char proof[AOK_SUDO_DIGEST_SIZE];
};
struct aok_sudo_session_cache {
    struct aok_sudo_session_entry entries[AOK_SUDO_SESSION_SLOTS];
};
enum aok_sudo_session_op { AOK_SUDO_CHECK, AOK_SUDO_REMEMBER, AOK_SUDO_REVOKE };
static inline bool aok_sudo_cache_apply(struct aok_sudo_session_cache *cache,
        enum aok_sudo_session_op op, const unsigned char *scope,
        const unsigned char *proof) {
    struct aok_sudo_session_entry *empty = NULL;
    for (unsigned i = 0; i < AOK_SUDO_SESSION_SLOTS; i++) {
        struct aok_sudo_session_entry *e = &cache->entries[i];
        if (!e->valid) {
            if (!empty) empty = e;
            continue;
        }
        if (memcmp(e->scope, scope, AOK_SUDO_DIGEST_SIZE) != 0) continue;
        if (op == AOK_SUDO_REMEMBER && proof) {
            memcpy(e->proof, proof, AOK_SUDO_DIGEST_SIZE);
            return true;
        }
        if (op == AOK_SUDO_CHECK && proof &&
                memcmp(e->proof, proof, AOK_SUDO_DIGEST_SIZE) == 0) return true;
        memset(e, 0, sizeof(*e));
        return false;
    }
    // A full table must fail closed rather than evict another account's proof.
    if (op != AOK_SUDO_REMEMBER || !proof || !empty) return false;
    memcpy(empty->scope, scope, AOK_SUDO_DIGEST_SIZE);
    memcpy(empty->proof, proof, AOK_SUDO_DIGEST_SIZE);
    empty->valid = true;
    return true;
}
#endif
