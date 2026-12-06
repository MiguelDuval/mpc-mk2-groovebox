> **Owner-approved local-first workflow (2026-12-06):** Read [LOCAL-DEVELOPMENT.md](docs/LOCAL-DEVELOPMENT.md) first. Its local development branch, build/iteration rules and MPC One Gen1 3.10.1 target supersede older GitHub-only development and 3.9-only target statements below. Existing visual-reference, architecture, safety, hardware and release-verification gates remain in force. GitHub is a backup and milestone/release gate, not a prerequisite for each local change.

# Agent Instructions — MPC Studio MkII Groovebox

This repository has one canonical project brief:

**[`docs/PROJECT_MASTER_PROMPT.md`](docs/PROJECT_MASTER_PROMPT.md)**

Before any implementation work, every coding agent must also read **[`docs/SESSION-STATE.md`](docs/SESSION-STATE.md)** and **[`docs/DEVELOPMENT-OPERATING-PROTOCOL.md`](docs/DEVELOPMENT-OPERATING-PROTOCOL.md)**, then verify their mutable status claims against live GitHub state. SESSION-STATE is a checkpoint, not a substitute for inspecting the active branch, PR, CI or source.

## Mandatory rules

1. **Preserve `main` as the stable reference.** Experimental implementation belongs on feature branches.
2. **Read before editing.** Inspect current source, callers, relevant docs and recent commits before changing an existing subsystem.
3. **Build after meaningful changes.** Check the real GitHub Actions result; do not claim success from source inspection alone.
4. **Fix failures before unrelated features.**
5. **Keep architecture boundaries intact:** Android platform, MIDI transport, MPC hardware adapter, MPC domain, audio engine, UI and persistence must remain separable.
6. **The application display is mandatory landscape/horizontal.** Do not introduce portrait-first or portrait-only product layouts.
7. **Protect realtime audio.** No avoidable blocking I/O, allocations or UI work in the audio callback.
8. **Do not scatter raw MPC MIDI values through application code.** Keep them in the hardware adapter/map.
9. **Physical hardware is the authority.** Reverse-engineered mappings remain unconfirmed until tested on the actual MPC Studio MkII.
10. **Do not copy proprietary Akai code, firmware resources or artwork.** Use documented behavior and original implementation/graphics.
11. **Keep changes small and traceable.** Prefer one coherent objective per branch/commit.
12. **Resolve the current blocker first.** If the current feature branch has a failing latest relevant CI run, investigate and fix that failure before unrelated feature work. Never hide or weaken a meaningful acceptance assertion to obtain a green build.
13. **Use the cheapest sufficient test first.** Run focused tests during iteration; run full emulator/CI acceptance at a meaningful slice boundary and verify it against the exact resulting HEAD.
14. **One writer per branch.** Do not let ChatGPT/GitHub tools, Cline, or another agent concurrently mutate the same branch or same files. Parallelize only across isolated branches/worktrees with explicit file ownership; integrate sequentially.
15. **Measure visual geometry before changing it.** Use a fresh landscape screenshot and accessibility/UI bounds. Treat firmware layout units as evidence to interpret, not as phone pixel coordinates; do not guess the root cause.
16. **Use the action catalog.** Before changing a user-visible MPC interaction, locate its ID in `docs/MPC3-USER-ACTION-CATALOG.md`; verify the official source, backend route and exact-SHA acceptance evidence. Add/update the row when behavior or status changes. Do not implement from a label or stale matrix alone.
17. **Use the controller traceability map for hardware work.** Before changing MPC Studio MkII handling, read `docs/MPC-STUDIO-MKII-REVERSE-ENGINEERING-TRACEABILITY.md` and `docs/MPC-STUDIO-MKII-SEMANTIC-MAP.md`. Extract only physical-controller, protocol and hardware gesture knowledge; never import MPC Desktop or DAW navigation/workflows into our app. Keep source confidence, automated-test evidence and physical-device acceptance separate.

#

## Mandatory visual-reference gate — applies to every agent and every UI change

Before implementing, changing, reviewing, or accepting any user-visible MPC-style screen, workspace, dialog, shortcut, control, navigation route, or layout, the agent **must inspect the actual local visual references** in both:

- `docs/MPC3-UI-VISUAL-REFERENCE-CATALOG.md` — select and name the relevant `VIS-001`–`VIS-082` context(s);
- `docs/MPC3-UI-REFERENCE-ASSETS/INDEX.md` and the linked local image/page capture(s) — open and visually inspect the image itself, not only its URL, filename, caption, or extracted text.

Use the official MPC Standalone OS 3.9 manual/reference as the target authority. Older v2.x or third-party images are supplementary only and must not override v3.9 geometry, labels, navigation, or behavior. Compare the current implementation and the proposed result against the same reference. In the PR/checkpoint, record the VIS ID(s), local asset path/source, and before/after screenshot or hierarchy evidence. If no exact screen screenshot exists, name the closest available manual page/reference and explicitly record the evidence gap; never call a text-only manual page a screenshot of the UI. If the asset cannot be opened, stop and report the blocker rather than silently skipping the reference check. These research assets stay in documentation and must not be packaged into the APK.

This gate is mandatory even for agents working from pre-existing plans, cached context, old screenshots, or a branch whose previous CI passed. Passing automated tests does not waive visual-reference review.

# Project source hierarchy
18. **Use the MPC One ↔ Studio cross-device matrix.** When mapping an MPC One action to the MPC Studio MkII, consult `docs/MPC-STUDIO-MKII-MPC-ONE-INTEGRATION.md` as well as the semantic map and protocol traceability document. It defines non-identical gestures, alternate routes, reserved actions and physical-validation gaps. Never silently equate different secondary functions or invent controls the Studio does not have.

