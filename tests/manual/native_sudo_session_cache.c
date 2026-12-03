#include <assert.h>
#include <stdio.h>
#include "../../kernel/sudo_session_cache.h"
int main(void) {
    struct aok_sudo_session_cache cache = {0}, fresh_process = {0};
    unsigned char a[32] = {1}, b[32] = {2}, p[32] = {3}, changed[32] = {4};
    assert(!aok_sudo_cache_apply(&cache, AOK_SUDO_CHECK, a, p));
    assert(aok_sudo_cache_apply(&cache, AOK_SUDO_REMEMBER, a, p));
    assert(aok_sudo_cache_apply(&cache, AOK_SUDO_CHECK, a, p));
    assert(!aok_sudo_cache_apply(&cache, AOK_SUDO_CHECK, b, p));
    assert(!aok_sudo_cache_apply(&fresh_process, AOK_SUDO_CHECK, a, p));
    assert(!aok_sudo_cache_apply(&cache, AOK_SUDO_CHECK, a, changed));
    assert(!aok_sudo_cache_apply(&cache, AOK_SUDO_CHECK, a, p));
    assert(aok_sudo_cache_apply(&cache, AOK_SUDO_REMEMBER, a, p));
    assert(!aok_sudo_cache_apply(&cache, AOK_SUDO_CHECK, a, NULL));
    assert(!aok_sudo_cache_apply(&cache, AOK_SUDO_CHECK, a, p));
    assert(aok_sudo_cache_apply(&cache, AOK_SUDO_REMEMBER, a, p));
    assert(!aok_sudo_cache_apply(&cache, AOK_SUDO_REVOKE, a, NULL));
    assert(!aok_sudo_cache_apply(&cache, AOK_SUDO_CHECK, a, p));
    for (unsigned i = 0; i < AOK_SUDO_SESSION_SLOTS; i++) {
        a[0] = (unsigned char)(i + 1);
        assert(aok_sudo_cache_apply(&cache, AOK_SUDO_REMEMBER, a, p));
    }
    a[0] = AOK_SUDO_SESSION_SLOTS + 1;
    assert(!aok_sudo_cache_apply(&cache, AOK_SUDO_REMEMBER, a, p));
    assert(!aok_sudo_cache_apply(&cache, AOK_SUDO_CHECK, a, p));
    a[0] = 1;
    assert(aok_sudo_cache_apply(&cache, AOK_SUDO_CHECK, a, p));
    puts("native_sudo_session_cache: PASS");
    return 0;
}
