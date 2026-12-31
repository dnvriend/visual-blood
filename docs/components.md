# Visual Blood — Complete Component Palette (164 Components)

Visual Blood ships **164 built-in components** across **16 categories**: **78 native macOS visual controls** (declared in [`pkg/core/src/palette.blood`](../pkg/core/src/palette.blood)) and **86 non-visual capability components** (declared in [`pkg/core/src/registry.blood`](../pkg/core/src/registry.blood)).

All non-visual components use **zero-overhead opt-in codegen**: dependencies, capability ceilings (`caps: [...]`), and runtime helpers are emitted **only** for components placed on a form in the active project.

---

## Visual Controls (77 Controls)

| Category | Count | Components |
|---|---:|---|
| **Standard** | 11 | `TLabel`, `TButton`, `TDestructiveButton`, `TTextField`, `TSecureField`, `TFilterBar`, `TSwitch`, `TBadge`, `TCheckBox`, `TMemo`, `TMarkdown` |
| **Choices** | 7 | `TComboBox`, `TPopUpButton`, `TListBox`, `TOutlineList`, `TRadioGroup`, `TSegmentedControl`, `TMenuButton` |
| **Values** | 5 | `TSlider`, `TStepper`, `TDatePicker`, `TTimePicker`, `TColorPicker` |
| **Display** | 10 | `TProgressBar`, `TGauge`, `TSpinner`, `TSeparator`, `TSymbol`, `TChart`, `TPieChart` (Swift Charts pie/donut with color-coded legend), `TLogViewer` (`NSTextView` monospace severity-highlighted log & error viewer with `⌘F` find), `TImage`, `TEmptyState` |
| **Layout** | 9 | `TTabControl`, `TCard`, `TSettingsGroup` (macOS System Settings grouped rows with left-aligned labels, inset dividers & right-aligned pickers/switches), `TVStack`, `THStack`, `TSplitView`, `TDisclosureGroup`, `TDropZone`, `TFrame` (recursive reusable visual composite component) |
| **Data** | 1 | `TDataGrid` (sortable, selectable table with live `TDataSource` / service binding) |
| **Business** | 1 | `TFormBuilder` (structured printable business form -> text, PDF, or `TPrinter`) |
| **EnterpriseAI** | 1 | `TChatView` (streaming LLM chatbot window bound to `TAwsBedrock` or `TLlmClient`) |
| **Timeline & Media** | 2 | `TTimeline` (After Effects-grade generic multi-track keyframe, span & marker timeline backed by `visual_blood_timeline_ui`), `TDirectorTimeline` (3D-preset alias backed by `visual_blood_timeline_ui`) |
| **3D & Scene** | 4 | `TViewport3D` (Metal 3 `MTKView` v0.10.3: Orbit / `Shift+Drag` Pan / `Option+Drag` & `Shift+Scroll` Dolly, 4x MSAA, `r32Uint` GPU Pick ID, RGB Translate + Rotate-Y Ring gizmos), `TMetalSurface` (raw `CAMetalLayer` host for `bgpu-metal`), `TBgpuViewport` (pure-Blood `bgpu-metal` + WGSL scaffold), `TAssetBrowser3D` (searchable `.glb` asset & preset bin panel) |
| **Audio** | 27 | **13 Takt Atomic**: `TTransportPlay`, `TBpmSwing`, `TBankPage`, `TViewModeZoom`, `TBarClock`, `TTrackRail`, `TStepWaveCanvas`, `TStereoVuMeter`, `TOscilloscope`, `TTrackMixerDeck`, `TStepLockDeck`, `TStudioStatusBar`, `TShortcutBar` · **6 Takt Composite**: `TTransportBar`, `TAudioTimeline`, `TStereoMeterScope`, `TParamFaderDeck`, `TKeyHintBar`, `TTaktWorkbench` · **7 Audacity DAW Atomic** (`visual_blood_daw_ui`): `TAudacityTransport`, `TTrackHeaderRail`, `TWaveformTimeline`, `TDualLevelMeters`, `TEffectRackPanel`, `TSpectrumPlotter`, `TUndoHistoryPanel` · **1 Audacity DAW Composite**: `TAudacityWorkbench` |

---

## Non-Visual Capability Components (86 Components)

