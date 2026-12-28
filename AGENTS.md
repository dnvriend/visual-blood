# AGENTS.md — Visual Blood

Native macOS GUI (AppKit and SwiftUI) & CLI workspace written in **Blood `0.0.25`**.

## Architecture

- `pkg/core` — pure domain logic (`caps: []`, zero I/O, zero `unsafe`). Keep business rules here so both CLI and GUI share one tested engine.
- `apps/cli` — command-line interface (`caps: [.Stdio, .Env, .Fs]`), depends on `pkg/core`.
- `apps/gui` — 100% pure Blood native macOS SwiftUI IDE powered by `blood-swift-kit` (zero `.swift` and zero `.m` files in `apps/` or `pkg/`). Blood owns `IdeState`, `Msg`, and the declarative `render_ide(s)` SwiftUI tree in `apps/gui/src/view.blood`.
- `macos/` — `Info.plist` and macOS `.app` bundle resources.


## AI Agent Workflow (Blood-Native)

1. **Read before guessing:** run `blood guide overview`, `blood guide std`, `blood guide ui`, or `blood guide traps` instead of guessing syntax.
2. **Navigate in one call:** use `blood map --sig --deps --smells` and `blood show --sig --callers SYM` instead of grepping whole files.
3. **Iterate fast:** `blood check --all-errors --json` and `blood test -k <name> --show-output`.
4. **Before committing:** always run `make pipeline` (fail-fast: `doctor → lock → check → lint → quality (bandage) → test → build → dist → dist-verify → security`).

## Hard Rules

- **No `unsafe`** outside `src/ffi/` (enforced by `make security`).
- **Least-privilege capabilities:** keep `pkg/core` at `caps: []`. Never widen `caps` without a clear reason.
- **No unaudited native TLS on production secrets:** Blood's built-in `tls` is pre-alpha; route sensitive enterprise/production TLS through audited native/system layers.
- **macOS arm64 signing:** `strip` invalidates ad-hoc signatures (causes exit 137). Always package via `make dist` (which re-signs and verifies).
