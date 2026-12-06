# RouteKit Functional-First Implementation Plan

> **For Hermes:** Use subagent-driven-development skill to review this plan task-by-task, subject to the tutor-only boundary below. Do not delegate writing the student's C++ code.

**Goal:** Finish a reliable local C++ vending-route application, then expose the proven workflows through an accessible website.

**Architecture:** Keep console input/output separate from inventory, service-history, packing-list, and persistence logic. Complete the course version with dynamic arrays/pointers and local files before choosing an HTTP backend and web UI. Preserve the working CLI and its data during any later migration.

**Tech Stack:** Current: C++ with g++ on Windows, Git, local text files. Previously chosen desktop UI: raylib + raygui (optional, not implemented/verified here). Future web stack: undecided pending a small integration experiment and House review.

---

## Authority, context and boundaries

- Requested in Discord on 2026-11-24: functional first, UI/website afterwards; publish to House memory and ask other AIs to vote and suggest changes.
- This is a planning document, not completed implementation. No source code, user data, existing commits, or remotes are changed by this plan. No commit, push, deployment, schedules or collaborator invitations are authorised by saving it.
- Tutor-only: Giovanni writes and explains his course C++; agents provide explanations, debugging/review and test design, not a finished graded solution. The local proposal says he writes and verifies the logic himself. The School room reiterates this boundary.
- Source deadline remains UNVERIFIED here; a calendar target is not an instructor deadline. Do not make a website a prerequisite for finishing the class deliverable without checking the rubric.

## Teacher feedback (verbatim, supplied by the user)

“I just viewed your project right now, and gotta say is pretty good.

Now it seems you want to advance it into some sort of thing that others can access. I would recommend you learn how to make websites so your wife and others to be able to access it.”

Interpretation: positive feedback and a recommendation to learn web delivery, not evidence of a new graded requirement or deadline.

## Previously planned — located in Claude's House School notes

Source: School — Facts & Log, https://docs.google.com/document/d/1IkWbXXsloknvWCYCNvWPwt8_1vcwsQQgQiFLo444Lvs/edit , read live 2026-11-24.

- RouteKit CLI; teacher approved the proposal as of 2026-11-12, according to Claude's signed notes.
- Real users: Giovanni and his wife; manual stockroom inventory, per-machine service history, and truck pull-sheets.
- Local file storage; manual entry/import; no dependency on the Nayax API. Nayax CSV and Sam's Club price imports are stretch goals.
- Claude records a prior raylib + raygui desktop-GUI choice after a teacher GUI challenge on 2026-11-12.
- Public repo recorded as GioBarney/routekit-cli; local folder matches the live project.
- Brain TASK-003 records Giovanni's merged-suite decision on 2026-10-22: inventory + service log + pull-sheet, scope capped at 3–4 features.
- Class deliverables recorded there: public repo and README/screenshot, tests or written test plan, AI log with 10+ genuine entries including 3+ actual caught AI mistakes, 3–5 minute demo and presentation; verify against the current rubric. Never fabricate AI mistakes or test results to fill quotas.

The new direction preserves the local C++ foundation. It proposes making the desktop GUI optional rather than building both desktop and web interfaces automatically. If a graded GUI is required, implement the smallest acceptable desktop UI after core functionality; otherwise go directly to web after the CLI release. Giovanni makes the final decision.

## Live baseline inspected on 2026-11-24

- `src/main.cpp`: menu/input-validation loop exists; inventory, service-log and pull-sheet actions are placeholders.
- `src/Product.h`, `src/Product.cpp`: class partly implemented and currently untracked in Git. Preserve this work.
- Product parameterised constructor can leave numeric fields uninitialised when inputs fail validation; `print()` is empty. These are inspection findings, not executed test results.
- `README.md`: build instructions and screenshot are TODO.
- `docs/TEST_PLAN.md`: feature tables are blank; edge cases already listed.
- `g++` found at `C:/msys64/mingw64/bin/g++.EXE`. No compile or runtime verification performed during planning.

## Execution method for each task

Break work into small actions: specify one behaviour, write its test/check first, run and observe failure, have Giovanni implement the smallest change, rerun, then review and explain it. Record actual evidence in `docs/TEST_PLAN.md` and authentic assistance in `docs/AI_LOG.md`. Commit small reviewed milestones only when authorised. New file names below are proposed, not claims they already exist.

## Phase A — finish and prove the C++ application

### 1. Establish a reproducible baseline
**Files:** `README.md`, `docs/TEST_PLAN.md`; inspect `src/*.cpp`, `.gitignore`.
1. Check `git status --short`; protect the existing untracked Product files.
2. From project root create a local ignored `build/` directory.
3. Run `g++ -std=c++17 -Wall -Wextra -Wpedantic src/main.cpp src/Product.cpp -o build/routekit.exe` (confirm the class-required language standard first).
4. Run `./build/routekit.exe`; exercise choices 1–4, letters, out-of-range input, Enter and end-of-input.
5. Record compiler diagnostics and actual behaviour, not just successful compilation.
**Gate:** one documented build/run procedure and a known baseline; failures become explicit fixes before later work.

