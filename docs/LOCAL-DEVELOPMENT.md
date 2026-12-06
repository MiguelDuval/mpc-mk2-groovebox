# Local-first development — 2026-12-06

Owner direction: develop on MIGUELHP, not through repeated GitHub Actions cycles. GitHub remains the remote backup and release verification service. Keep the existing architecture, landscape/controller-first design and meaningful acceptance assertions.

## Workspace
- Canonical local checkout: C:/Users/migue/Documents/GitHub/mpc-mk2-groovebox
- Forward branch: feature/local-first-20261206 (baseline 4b5289c2cbcc14600b417556e506a4889110e2f8, backed up remotely).
- Preserve old branches/worktrees; do not merge divergent histories wholesale, reset, force-push or modify main.
- Android SDK C:/Android/Sdk; Gradle 9.6.0; NDK 28.2.13676358; CMake 3.22.1; JDK 21. Codex CLI 0.153.4 is installed and login status reports ChatGPT.
- Baseline verification: testDebugUnitTest and assembleDebug succeeded in 39 seconds (130 tests, no failures/errors). Debug APK 11,826,715 bytes; SHA256 EFDB82A74C5649C04F6241188AB1E00E0DD6A50F4C56AA62FCB63C282FBDE515. This is a local development APK, not a fully accepted release.

## Daily loop
1. Inspect git status, HEAD, origin and active agents; one writer per branch.
2. Use Codex or a local editor for coherent, substantial end-to-end feature batches. Inspect existing behavior, reference images and backend state before editing.
3. Run tools/build-local.cmd for the local unit-test and debug APK gate. For isolated intermediate work run the specific Gradle task directly. Use tools/build-local.cmd install DEVICE_SERIAL for an explicitly selected connected device.
4. For UI milestones inspect runtime screenshots and hierarchy against the actual reference image. Keep the physical Studio MkII and external MIDI device validation separate from emulator results.
5. Commit reviewed changes and use a normal push at milestone boundaries. Keep GitHub Actions intact for release verification; a pending unrelated historical CI run does not prohibit local iteration. Do not call a local debug build a certified release.

## Product target
MPC One Gen1 standalone MPC OS 3.10.1 (official current release, 2026-12-06). Existing 3.9 visual reference archive remains useful where unchanged; verify affected screens against 3.10/3.10.1 official documentation or real device captures before changing geometry or workflows. Do not import proprietary firmware code/artwork.
Official sources:
- https://www.akaipro.com/mpc-release-notes/
- https://www.akaipro.com/downloads-and-support/downloads/firmware/mpc/
- https://support.akaipro.com/en/support/solutions/articles/69000885284-mpc-3-10-1-enhancements-frequently-asked-questions

Prioritize real menu/navigation routes and functional Track, Arrange/Grid, Sample, Mixer and MIDI workflows. Compare divergent older feature branches for missing functionality (notably WAV export and metronome) and port only necessary code with its backend, tests and documented action contract. Keep Keygroup/Plugin unavailable until actual engines exist. Do not implement Gen2-only 8x8 controls as Gen1 requirements. Existing 3.9 action/reference IDs remain traceability anchors.
