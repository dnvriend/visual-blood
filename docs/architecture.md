# Visual Blood — Architecture

Visual Blood is a **100% pure Blood `0.0.28`** native macOS visual RAD IDE and agent-first application builder (zero `.swift` and zero `.m` files in `apps/` or `pkg/`, zero `unsafe` outside `ffi/`).

## Workspace Modules

```text
visual-blood/
├── pkg/core/       # Pure domain IR, 107-component registry & palette, codegen scaffolding (caps: [])
├── pkg/drivers/    # Bundled native static driver archive (libvisual_blood_fat.a)
├── apps/gui/       # Native macOS SwiftUI IDE via blood-swift-kit (Form Designer, Inspector, Code, LLDB)
├── apps/cli/       # CLI & stdio MCP control plane (visual-blood mcp <app.vbf.json>)
├── projects/       # 8 runnable example projects (.vbf.json)
└── media/bloodshot # Canonical Bloodshot film generating docs/media/*.png & showcase video
```

## Key Design Invariants

1. **Single Source of Truth (`registry.blood` → `palette.blood`)**:
   Every non-visual `ComponentPackage` registers its dependency metadata, required Blood capability ceiling (`caps: [...]`), default target/port/transport, Inspector mode, and autocomplete helper symbols in one place. `default_palette()` mirrors `component_registry()` directly with zero drift.
2. **Zero-Overhead Opt-In Codegen (`rad_components.blood` & `rad_build.blood`)**:
   Generated GUI and CLI server applications emit dependencies, capabilities, and runtime helpers **only** for components actually placed on a form in the project.
3. **Human + AI Realtime Parity**:
   AI agents mutate forms, add components, edit properties, trigger `blood check`, build, debug, and capture screenshots over `visual-blood mcp`, while the running `VisualBlood.app` desktop reflects every mutation live.
4. **Security & Signing Hygiene**:
   `make pipeline` enforces `blood check`, `blood test --guard`, signed ad-hoc macOS arm64 binaries with zero Homebrew dylib links (`dist-verify.sh`), and `gitleaks` + no-`unsafe` checks (`security-check.sh`).
