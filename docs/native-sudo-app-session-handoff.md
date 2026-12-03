# Native sudo app-session review — 2026-12-02

Status: source candidate only; no IPA build, release, installation or physical-device acceptance.

Baseline: app feature/native-browser 67b190b099030a30ced4f327ff427d6ad3bffca7; original SmallCLUE a432e2b519a7ce84f7b7b4d6a000dee97771cb74. Both working and feature/native-browser reference the original pin; the installed Devuan root does not record the native library SHA. Candidate SmallCLUE 23db160b44d2f9f92f3d11538763dd3951888b26. Preserve fix/native-zsh-noexec and all unrelated branches.

Device reproducer from user: /AOK/native/sudo /AOK/native/sh -c 'echo FIRST_OK' && /AOK/native/sudo -n /AOK/native/sh -c 'echo CACHE_OK'. Actual FIRST_OK then sudo: a password is required. Native sudo only, /bin/sudo and /usr/bin/sudo absent. Pinned SmallCLUE only caches when PSCAL_TARGET_IOS is defined; AOK enables SMALLCLUE_HAVE_SHADOW_AUTH without that flag. Do not enable PSCAL semantics wholesale, use passwordless sudo, or persist a password.

Candidate: optional SmallCLUE host hooks after existing sudoers authorization and successful crypt comparison; AOK host-memory cache; root/UID/account and current shadow verifier identity, initial namespaces, dedicated native sudo and genuine foreground app PTY. No cache for guest-created PTYs, remote/headless/background commands, or non-Apple hosts. Explicit -k/-K revokes this account/root. No startup initialization or authentication prompt; all work is lazy in sudo. No on-disk credential state and no checkpoint serialization. Bounded 32 scopes, fail closed if full. The current native crypt supports SHA-crypt only. No app-global password bypass.

Host helper test: cc -std=c11 -Wall -Wextra -Werror -pedantic -fsanitize=address,undefined tests/manual/native_sudo_session_cache.c -o /tmp/aok-sudo-test && /tmp/aok-sudo-test. Passed locally on Linux; header git blob bab1bb223e5e7ede89dae3a45433ffc473789fb7, test git blob 1b97bf393c42434d1beb31a568cea08e50b93988. This does not establish integration or iOS behavior.

Required candidate acceptance on an isolated test root and actual iPhone:
1. Fresh cold launch: visible usable terminal without foreground/background round trip, no sudo password prompt on launch. Test with and without suspend-to-disk, saved session and normal startup. Capture launch, first UI frame, usable prompt, and any stall; compare exact baseline. Repeat with different roots and app routes; don't mask black screens with timers or reactivation.
2. Use ordinary non-root account: sudo -n sh -c 'echo COLD' fails with password-required. Interactive sudo /AOK/native/sh -c 'echo FIRST_OK' prompts; immediate sudo -n /AOK/native/sh -c 'echo CACHE_OK' succeeds; multiple commands, nested shell exit, terminal replacement/new tab in same app, idle >5 minutes.
3. Force-quit and relaunch app, including restored checkpoint; sudo -n fails until interactive authentication. Background/foreground alone must not invalidate.
4. Wrong password, no policy, policy revocation, locked/removed/changed account, different UID/root, namespace, remote SSH/guest PTY, headless/background, and sudo -k/-K. No unintended grant. Preserve sudo -l/-S/-u, NOPASSWD policy behavior and native su/passwd; test existing native_sudo_sudoers.sh.
5. Source review: foreground PTY ownership/lock ordering, root identity, credential revocation, concurrency, checkpoint isolation, native syscall behavior. Full compile and tests before IPA archival/staging; physical iPhone launch and auth acceptance before promotion.

User reports separate Nexaris symptom: cold launch black screen disappears immediately after switching apps and returning. Hypothesis only: first-frame/lifecycle notification or initialization ordering. Do not claim Nexaris is repaired by this AOK change. No startup-delay workaround. Require cold launch without app switching before any new AOK build is accepted; carry exact Nexaris report to its own development stream.
