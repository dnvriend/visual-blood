# Visual-Blood — Vision & Goals

**Visual-Blood** is a full **Borland Delphi / Visual Basic-inspired Visual RAD IDE** and **enterprise-AI application engine** built in [Blood](https://blood-lang.org) for native macOS applications — **agent-first, human-second, with realtime live updates**.

## Core Experience (Human + AI Together)

- **Full Visual RAD IDE**: Form Designer (drag, snap, align), Component Box / Toolbox, Object Inspector (Properties + Events), integrated Code Editor (`.blood` event handlers), and Project Loader/Saver.
- **Agent-First, Human-Refinable**: AI agents create and wire most of the forms, components, properties, and handlers via `visual-blood-mcp`, while humans can open any project, create/refine forms visually, adjust properties, and edit handlers directly.
- **Realtime IDE Live-Update via MCP**: When an AI agent mutates a form, drops a component, tweaks a property, or wires an event handler over MCP, the running Visual-Blood IDE updates live on screen.
- **Blood Capability Wiring**: Non-visual components (DB connections, HTTP/gRPC, MCP, OTel, schedulers, swarms) live in the component tray and compile cleanly to Blood's `provide { ... }` / `needs { ... }` capability layers.
- **Intrinsically Extensible**: Component-based SDK (`Props`, `Events`, `Bindings`, `needs`) so any Blood package plugs directly into the Component Box and Object Inspector.

## Database Strategy

1. **Driver #1 — SQLite (`sql.sqlite` / `pkg/bsqlite`)**: Ships first (built into Blood stdlib), powering our first dogfood app with `TSqliteConnection`, `TQuery`, `TDataSource`, and reactive `TDataGrid` binding.
2. **Driver #2 — MySQL (`sql.mysql`)**: Build the missing Blood MySQL driver implementing `sql.Db` (starting over `libmariadb`/`libmysqlclient` FFI, with pure-Blood wire protocol path).
3. **Additional Stores**: PostgreSQL (`pkg/pg`), Redis (`pkg/redis`), KV (`pkg/kv`), and `BloodDB`.

## Dogfood #1: `boekhouden-sks-app`

We eat our own dogfood immediately: our first real Visual-Blood application is a native macOS port of **`boekhouden-sks-app`** (`/Users/dennisvriend/projects/boekhouden-sks-app`, currently Electron/Theia + SQLite + MCP) running on `TSqliteConnection` + Visual-Blood's RAD component kit.

## Backlog & Tracking (`jira-index-app`, `tenant=visual-blood`, prefix `FEAT`)

| Key | Type | Summary |
|---|---|---|
| `FEAT-1` | Epic | Core Form IR, Component SDK & Capability Wiring |
| `FEAT-2` | Epic | Agent-First Control Plane & MCP Server (`visual-blood-mcp`) with Realtime IDE Updates |
| `FEAT-3` | Epic | Native macOS Visual RAD IDE (Form Designer, Component Box, Object Inspector, Code Editor) |
| `FEAT-4` | Epic | Database Drivers (SQLite #1, MySQL #2) & Delphi-Style Data-Binding Components |
| `FEAT-5` | Epic | Web, Observability, Metrics & MCP Platform Components |
| `FEAT-6` | Epic | Enterprise-AI Engine — Schedulers, Swarms & Agentic Patterns |
| `FEAT-7` | Epic | Dogfood #1: Port `boekhouden-sks-app` to Visual-Blood (SQLite) & Multi-Project Reuse |