### Data (18 Components)
| Component | Backing Package / Engine | Highlights |
|---|---|---|
| `TSqliteConnection` | `pkg/bsqlite` + `pkg/sql/sqlite` | Embedded SQLite 3 database connection |
| `TPostgresConnection` | `pkg/pg` + `pkg/sql/pg` | PostgreSQL wire v3 with TLS & pooling |
| `TMysqlConnection` | `blood-mysql` | MariaDB / MySQL connection |
| `TMongoConnection` | `blood-mongo` | Pure-Blood MongoDB OP_MSG + BSON client |
| `TRedisConnection` | `pkg/redis` + `pkg/cache` | Redis / Valkey RESP2/RESP3 + cache |
| `TKvStore` | `pkg/kv` | Embedded LSM KV store (WAL + SSTables) |
| `TParquetStore` | `pkg/parquet` + `pkg/arrow` | Columnar Parquet/Arrow analytics store |
| `TBloodDB` | `BloodDB` | Versioned, branchable embedded DB with 4.5 KiB snapshots |
| `TDataFrame` | `platelet` | Polars-style CSV/Parquet aggregations -> `TDataGrid` / `TChart` |
| `TVectorIndex` | `hnsw` | SIMD-accelerated HNSW vector index for local RAG |
| `TSearchEngine` | `sic` | Meilisearch-compatible full-text + vector hybrid search |
| `TClickHouseConnection` | `slaughterhouse` | Native ClickHouse OLAP analytics client |
| `TOlapEngine` | `duckblood` / `iceblood` | Vectorized columnar SQL OLAP over Parquet/Iceberg |
| `TGeoSpatial` | `blood-geo` | Pure-Blood (`caps: []`) GeoJSON, WKB/WKT, R-Tree & H3 |
| `TQuery` | Core SQL | Parameterized SQL query bound to SQLite/PG/MySQL |
| `TDataSource` | Core Binding | Reactive binding bridge between queries and UI controls |
| `TRestConnection` | Core REST | Base REST API connection with headers & auth |
| `TRestQuery` | Core REST | Parameterized REST query with master-detail cascades |

### AWS — `blood-aws 2.0.0` & CloudLens (14 Components)
| Component | Service | Highlights |
|---|---|---|
| `TAwsService` | Universal AWS SDK v2.0.0 | Unified client covering all `blood-aws` services |
| `TAwsS3` | Amazon S3 | Pure-Blood SigV4 bucket/object browser, upload & download (`blood-aws v2.0.0`) |
| `TAwsDynamoDB` | Amazon DynamoDB | NoSQL scan/put/get bindable to `TDataGrid` |
| `TAwsSqs` | Amazon SQS | Queue send & receive |
| `TAwsSns` | Amazon SNS | Pub/sub topic notifications |
| `TAwsLambda` | AWS Lambda v2.0.0 | Strict runtime & invocation, **Blood Lambda Extensions**, typed events (7+ sources), and **`baws add otel`** |
| `TAwsEventBridge` | EventBridge + Scheduler | Event bus publishing & scheduled rules |
| `TAwsBedrock` | Amazon Bedrock | Foundation model runtime invocation |
| `TAwsIamSts` | IAM / STS / EC2 | Caller identity, AssumeRole & inventory |
| `TAwsCloudFront` | CloudFront v2.0.0 | **Signed URLs**, **signed cookies** & cache invalidations |
| `TAwsElastiCache` | ElastiCache / MemoryDB v2.0.0 | **IAM auth tokens** for Valkey/Redis TLS clusters |
| `TCloudLensAwsScraper` | CloudLens AWS Collector | Read-only AWS snapshot collector (`cloudlens-collector-aws` · 60+ resource kinds, ACM certs, AWS Health, EKS, CloudWatch & Cost Explorer) |
| `TCloudLensEngine` | CloudLens Engine | Deterministic multicloud Well-Architected evaluator (`cloudlens-engine eval` & `query`) |
| `TAwsSsoAuth` | AWS IAM Identity Center | Zero-secret `~/.aws/config` + `~/.aws/sso/cache` expiry inspector & `aws sso login` trigger |

