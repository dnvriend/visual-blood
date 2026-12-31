<div align="center">
  <img alt="Visual Blood — 100% Pure Blood Native macOS Visual RAD IDE" src="docs/media/hero.png" width="100%">
</div>

# Visual Blood

**Agent-first, 100% pure Blood native macOS visual RAD IDE and application builder** — **164 built-in components** across **16 categories**, zero Swift/Objective-C in `apps/` or `pkg/`, zero Homebrew runtime dependencies, and realtime AI parity over MCP.

Built with **[Blood `0.0.28`](https://github.com/anomalyco/blood)** · Powered by **[`blood-swift-kit` `v0.17.1`](https://github.com/dnvriend/blood-swift-kit)** · **[`blood-aws 2.0.0`](https://github.com/guizmaii-opensource/blood-aws)**

---

## Live IDE Screenshots — Example App: [`PlasmaUI`](https://github.com/dnvriend/plasma-ui)

Real Retina captures of **Visual Blood** (Blood `0.0.28`) designing and coding **[`dnvriend/plasma-ui`](https://github.com/dnvriend/plasma-ui)** — a 3-form native macOS top-right menu bar companion app (`LSUIElement`) built 100% in pure Blood with `TStatusBarIcon`, `TPieChart`, `TLogViewer`, `TSettingsGroup`, `TTimer`, and `TProcessRunner`.

### Main Form Designer (`plasma_form` — Popover, Gauges, Donut Chart & Non-Visual Tray)

<div align="center">
  <img alt="Visual Blood RAD Form Designer editing PlasmaUI main popover form" src="docs/screenshots/visual-blood-ide.png" width="100%">
</div>

### Multi-Form Design & Pure Blood `0.0.28` Code Editor

| Job Log & Error Viewer Form (`job_viewer` + `TLogViewer`) | macOS Settings Config Form (`settings_form` + `TSettingsGroup`) |
|---|---|
| ![Visual Blood designing PlasmaUI Job Log & Error Viewer](docs/screenshots/visual-blood-plasma-viewer.png) | ![Visual Blood designing PlasmaUI macOS Config panel](docs/screenshots/visual-blood-plasma-settings.png) |

| Blood `0.0.28` Code Editor (`✓ 0 errors`, LLDB Gutter) | Compiled Native macOS App (`PlasmaUI.app` Running Live) |
|---|---|
| ![Visual Blood Blood 0.0.28 code editor on PlasmaUI](docs/screenshots/visual-blood-plasma-code.png) | ![Compiled native macOS PlasmaUI.app running from Visual Blood](docs/screenshots/visual-blood-plasma-runtime.png) |

---

## Architecture, Workspace & 164-Component Palette

| Architecture | Visual RAD Workspace |
|---|---|
| ![Visual Blood Architecture](docs/media/architecture.png) | ![Visual Blood IDE Workspace](docs/media/feature-ide.png) |

<div align="center">
  <img alt="Visual Blood 164-Component Palette" src="docs/media/feature-palette.png" width="100%">
</div>

> **Canonical Media & GitHub Social Preview:** [`docs/media/og-social.png`](docs/media/og-social.png) (`1280×640`) — regenerated with `make media-stills` from [`media/bloodshot/main.blood`](media/bloodshot/main.blood) using [Bloodshot](https://github.com/anomalyco/bloodshot).

---

## Component Palette at a Glance (164 Components)

Visual Blood ships **78 native macOS visual controls** ([`pkg/core/src/palette.blood`](pkg/core/src/palette.blood)) and **86 non-visual capability components** ([`pkg/core/src/registry.blood`](pkg/core/src/registry.blood)) with **zero-overhead opt-in codegen** — dependencies, Blood capability ceilings (`caps: [...]`), and runtime helpers are emitted only for components actually placed on a form.

| Category | Count | Highlights |
|---|---:|---|
| **Visual Controls (Core)** | **45** | `TDataGrid`, `TChart`, `TPieChart` (Swift Charts pie/donut), `TLogViewer` (monospace severity-highlighted log & error viewer), `TSettingsGroup` (macOS System Settings grouped left/right rows), `TMarkdown`, `TFormBuilder`, `TChatView`, `TFrame` (recursive visual composition), `TSplitView`, `TDropZone`, `TFilterBar`, `TOutlineList`, `TDatePicker`, `TColorPicker`, `TGauge` |
| **Timeline & Media / 3D & Scene** | **9** | **6 Visual**: `TTimeline`, `TDirectorTimeline` (`visual_blood_timeline_ui`), `TViewport3D` (Metal 3 `MTKView`, 4x MSAA, GPU Pick ID, gizmos), `TMetalSurface`, `TBgpuViewport`, `TAssetBrowser3D` · **3 Non-Visual**: `TScene3DDirector`, `TGlbLoader` (`visual_blood_scene3d`), `TAudioTimelineSync` (`AVAudioPlayer`) |
| **Audio & DAW Visual Controls** | **27** | **Audacity DAW (8)**: `TAudacityTransport`, `TTrackHeaderRail`, `TWaveformTimeline`, `TDualLevelMeters`, `TEffectRackPanel`, `TSpectrumPlotter`, `TUndoHistoryPanel`, `TAudacityWorkbench` · **Takt Groovebox (19)**: `TTaktWorkbench`, `TTransportBar`, `TAudioTimeline`, `TStereoMeterScope`, `TParamFaderDeck` & 13 atomic controls |
| **Audio & DAW Engines (Non-Visual)** | **5** | `TAudioProject` (`visual_blood_audio_store` SQLite `.vba` NLE + mipmaps + CoW undo), `TAudioDspRack` (`visual_blood_audio_dsp` `caps: []` FFT/STFT + 27 effects), `TAudioIoEngine` & `TAudioRecorder` (`visual_blood_audio_io` CoreAudio + WAV/FLAC/AIFF/CAF/M4A/MP3), `TAudioEngine` (Takt synth/sequencer) |
| **Data & OLAP** | **18** | `TSqliteConnection`, `TPostgresConnection`, `TMysqlConnection`, `TMongoConnection`, `TRedisConnection`, `TKvStore`, `TParquetStore`, `TBloodDB`, `TDataFrame`, `TVectorIndex`, `TSearchEngine`, `TClickHouseConnection`, `TOlapEngine`, `TGeoSpatial`, `TQuery`, `TDataSource`, `TRestConnection`, `TRestQuery` |
| **Web / MCP & Realtime** | **12** | `TMcpServer`, `THttpServer`, `TRestEndpoint`, `TRestClient`, `TGrpcClient`, `TWebScraper`, `TBrowserBot`, `TNatsBroker`, `TMqttClient`, `TRabbitMqClient`, `TGraphQlServer`, `TSignalRHub` |
| **AWS SDK v2.0.0 & CloudLens** | **14** | `TAwsService`, `TAwsS3`, `TAwsDynamoDB`, `TAwsSqs`, `TAwsSns`, `TAwsLambda` (strict runtime + Extensions + OTel), `TAwsEventBridge`, `TAwsBedrock`, `TAwsIamSts`, `TAwsCloudFront` (signed URLs & cookies), `TAwsElastiCache` (IAM tokens), `TCloudLensAwsScraper` (`cloudlens-collector-aws`), `TCloudLensEngine` (`cloudlens-engine`), `TAwsSsoAuth` (IAM Identity Center SSO auto-login) |
| **Business & Documents** | **11** | `TPdfDocument`, `TOfficeDocument` (DOCX/XLSX/PPTX), `TTemplateEngine`, `TScriptSandbox` (`caps: []`), `TRssFeed`, `TCsvStore`, `TXmlParser` (`camt.053`), `TDecimal`, `TFileWatcher`, `TArchive`, `TPrinter` (CUPS) |
| **EnterpriseAI** | **9** | `TJobQueue`, `TWorkflowGraph`, `TAgentRunner` (approval gates), `TSmtpMailer` (port 465 implicit TLS + outbox), `TLlmClient`, `TMailer`, `TVoiceRecorder`, `TScheduler`, `TSwarmBus` |
| **Auth, Observability & macOS** | **14** | `TUserStore`, `TAuthMiddleware`, `TAuthProvider`, `TLogger` (JSONL), `TOtelExporter`, `TSecretScanner` (zero-echo sniffer), `TKubeArgoClient` (read-only kubectl/ArgoCD/cert-manager), `TMainMenu`, `TStatusBarIcon` (single, multi-slot & composite `widget_layers` `NSStatusItem` pre-rasterized Retina widgets incl. `tachometer`/`network_arrows` + lazy `NSPopover` + `LSUIElement`), `TAlertNotifier` (macOS Notification Center + named system alarm sounds + floating P1 popups), `TMacTelemetry` (background zero-stall Apple Silicon IOHID/IOReport/NVMe SMART/CoreWLAN/Bluetooth/`proc_pid_rusage` telemetry FFI + opt-in public IP + `SMAppService` Launch at Login), `TExtensionHost` (async-first `bloodstats.extension.v1` non-blocking local extension host I/O), `TTimer`, `TProcessRunner` (async-first non-blocking `rad_spawn_async` + `async_exec_done`) |

> **Standalone Reusable Packages:** Both the 4 Audacity DAW packages (`visual_blood_audio_store`, `visual_blood_audio_dsp`, `visual_blood_audio_io`, `visual_blood_daw_ui`) and the pure-Blood 3D/Timeline packages (`visual_blood_timeline_ui`, `visual_blood_scene3d`) have zero circular dependencies and can be imported individually into any external Blood `0.0.28` project — see **[`docs/components.md`](docs/components.md)**, **[`projects/audacity-studio/README.md`](projects/audacity-studio/README.md)**, and **[`projects/scene3d-studio/README.md`](projects/scene3d-studio/README.md)**.

See the full reference in **[`docs/components.md`](docs/components.md)**.

---

## Example Projects (12 Runnable Demos)

Open any `.vbf.json` in Visual Blood via **File → Open Project** or drive it live over MCP:

| Project | Highlights |
|---|---|
| [`projects/scene3d-studio`](projects/scene3d-studio/README.md) | Composable 3D blocking & After Effects-grade keyframe timeline workbench (`TViewport3D`, `TAssetBrowser3D`, `TTimeline`, `TScene3DDirector`, `TAudioTimelineSync`) backed by `visual_blood_scene3d` & `visual_blood_timeline_ui` |
| [`projects/audacity-studio`](projects/audacity-studio/README.md) | Composable Audacity-style multi-track DAW (`TFrame` hierarchy: `DawTransportFrame`, `DawTimelineFrame`, `DawInspectorFrame`) backed by `TAudioProject`, `TAudioDspRack`, `TAudioIoEngine` & `TAudioRecorder` |
| [`projects/takt-studio`](projects/takt-studio/README.md) | Polyrhythmic groovebox & Audacity-style waveform studio composed from 13 atomic Audio controls in 5 `TFrame` sub-frames + `TAudioEngine` |
| [`projects/bedrock-chat-studio`](projects/bedrock-chat-studio/app.vbf.json) | Streaming native macOS LLM chatbot studio (`TChatView` + `TAwsBedrock`) |
| [`projects/enterprise-ai-workflow`](projects/enterprise-ai-workflow/README.md) | `TJobQueue`, `TWorkflowGraph`, `TAgentRunner`, `TNatsBroker`, `TSmtpMailer` (port 465 implicit TLS) |
| [`projects/analytics-search-hub`](projects/analytics-search-hub/README.md) | `TOlapEngine`, `TClickHouseConnection`, `TSearchEngine`, `TVectorIndex`, `TGeoSpatial` |
| [`projects/aws-cloud-studio`](projects/aws-cloud-studio/README.md) | `blood-aws 2.0.0` (`TAwsCloudFront`, `TAwsElastiCache`, `TAwsLambda` strict runtime + Extensions + OTel) + `TOfficeDocument`, `TTemplateEngine`, `TScriptSandbox`, `TRssFeed` |
| [`projects/aws-s3-explorer`](projects/aws-s3-explorer/app.vbf.json) | Multi-form pure-Blood S3 browser with profile switcher, folder navigation & inline viewer modal |
| [`projects/jsonplaceholder-explorer`](projects/jsonplaceholder-explorer/app.vbf.json) | 3-level live REST master-detail cascade (`TRestConnection` → `TRestQuery` → `TDataGrid`) |
| [`projects/rest-auth-server`](projects/rest-auth-server/app.vbf.json) | Full-stack JSON REST API + SQLite `TUserStore` + `TAuthMiddleware` + OpenAPI 3.1 |
| [`projects/polyglot-data-server`](projects/polyglot-data-server/README.md) | SQLite, PostgreSQL, MySQL, MongoDB, Redis, KV, and Parquet with Docker Compose |
| [`projects/palette-gallery`](projects/palette-gallery/app.vbf.json) | Interactive gallery of Visual Blood's native macOS controls |
| **[`dnvriend/plasma-ui`](https://github.com/dnvriend/plasma-ui)** *(external app)* | Native macOS top-right menu bar companion to [Plasma](https://github.com/dnvriend/plasma) built with `TStatusBarIcon`, `TPieChart`, `TLogViewer`, `TSettingsGroup`, `TTimer`, `TProcessRunner`, and `menu_bar_only` (`LSUIElement`) |

More details in **[`docs/examples.md`](docs/examples.md)**.

---

## Documentation

- **[Component Catalog (`docs/components.md`)](docs/components.md)** — all 164 visual & non-visual components + Standalone Package Reusability Guide
- **[Example Projects (`docs/examples.md`)](docs/examples.md)** — walkthrough of all 12 included `.vbf.json` demos
- **[Architecture (`docs/architecture.md`)](docs/architecture.md)** — workspace layout, zero-overhead opt-in codegen, and MCP parity
- **[Vision & Roadmap (`VISION.md`)](VISION.md)** — long-term goals and epics

---

## Quick Start

```sh
make build        # compile release CLI, drivers staticlib, and native macOS GUI
make test         # run all 117 Blood unit, core, CLI, and headless GUI tests
make dist         # sign and package dist/visual-blood and dist/VisualBlood.app
make run-gui      # launch native macOS VisualBlood.app
make media-stills # regenerate canonical Bloodshot hero, architecture, workspace, palette & OG PNGs
```

### AI Agent / MCP Control Plane

```sh
./dist/visual-blood mcp projects/enterprise-ai-workflow/app.vbf.json
make ai-map       # workspace map, signatures, smells + JSON diagnostics
```

---

## Credits & Blood Ecosystem Appreciation

Visual Blood stands on the shoulders of an extraordinary open-source Blood community. A heartfelt thank-you to **Anomaly** and every single builder whose libraries, drivers, and tools power Visual Blood's component palette, quality gates, and canonical media:

### Core Language, UI & Tooling
| Project | Author / Org | Role in Visual Blood |
|---|---|---|
| **[anomalyco/blood](https://github.com/anomalyco/blood)** | [@anomalyco](https://github.com/anomalyco) | The Blood `0.0.28` systems language, stdlib, compiler, `pkg/sql`, `pkg/http`, `pkg/mcp`, `pkg/otel`, `pkg/grpc`, `pkg/kv`, `pkg/parquet`, `pkg/schedule` |
| **[anomalyco/bloodshot](https://github.com/anomalyco/bloodshot)** | [@anomalyco](https://github.com/anomalyco) | Canonical hero, architecture, workspace, palette & OG social media renderer (`media/bloodshot/main.blood`) |
| **[dnvriend/blood-swift-kit](https://github.com/dnvriend/blood-swift-kit)** | [@dnvriend](https://github.com/dnvriend) | Pure-Blood native macOS SwiftUI bridge powering `VisualBlood.app` |
| **[anveld-dev/bandage](https://github.com/anveld-dev/bandage)** | [@anveld-dev](https://github.com/anveld-dev) | Static architecture, dead-code, unused-dep, and complexity gate (`make quality`) |
| **[TechDev009/awesome-blood](https://github.com/TechDev009/awesome-blood)** | [@TechDev009](https://github.com/TechDev009) | Curated Blood ecosystem index that helped us discover and integrate community packages |

### Data, Search, Vector & OLAP
| Project | Author / Org | Palette Component(s) |
|---|---|---|
| **[0xkernveil/BloodDB](https://github.com/0xkernveil/BloodDB)** | [@0xkernveil](https://github.com/0xkernveil) | `TBloodDB` — versioned, branchable embedded database |
| **[travisjeffery/blood-mysql](https://github.com/travisjeffery/blood-mysql)** | [@travisjeffery](https://github.com/travisjeffery) | `TMysqlConnection` — MariaDB / MySQL driver |
| **[tedin7/blood-mongo](https://github.com/tedin7/blood-mongo)** | [@tedin7](https://github.com/tedin7) | `TMongoConnection` — pure-Blood MongoDB OP_MSG + BSON client |
| **[treyorr/platelet](https://github.com/treyorr/platelet)** | [@treyorr](https://github.com/treyorr) | `TDataFrame` — streaming-first DataFrame & aggregations |
| **[superintelligenceco/hnsw](https://github.com/superintelligenceco/hnsw)** | [@superintelligenceco](https://github.com/superintelligenceco) | `TVectorIndex` — SIMD-accelerated HNSW vector index |
| **[sickerine/sic](https://github.com/sickerine/sic)** | [@sickerine](https://github.com/sickerine) | `TSearchEngine` — Meilisearch-compatible full-text + vector hybrid search |
| **[oorestisime/slaughterhouse](https://github.com/oorestisime/slaughterhouse)** | [@oorestisime](https://github.com/oorestisime) | `TClickHouseConnection` — native ClickHouse client |
| **[adonm/duckblood](https://github.com/adonm/duckblood)** | [@adonm](https://github.com/adonm) | `TOlapEngine` — vectorized columnar SQL OLAP engine |
| **[nicosuave/iceblood](https://github.com/nicosuave/iceblood)** | [@nicosuave](https://github.com/nicosuave) | `TOlapEngine` — Iceberg-native OLAP inspiration & dialect |
| **[adonm/blood-geo](https://github.com/adonm/blood-geo)** | [@adonm](https://github.com/adonm) | `TGeoSpatial` — zero-capability GeoJSON, WKB/WKT, R-Tree & H3 |

### AWS Cloud, Web, Messaging & Realtime
| Project | Author / Org | Palette Component(s) |
|---|---|---|
| **[guizmaii-opensource/blood-aws](https://github.com/guizmaii-opensource/blood-aws)** | [@guizmaii-opensource](https://github.com/guizmaii-opensource) | `TAwsService`, `TAwsS3`, `TAwsDynamoDB`, `TAwsSqs`, `TAwsSns`, `TAwsLambda`, `TAwsEventBridge`, `TAwsBedrock`, `TAwsIamSts`, `TAwsCloudFront`, `TAwsElastiCache` (`v2.0.0`) |
| **[pnocera/nats-blood](https://github.com/pnocera/nats-blood)** | [@pnocera](https://github.com/pnocera) | `TNatsBroker` — Core NATS messaging |
| **[infinitytmbots/mqtt.blood](https://github.com/infinitytmbots/mqtt.blood)** | [@infinitytmbots](https://github.com/infinitytmbots) | `TMqttClient` — MQTT pub/sub broker client |
| **[infinitytmbots/amqp.blood](https://github.com/infinitytmbots/amqp.blood)** | [@infinitytmbots](https://github.com/infinitytmbots) | `TRabbitMqClient` — AMQP / RabbitMQ client |
| **[bl42/graphql-blood](https://github.com/bl42/graphql-blood)** | [@bl42](https://github.com/bl42) | `TGraphQlServer` — effect-based GraphQL server |
| **[bipinrajbhar/bloodgql](https://github.com/bipinrajbhar/bloodgql)** | [@bipinrajbhar](https://github.com/bipinrajbhar) | `TGraphQlServer` — typed GraphQL client |
| **[six-tech/BSignalR](https://github.com/six-tech/BSignalR)** | [@six-tech](https://github.com/six-tech) | `TSignalRHub` — pure-Blood SignalR hub & client |
| **[kllymx/firecrawl-blood](https://github.com/kllymx/firecrawl-blood)** | [@kllymx](https://github.com/kllymx) | `TWebScraper` — web extraction to Markdown & links |
| **[stevepryde/thirtyfour-blood](https://github.com/stevepryde/thirtyfour-blood)** | [@stevepryde](https://github.com/stevepryde) | `TBrowserBot` — headless Chrome / CDP automation |

### EnterpriseAI, Workflows, Mail, Business, Auth & Security
| Project | Author / Org | Palette Component(s) |
|---|---|---|
| **[imranbarbhuiya/systole](https://github.com/imranbarbhuiya/systole)** | [@imranbarbhuiya](https://github.com/imranbarbhuiya) | `TJobQueue` — SQLite-backed durable job queues & workflows |
| **[oieduardorabelo/bloodgraph](https://github.com/oieduardorabelo/bloodgraph)** | [@oieduardorabelo](https://github.com/oieduardorabelo) | `TWorkflowGraph` — crash-resilient typed workflow graphs |
| **[danieljvdm/dracula](https://github.com/danieljvdm/dracula)** | [@danieljvdm](https://github.com/danieljvdm) | `TAgentRunner` — resumable agent engine with human approval gates |
| **[jamesward/blood-open-responses](https://github.com/jamesward/blood-open-responses)** | [@jamesward](https://github.com/jamesward) | `TLlmClient` — OpenAI Responses API client |
| **[Heman10x-NGU/llama.blood](https://github.com/Heman10x-NGU/llama.blood)** | [@Heman10x-NGU](https://github.com/Heman10x-NGU) | `TLlmClient` — local Metal/CUDA GGUF LLM inference |
| **[jamesward/blood-smtp](https://github.com/jamesward/blood-smtp)** | [@jamesward](https://github.com/jamesward) | `TSmtpMailer` — implicit-TLS SMTP (port 465) with RFC 2047 & in-memory outbox |
| **[simciudev/blood-mail](https://github.com/simciudev/blood-mail)** | [@simciudev](https://github.com/simciudev) | `TMailer` — multi-provider email delivery (SMTP, Resend, SES, Postmark) |
| **[AidenGeunGeun/Vein](https://github.com/AidenGeunGeun/Vein)** | [@AidenGeunGeun](https://github.com/AidenGeunGeun) | `TVoiceRecorder` — fast local macOS audio transcription |
| **[saboorsarem/Blood-Office](https://github.com/saboorsarem/Blood-Office)** | [@saboorsarem](https://github.com/saboorsarem) | `TOfficeDocument` — native DOCX, XLSX & PPTX office engine |
| **[luisfelipeluis49/blood-pdf](https://github.com/luisfelipeluis49/blood-pdf)** | [@luisfelipeluis49](https://github.com/luisfelipeluis49) | `TPdfDocument` — browserless HTML/CSS to PDF |
| **[Markgatcha/btmpl](https://github.com/Markgatcha/btmpl)** | [@Markgatcha](https://github.com/Markgatcha) | `TTemplateEngine` — Jinja2-compatible template engine |
| **[NusretOzates/blood-pyeval](https://github.com/NusretOzates/blood-pyeval)** | [@NusretOzates](https://github.com/NusretOzates) | `TScriptSandbox` — zero-capability sandboxed expression evaluator |
| **[jamesward/blood-feed](https://github.com/jamesward/blood-feed)** | [@jamesward](https://github.com/jamesward) | `TRssFeed` — RSS & Atom feed parser |
| **[dallas-ng/bsoup](https://github.com/dallas-ng/bsoup)** | [@dallas-ng](https://github.com/dallas-ng) | `TRssFeed` — broken-HTML & XML parsing |
| **[suwupnil/bld](https://github.com/suwupnil/bld)** | [@suwupnil](https://github.com/suwupnil) | `TArchive` — fast macOS archiver |
| **[baronunread/blood-oath](https://github.com/baronunread/blood-oath)** | [@baronunread](https://github.com/baronunread) | `TAuthProvider` — accounts, sessions, TOTP & passkeys |
| **[amandamartin-dev/blood-authkit](https://github.com/amandamartin-dev/blood-authkit)** | [@amandamartin-dev](https://github.com/amandamartin-dev) | `TAuthProvider` — AuthKit login integration |
| **[MapleTechLabs/maple-blood](https://github.com/MapleTechLabs/maple-blood)** | [@MapleTechLabs](https://github.com/MapleTechLabs) | `TOtelExporter` — OpenTelemetry OTLP instrumentation |
| **[blood-grimoire/scent-of-blood](https://github.com/blood-grimoire/scent-of-blood)** | [@blood-grimoire](https://github.com/blood-grimoire) | `TSecretScanner` — `caps: [.Stdio]` zero-exfiltration, zero-echo secret sniffer |