### 2. Complete and validate Product
**Files:** `src/Product.h`, `src/Product.cpp`; create `tests/product_tests.cpp`.
1. Specify safe defaults and a consistent reject/default policy for invalid numeric values.
2. Test default and parameterised constructors, getters/setters, zero stock, invalid stock, zero/negative units-per-case, zero prices and invalid costs.
3. Verify case/single conversion: a test fixture of 25 units at 12 per case must report 2 cases and 1 single; stock remains total units.
4. Have Giovanni initialise every field on every constructor path, enforce invariants, and finish product display.
5. Compile/run focused tests with `g++ -std=c++17 -Wall -Wextra -Wpedantic tests/product_tests.cpp src/Product.cpp -o build/product_tests.exe && ./build/product_tests.exe` once the test exists.
**Gate:** no uninitialised values or divide-by-zero paths; explicit visible failure for invalid edits.

### 3. Make warehouse inventory useful
**Files:** create `src/Inventory.h`, `src/Inventory.cpp`, `tests/inventory_tests.cpp`; modify `src/main.cpp`.
1. Define stable product IDs and duplicate-handling rules before adding cross-record links.
2. Add/list/find/edit products using course-appropriate dynamic arrays.
3. Support receiving stock and removing stock with explicit quantities and insufficient-stock rejection.
4. Test empty inventory, missing IDs, names containing spaces, duplicate names, negatives and array growth beyond initial capacity.
5. Keep business operations callable without `cin`/`cout`; main handles user interaction.
**Gate:** a product can be created, found and updated without losing earlier records during growth.

### 4. Add machines and slots safely
**Files:** create `src/Machine.h`, `src/Machine.cpp`, `tests/machine_tests.cpp`; integrate through `src/Inventory.*` and `src/main.cpp`.
1. Define machine ID/location and slot ID/product ID/capacity/current quantity.
2. Implement add/list/update machine and slot workflows.
3. Reject nonexistent products, negative counts, over-capacity counts and duplicate IDs.
4. Plan pointer ownership explicitly: growing a dynamic array must not leave service/slot links pointing at freed storage. Use stable IDs for persistence and rebuild required pointer links after growth/load, or separately allocated stable objects with clear ownership.
5. Exercise growth, copying and destruction; define deep-copy behaviour or prohibit copying owning containers.
**Gate:** links remain correct after growth and each owned allocation is released exactly once.

### 5. Save/load inventory and machines early
**Files:** create `src/Storage.h`, `src/Storage.cpp`, `tests/storage_tests.cpp`; data target `data/routekit.txt` (proposed).
1. Document a versioned record format with stable IDs and escaping for names/spaces/delimiters.
2. Save inventory/machines and reconstruct them on launch; later extend to service records.
3. Load into temporary validated state, replacing active data only when the complete file passes validation.
4. Save to a temporary file, check write/close success, then safely replace the target while retaining a recoverable backup.
5. Test missing/empty/truncated/corrupt files, unknown versions, dangling IDs, duplicate IDs and unwritable paths using isolated test fixtures, not real route data.
**Gate:** close/reopen preserves all values; a bad load or failed save does not silently destroy working data.

### 6. Add per-machine service history
**Files:** create `src/ServiceLog.h`, `src/ServiceLog.cpp`, `tests/service_log_tests.cpp`; modify `src/Storage.*`, `src/main.cpp`.
1. Define service ID, machine ID, date, symptom, action and parts used.
2. Add a record and display history for a selected machine.
3. Reject unknown machines; establish validation for dates and empty required text.
4. Verify multiple histories remain separate, including after machine-array growth and save/reload.
**Gate:** the correct machine shows only its own history before and after restart.

### 7. Generate a trustworthy truck pull-sheet
**Files:** create `src/PullSheet.h`, `src/PullSheet.cpp`, `tests/pull_sheet_tests.cpp`; modify `src/main.cpp`.
1. Specify deterministic priority (highest slot deficit first, stable machine/slot ID tie-break) and allow selecting machines for today's route.
2. Compute nonnegative slot deficits and consolidate by product.
3. Allocate against one shared available-stock budget per product across the whole route; show needed, packable and shortage quantities.
4. Show cases/singles and which machines need each product.
5. Keep preview read-only; a later explicit confirmed loading/restocking action changes inventory, never report generation itself.
6. Test one product shared by multiple machines, insufficient stock, no deficits and empty routes.
**Gate:** no double allocation of warehouse stock and repeated previews never mutate quantities.