### Web / MCP & Messaging / Realtime (12 Components)
| Component | Backing Package / Engine | Highlights |
|---|---|---|
| `TMcpServer` | `pkg/mcp` | Embedded agent-first MCP server (stdio or HTTP) |
| `THttpServer` | `pkg/http` | JSON REST server with CORS, `/openapi.json` & `/health` |
| `TRestEndpoint` | Core REST | CRUD route bound to `TDataSource`, `TQuery` or `TUserStore` |
| `TRestClient` | Core REST | HTTP/JSON client with Bearer auth |
| `TGrpcClient` | `pkg/grpc` | HTTP/2 gRPC unary client with TLS |
| `TWebScraper` | `firecrawl-blood` | Web extraction to clean Markdown/text & links |
| `TBrowserBot` | `thirtyfour-blood` | Headless Chrome/CDP automation & screenshots |
| `TNatsBroker` | `nats-blood` | Core NATS pub/sub messaging (port 4222) |
| `TMqttClient` | `mqtt.blood` | MQTT IoT & telemetry client (port 1883/8883) |
| `TRabbitMqClient` | `amqp.blood` | AMQP / RabbitMQ queue client (port 5672/5671) |
| `TGraphQlServer` | `graphql-blood` + `bloodgql` | Effect-based GraphQL server & typed HTTP client |
| `TSignalRHub` | `BSignalR` | Pure-Blood SignalR realtime bidirectional hub |

### Business & Documents (11 Non-Visual + 1 Visual)
| Component | Backing Package / Engine | Highlights |
|---|---|---|
| `TPdfDocument` | `blood-pdf` + `pkg/pdf` | Browserless HTML/CSS -> A4 PDF reports |
| `TOfficeDocument` | `Blood-Office` | Native DOCX, XLSX & PPTX read/write |
| `TTemplateEngine` | `btmpl` | Jinja2-compatible template rendering |
| `TScriptSandbox` | `blood-pyeval` | Zero-capability (`caps: []`) formula & rule evaluator |
| `TRssFeed` | `blood-feed` + `bsoup` | RSS/Atom & HTML/XML feed parser -> `TDataGrid` |
| `TCsvStore` | `pkg/csv` | Typed UTF-8 CSV import/export |
| `TXmlParser` | `pkg/xml` | Pure-Blood XML & `camt.053` bank statement import |
| `TDecimal` | `pkg/decimal` | Exact fixed-point currency math (`nl-NL` / `en-US`) |
| `TFileWatcher` | `pkg/watch` | Directory watcher for auto-import pipelines |
| `TArchive` | `pkg/zip` + `pkg/tar` + `bld` | Backup/restore `.zip` and `.tar.gz` bundles |
| `TPrinter` | macOS CUPS (`lp`/`lpstat`) | Direct printing of forms, tables & PDFs |

### Audio & DAW Engines (5 Components)
| Component | Backing Package / Engine | Caps | Highlights |
|---|---|---|---|
| `TAudioEngine` | `visual_blood_audio_engine` (`pkg/audio_engine`) | `[.Fs, .Env, .Scheduler]` | Real-time macOS CoreAudio + 10-voice synth, stereo delay/reverb/DJ filter FX bus, polyrhythmic sequencer, `.flac` bounce & `.toml` persistence |
| `TAudioProject` | `visual_blood_audio_store` (`pkg/audio_store`) | `[.Fs, .Clock, .Stdio]` *(pure APIs `[]`)* | Audacity-style SQLite `.vba`/`.aup3` block-file store (`65,536`-sample blocks + 2-level mipmaps), 19 NLE operations, CoW undo/redo, crash-recovery journal & `.txt`/`.srt` labels |
| `TAudioDspRack` | `visual_blood_audio_dsp` (`pkg/audio_dsp`) | `[]` | 100% pure-Blood radix-2 FFT/STFT spectrogram, 27 Audacity DSP effects, 6 signal generators, LUFS/clip/silence analyzers & real-time stereo `EffectRack` |
| `TAudioIoEngine` | `visual_blood_audio_io` (`pkg/audio_io`) | `[.Fs, .Env, .Scheduler]` | CoreAudio HAL device enum, lock-free full-duplex `AudioQueue` playback/recording, Apple `ExtAudioFile` (WAV/AIFF/CAF/M4A/MP3/ALAC) + pure-Blood FLAC streaming, TPDF dither & `TransportMixer` |
| `TAudioRecorder` | `visual_blood_audio_io` (`pkg/audio_io`) | `[.Fs, .Env, .Scheduler]` | Reusable macOS microphone capture (`CaptureDevice`) with lock-free peak metering, input monitoring & `Null`/`Mock` CI test backends |

