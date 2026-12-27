# Visual-Blood — Vision & Goals

**Visual-Blood** is an **agent-first, human-second** Rapid Application Development (RAD) environment and enterprise-AI application engine built in [Blood](https://blood-lang.org), inspired by **Borland Delphi** and **Visual Basic** for native macOS applications.

## The 12 Core Goals

1. **Our own `visual-blood` RAD IDE** — visual layout, snapping, alignment guides, Object Inspector, and component palette for native apps.
2. **Native macOS / OS X components** — first-class native macOS controls (`pkg/objc` AppKit bindings + `pkg/ui` / `BloodHeroUI`).
3. **Batteries-included platform components** — web (`http`/`grpc`), databases, metrics (`pkg/metrics`), observability (`pkg/otel`, `pkg/log`), and MCP (`pkg/mcp`) out of the box.
4. **Agent-first, human-second** — canonical declarative Form/DataModule IR (`.vbf`) + MCP control plane so AI agents author, wire, inspect, and headless-test apps directly; humans use the live visual designer to snap, refine, and inspect.
5. **Visual Basic / Delphi inspired** — visual controls on the form, non-visual service/data components in the tray, two-way typed data binding, and a clean IR vs. handler code boundary.
6. **Written in Blood** — leveraging Blood's `needs { ... }` / `provide { ... }` capability system as a compile-time-verified DataModule.
7. **Our own libraries & custom databases** — seamless integration of local Blood libraries (`BloodDB`, `BloodTrace`, `devour`, `blood-mcp`, `BloodHeroUI`, etc.).
8. **Blood MySQL driver (`sql.mysql`)** — build the missing MySQL driver implementing Blood's `sql.Db` capability alongside SQLite (`bsqlite`) and PostgreSQL (`pg`).
9. **Dogfooded across our own projects** — Visual-Blood is our own engine for building our internal native macOS and agentic applications.
10. **Enterprise-AI patterns out of the box** — first-class components for schedulers (`pkg/schedule`), multi-agent swarms, budgets, approval gates, agent memory, and flight recorders.
11. **Built for agentic applications** — every Visual-Blood app ships with an embedded MCP inspection/control plane and deterministic headless test mode.
12. **Intrinsically extensible** — component-based SDK so any Blood package can expose visual or non-visual components into the palette.

## Backlog & Tracking

All Epics, Stories, and Spikes are tracked in `jira-index-app` under **`tenant=visual-blood`** (prefix `FEAT`):

- `FEAT-1` — Core Form IR, Component SDK & Capability Wiring
- `FEAT-2` — Agent-First Control Plane & MCP Server (`visual-blood-mcp`)
- `FEAT-3` — Native macOS Visual Component Palette & Designer Canvas
- `FEAT-4` — Blood MySQL Driver (`sql.mysql`) & Data-Binding Components
- `FEAT-5` — Web, Observability, Metrics & MCP Platform Components
- `FEAT-6` — Enterprise-AI Engine — Schedulers, Swarms & Agentic Patterns
- `FEAT-7` — Dogfood Reference App & Multi-Project Reuse