Use these documents together:

- `docs/SESSION-STATE.md` — concise, update-at-milestone state checkpoint; verify against live GitHub before relying on it.
- `docs/DEVELOPMENT-OPERATING-PROTOCOL.md` — required session loop, product-scope exclusions, acceptance evidence and context-efficiency rules.
- `docs/PROJECT_MASTER_PROMPT.md` — master operating brief.
- `docs/ARCHITECTURE.md` — layer boundaries.
- `docs/IMPLEMENTATION-ROADMAP.md` — stage sequence.
- `docs/HARDWARE-MPC-STUDIO-MK2.md` — controller protocol overview.
- `docs/MPC-STUDIO-MKII-REVERSE-ENGINEERING-TRACEABILITY.md` — source → protocol → implementation → automated test → physical validation map; excludes host-application workflows.
- `docs/MPC-STUDIO-MKII-SEMANTIC-MAP.md` — physical control to app semantic action contract.
- `docs/MPC-STUDIO-MKII-MPC-ONE-INTEGRATION.md` — cross-device mapping from MPC One reference actions to Studio MkII physical gestures, product routes, non-identical modifiers and validation gaps.
- `docs/MIDI-TRANSPORT.md` — Android MIDI boundary.
- `docs/MPC-DOMAIN-MODEL.md` — musical domain model.
- `docs/MPC-UX-REFERENCE.md` — standalone-style UX reference.
- `docs/MPC3-UI-MIGRATION-MASTER-SPEC.md` — permanent MPC 3.9 UI architecture and migration contract.
- `docs/MPC3-REFERENCE-INDEX.md` — searchable MPC 3.9 research/source index.
- `docs/MPC3-USER-ACTION-CATALOG.md` — canonical action-level link between Akai manual/support sources, firmware evidence, Android implementation/status and acceptance tests.
- `docs/UI-MIGRATION-SAFE-CHANGE-CONTRACT.md` — protected lower-layer and UI migration safety rules.
- `docs/PHYSICAL-TEST-CHECKLIST.md` — hardware acceptance tests.
- `THIRD_PARTY_NOTICES.md` — dependency/license record.

When these documents conflict with the current code, investigate and update the documentation rather than silently ignoring the discrepancy.

For the full rules, architecture, roadmap and acceptance criteria, read `docs/PROJECT_MASTER_PROMPT.md`.

## Current execution queue

Follow the current, dated work queue at the top of `docs/IMPLEMENTATION-ROADMAP.md`. Older dated blocks in that roadmap and `docs/SESSION-STATE.md` are historical context only; live PR/HEAD/Actions evidence takes precedence. Read `docs/SESSION-HISTORY-ARCHIVE.md` only when a specific regression or historical question requires it.

## Firmware reverse-engineering evidence gate

Before using original MPC firmware findings to change MIDI routing, device identity, audio architecture, persistence, or application behavior, read [docs/research/MPC-FIRMWARE-REVERSE-ENGINEERING-INTEGRATION.md](docs/research/MPC-FIRMWARE-REVERSE-ENGINEERING-INTEGRATION.md).

Keep the evidence domains separate:
- The firmware report describes the original standalone MPC application and operating system; it is not the protocol specification for the external 2021 MPC Studio MkII.
- Use the MkII traceability/semantic maps for physical controller messages and feedback. A Linux device-tree product code or an internal control-surface serial is not a substitute for observed USB-MIDI identity. LiveXplore's MPC Live Public/Private ALSA ports, internal-controller SysEx and 128×32 OLED command are also a separate standalone-device protocol; never map them onto the external Studio MkII Public MIDI port or its 160×80 LCD.
- Treat static strings, settings dumps and reverse-engineered descriptions as research leads, not proof of runtime behavior. Require an exact source, confidence label and focused test before changing product behavior.
- Do not infer Gen2 architecture from the Gen1 3.9.1 binary. The older Gen2 handoff is explicitly incomplete/inconsistent; follow the report's re-acquisition and verification checklist before using it.
- Do not add Pure Data, SQLite, Linux autorun/preload mechanisms or proprietary firmware assets merely because they appear in an upstream research source.

## GitHub repository and APK build authority

This project is hosted and developed on **GitHub**. The only authoritative CI/CD system for this repository is **GitHub Actions**, using [`.github/workflows/android-build.yml`](.github/workflows/android-build.yml).

- Use GitHub branches, commits, pull requests, checks, Actions runs and Actions artifacts as the source of truth.
- Build and publish the deliverable APK through the GitHub Actions workflow. A local Gradle build may be used for focused developer feedback, but it is not the accepted CI/release APK and must never be presented as the requested Actions artifact.
- For every acceptance claim, record the exact repository, branch, commit SHA, PR, workflow name/run ID/URL, conclusion, relevant job and step results, and artifact IDs/names.
- The APK is not accepted merely because the APK assembly and upload steps succeeded. The full required workflow—including native/JVM tests, emulator smoke and required visual-evidence upload—must pass on the exact reported SHA.
- Download and inspect the APK artifact from that exact successful run. Verify the APK inside the archive and compute its own SHA-256; do not confuse GitHub's artifact-archive digest with the APK file digest.
- Inspect the visual-evidence artifact from the same run and confirm that expected screenshots, UI hierarchies and logs are present and correspond to the same SHA.
- A failed or incomplete workflow may still have uploaded an APK. Treat it as an intermediate diagnostic candidate, not as an accepted release.
- Do not introduce a second hosting or CI/CD platform, duplicate build pipeline, runner configuration or external release dependency without explicit product-owner authorization.

The active branch/PR can change. Read `docs/SESSION-STATE.md`, then verify every mutable value against live GitHub state before acting.