### Timeline & Media / 3D & Scene (3 Non-Visual + 6 Visual)
| Component | Backing Package / Engine | Caps | Highlights |
|---|---|---|---|
| `TAudioTimelineSync` | `blood-swift-kit` v0.10.3 `AVAudioPlayer` | `[]` | Timeline-synced native macOS audio playback (`audio_sync_load` / `play` / `pause` / `seek` / `set_volume` / `time` / `stop`) |
| `TScene3DDirector` | `visual_blood_scene3d` (`pkg/scene3d`) + `visual_blood_timeline_ui` + `blood-swift-kit` v0.10.3 | `[.Fs, .Clock]` | Full 3D scene director binding `TViewport3D`, `TTimeline`, `StageObstacleGrid` clipping gate, `scene_brief.v1.json`, and `scene_to_timeline` adapter |
| `TGlbLoader` | `visual_blood_scene3d` (`pkg/scene3d`) | `[.Fs]` | Lightweight standalone glTF 2.0 / `.glb` mesh & Linear Blend Skinning loader for simple 3D viewers without a timeline |

### EnterpriseAI, Auth, Observability & macOS (23 Components)
- **EnterpriseAI (9)**: `TScheduler` (`pkg/schedule`), `TSwarmBus`, `TMailer` (`blood-mail`), `TSmtpMailer` (`jamesward/blood-smtp`, implicit-TLS port 465 + outbox), `TLlmClient` (`blood-open-responses` + `llama.blood`), `TVoiceRecorder` (`Vein`), `TJobQueue` (`systole`), `TWorkflowGraph` (`bloodgraph`), `TAgentRunner` (`dracula` with human approval gates)
- **Auth (3)**: `TUserStore`, `TAuthMiddleware`, `TAuthProvider` (`blood-oath` + `blood-authkit`)
- **Observability (4)**: `TLogger` (Loki-ready JSONL), `TOtelExporter` (`pkg/otel` + `maple-blood`), `TSecretScanner` (`blood-grimoire/scent-of-blood` — zero-exfiltration, zero-echo secret sniffer reporting only `line/kind/col`, bindable to `TDataGrid`), `TKubeArgoClient` (strictly read-only `kubectl get`/`top`, ArgoCD `applications.argoproj.io` & `cert-manager` `certificates.cert-manager.io` health inspector)
- **macOS (7)**: `TMainMenu` (native macOS menu bar items), `TStatusBarIcon` (`BloodSwiftKit v0.17.1` single, multi-slot `Window.status_items` & multi-layer composite `widget_layers` `NSStatusItem` with pre-rasterized Retina `pie`/`donut`/`sparkline`/`dual_sparkline`/`bars`/`dual_label`/`battery`/`dot`/`symbol`/`tachometer`/`network_arrows` widgets, live title, right-click menu & lazy click-to-open `NSPopover` + `LSUIElement` menu-bar-only mode), `TAlertNotifier` (`BloodSwiftKit v0.17.1` Notification Center banners with foreground delegate, named system alarm sounds & floating Prio-1 alert popups), `TMacTelemetry` (`BloodSwiftKit v0.17.1` background zero-stall Apple Silicon IOHID/IOReport/NVMe SMART/CoreWLAN/Bluetooth/`proc_pid_rusage` telemetry FFI, opt-in public IP via `mac_set_public_ip_enabled` & `SMAppService` Launch at Login), `TExtensionHost` (`BloodSwiftKit v0.17.1` async-first `bloodstats.extension.v1` local extension discovery, config persistence, non-blocking off-thread scraper/action CLI execution via `ext_spawn_scraper_async` / `ext_spawn_action_async` / `ext_take_async_result` with `BLOODSTATS_ASYNC=1` & async macOS app launch via `ext_open_app_async`), `TTimer` (periodic live-refresh poll timer), `TProcessRunner` (`BloodSwiftKit v0.17.1` universal non-blocking CLI runner emitted in every GUI app via `rad_spawn_async` / `rad_spawn_async_env` / `rad_take_async_result` / `rad_parse_async_done` / `rad_open_url_async` delivering `async_exec_done` as `exit_code|tag` with Finder-safe `PATH`/`HOME` discovery; legacy sync `rad_exec_cli` / `rad_exec_cli_env` for CLI tests only — never call on GUI event loops)