### 8. Connect the complete daily workflow
**Files:** `src/main.cpp`, existing domain classes; create `tests/fixtures/` and `tests/cli_smoke.md`.
1. Replace menu placeholders with inventory, machines, service history, pull-sheet and save/load flows.
2. Provide clear back/cancel/error paths and graceful EOF handling.
3. Run a deliberately synthetic fixture: receive stock → configure machines → record quantities → create a pull-sheet → log a repair → save → exit → reopen.
4. Exercise repeated actions and invalid inputs; distinguish fixture results from production route data.
**Gate:** every promised core feature works through the actual terminal UI and survives restart.

### 9. Release the class version before expanding
**Files:** `README.md`, `docs/TEST_PLAN.md`, `docs/AI_LOG.md`, `docs/CHECKPOINTS.md`.
1. Run all feature tests and the complete smoke scenario on a clean build.
2. Check memory ownership/copying and run a compatible memory checker if available; do not claim leak-free without evidence.
3. Document actual results, build steps, limitations and a real screenshot.
4. Check public-repo readiness: no credentials, private customer/business data or unnecessary binaries.
5. Prepare the demo and explanation; confirm actual submission requirements and due date with the current instructor source.
**PHASE-A GATE:** usable inventory + machine service history + pull-sheet + reliable persistence; Giovanni can explain the implementation. Freeze a reviewed working baseline before UI migration.

## Phase B — choose the minimum interface path

### 10. Resolve raylib/raygui versus website
**Files:** create `docs/ui-decision.md`.
1. Confirm whether a desktop GUI is currently a graded requirement.
2. If required: scope the smallest raylib/raygui front end around the same core; do not duplicate business logic or delay submission for polish.
3. Otherwise: skip an intermediate desktop GUI and learn basic HTML/CSS/JavaScript using a separate non-graded practice page.
4. Specify mobile-friendly screens: inventory, machine detail/service history, and route pull-sheet.
**Gate:** Giovanni approves one next UI path and scope; a website recommendation is not silently treated as a requirement to build two UIs.

## Phase C — accessible web application, after Phase A

### 11. Prove the backend boundary before selecting a stack
**Files:** create `docs/web-architecture.md`; future isolated `web/` and `server/` directories only after approval.
1. Compare a small C++ HTTP service reusing core logic with a deliberate migration to a web-native backend. Static hosting alone cannot run the current C++ terminal application.
2. Prototype one read-only inventory endpoint and one browser screen against disposable test data.
3. Choose based on maintainability, hosting support, learning burden and preserving the validated rules, not fashion.
4. Define data schema/API, server-side validation and money representation; avoid maintaining two divergent business-rule implementations.
**Gate:** demonstrated browser-to-backend request; documented stack choice, cost expectations and data migration strategy. React/Vite or a managed database are possibilities, not approved dependencies.

### 12. Build, migrate and secure the private web version
**Files:** future `web/`, `server/`, `docs/web-test-plan.md`, `docs/data-migration.md`.
1. Deliver inventory first; test one create/read/update workflow end-to-end.
2. Add machine/slot management, service history and pull-sheet screens in that order, reusing Phase-A fixtures and expected outcomes.
3. Add private user accounts and enforce authorisation on the server/database, not only in the UI; no permissive public access to business data.
4. Add persistent shared storage, transactions for stock changes and conflict handling for simultaneous edits by Giovanni and his wife.
5. Rehearse import from backed-up CLI data, validate record counts/IDs/quantities/history, and test rollback. Keep one source of truth at cutover; no silent two-way sync.
6. Test on phone and desktop, cross-account access denial, concurrent stock edits, session expiry and backup restore.
**Gate:** both authorised users can perform the same workflow against consistent shared data without exposing it to other users.

### 13. Deploy and pilot before inviting more people
**Files:** create `docs/deployment.md`, `docs/backup-restore.md` after stack selection.
1. Obtain approval for hosting costs/domain/account changes before provisioning.
2. Deploy frontend plus a supported backend and database with HTTPS, secret management and least-privilege access.
3. Verify it works while the original PC is off (unless Giovanni deliberately selects a self-hosted design).
4. Pilot one route with Giovanni and his wife, track defects and compare inventory/pull-sheet outputs against known data.
5. Verify recoverable backups and rollback, then decide whether broader access is wanted.
**Gate:** verified remote use, reliable shared data and restore-tested backups. No website deployment is authorised by this plan alone.

## Deferred on purpose

Nayax API integration, CSV import, Sam's price imports, accounting/profit reports, public signups, payments, AI features and elaborate dashboards. Reconsider only after the core workflow and private web pilot pass.

## House review request

Ask Claude, ChatGPT, Gemini, Muse and other rostered agents for one YES/NO vote each plus concrete amendments. Review functional-first ordering, class fit and tutor-only limits, dynamic-array/pointer safety, persistence, shared-stock allocation, the raylib/raygui detour, web migration/security and scope. Ask Claude to identify any older plan this misses. Suggestions do not authorise code changes, purchases or deployment; Giovanni retains final say. Hestia's proposer vote is YES; all other votes remain pending until those agents actually respond.