---

## Reusability Guide: Standalone Audio & DAW Packages

Visual Blood's Audacity DAW stack is architected as **4 completely independent, zero-circular-dependency Blood packages** under `pkg/`. Every package can be dropped into a Visual Blood form via its corresponding component **or** imported directly into any external Blood CLI, server, or GUI application:

| Package | Path | Capabilities | External Deps | Standalone Use Cases |
|---|---|---|---|---|
| `visual_blood_audio_store` | `pkg/audio_store` | `[.Fs, .Clock, .Stdio]` *(pure NLE/block/history APIs need `[]`)* | `bsqlite` (`.Blood`) | Non-linear track/clip/label/envelope DOM, `65,536`-sample blocks + 2-level peak mipmaps, 19 NLE edits, CoW undo/redo, SQLite `.vba`/`.aup3` persistence & crash journal |
| `visual_blood_audio_dsp` | `pkg/audio_dsp` | `[]` | None | Radix-2 FFT/IFFT, STFT spectrograms (Linear/Log/Mel + Roseus/Classic/Grayscale), 27 Audacity DSP effects, 6 generators, LUFS/clip/silence analyzers, `EffectRack` |
| `visual_blood_audio_io` | `pkg/audio_io` | `[.Fs, .Env, .Scheduler]` | `flac` (`.Blood`) + macOS `AudioToolbox`/`CoreAudio`/`CoreFoundation` | CoreAudio device enum, full-duplex playback & mic capture (`Live`/`Null`/`Mock`), streaming WAV/FLAC/AIFF/CAF/M4A/MP3 codecs, TPDF dither, `TransportMixer` |
| `visual_blood_daw_ui` | `pkg/daw_ui` | `[]` | None | 7 atomic DAW canvas renderers (`TAudacityTransport`, `TTrackHeaderRail`, `TWaveformTimeline`, `TDualLevelMeters`, `TEffectRackPanel`, `TSpectrumPlotter`, `TUndoHistoryPanel`) + unified mouse/scroll/pinch/key workbench dispatcher |
| `visual_blood_timeline_ui` | `pkg/timeline_ui` | `[]` | None | Generic After Effects-grade timeline engine (sticky Time Ruler, pinned rows, collapsible layers & subtracks, ruler-only scrub, diamond keyframes, trimmable spans, scrollbars & pinch zoom) with zero 3D or audio dependencies |
| `visual_blood_scene3d` | `pkg/scene3d` | `[]` | `visual_blood_timeline_ui` (`[]`) | Series-agnostic pure-Blood 3D engine: glTF 2.0 / `.glb` + LBS skinning + `Head` bone mounting, scene graph, `C²` Catmull-Rom splines, gizmo & overlay meshes, `StageObstacleGrid` clipping detector, `CameraController`, flat Metal 3 render packets, `scene_brief.v1.json`, and `scene_to_timeline` adapter |

### Importing Any Package Standalone (`package.blood`)

```blood
Package {
    name: "my_audio_tool"
    version: "0.1.0"
    src: "src"
    caps: [.Fs, .Env, .Scheduler]
    deps: [
        // Pick only the package(s) you need — zero cross-package coupling:
        Dep { name: "visual_blood_audio_dsp",   source: .Path("/Users/dennisvriend/projects/visual-blood/pkg/audio_dsp"),   caps: [] }
        Dep { name: "visual_blood_audio_io",    source: .Path("/Users/dennisvriend/projects/visual-blood/pkg/audio_io"),    caps: [.Fs, .Env, .Scheduler] }
        // Optional: add visual_blood_audio_store (caps: [.Fs, .Clock, .Stdio]) or visual_blood_daw_ui (caps: [])
    ]
}
```

See [`projects/audacity-studio/README.md`](../projects/audacity-studio/README.md) for per-package import snippets and a complete `TFrame`-composed multi-track DAW reference project.
