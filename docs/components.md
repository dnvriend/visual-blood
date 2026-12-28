# Visual Blood — Complete Component Palette (108 Components)

Visual Blood ships **108 built-in components** across **13 categories**: **40 native macOS visual controls** (declared in [`pkg/core/src/palette.blood`](../pkg/core/src/palette.blood)) and **68 non-visual capability components** (declared in [`pkg/core/src/registry.blood`](../pkg/core/src/registry.blood)).

All non-visual components use **zero-overhead opt-in codegen**: dependencies, capability ceilings (`caps: [...]`), and runtime helpers are emitted **only** for components placed on a form in the active project.

---

## Visual Controls (40 Controls)

| Category | Count | Components |
|---|---:|---|
| **Standard** | 11 | `TLabel`, `TButton`, `TDestructiveButton`, `TTextField`, `TSecureField`, `TFilterBar`, `TSwitch`, `TBadge`, `TCheckBox`, `TMemo`, `TMarkdown` |
| **Choices** | 7 | `TComboBox`, `TPopUpButton`, `TListBox`, `TOutlineList`, `TRadioGroup`, `TSegmentedControl`, `TMenuButton` |
| **Values** | 5 | `TSlider`, `TStepper`, `TDatePicker`, `TTimePicker`, `TColorPicker` |
| **Display** | 8 | `TProgressBar`, `TGauge`, `TSpinner`, `TSeparator`, `TSymbol`, `TChart`, `TImage`, `TEmptyState` |
| **Layout** | 8 | `TTabControl`, `TCard`, `TVStack`, `THStack`, `TSplitView`, `TDisclosureGroup`, `TDropZone`, `TFrame` (recursive reusable visual composite component) |
| **Data** | 1 | `TDataGrid` (sortable, selectable table with live `TDataSource` / service binding) |
| **Business** | 1 | `TFormBuilder` (structured printable business form -> text, PDF, or `TPrinter`) |
| **Audio** | 19 | **13 Atomic**: `TTransportPlay`, `TBpmSwing`, `TBankPage`, `TViewModeZoom`, `TBarClock`, `TTrackRail`, `TStepWaveCanvas`, `TStereoVuMeter`, `TOscilloscope`, `TTrackMixerDeck`, `TStepLockDeck`, `TStudioStatusBar`, `TShortcutBar` · **6 Composite**: `TTransportBar`, `TAudioTimeline`, `TStereoMeterScope`, `TParamFaderDeck`, `TKeyHintBar`, `TTaktWorkbench` |

---

## Non-Visual Capability Components (68 Components)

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

### AWS — `blood-aws 1.5.0` (11 Components)
| Component | Service | Highlights |
|---|---|---|
| `TAwsService` | Universal AWS SDK v1.5.0 | Unified client covering all `blood-aws` services |
| `TAwsS3` | Amazon S3 | Pure-Blood SigV4 bucket/object browser, upload & download |
| `TAwsDynamoDB` | Amazon DynamoDB | NoSQL scan/put/get bindable to `TDataGrid` |
| `TAwsSqs` | Amazon SQS | Queue send & receive |
| `TAwsSns` | Amazon SNS | Pub/sub topic notifications |
| `TAwsLambda` | AWS Lambda v1.5.0 | Invocation, **Blood Lambda Extensions**, typed events (7+ sources), and **`baws add otel`** |
| `TAwsEventBridge` | EventBridge + Scheduler | Event bus publishing & scheduled rules |
| `TAwsBedrock` | Amazon Bedrock | Foundation model runtime invocation |
| `TAwsIamSts` | IAM / STS / EC2 | Caller identity, AssumeRole & inventory |
| `TAwsCloudFront` | CloudFront v1.5.0 | **Signed URLs**, **signed cookies** & cache invalidations |
| `TAwsElastiCache` | ElastiCache / MemoryDB v1.5.0 | **IAM auth tokens** for Valkey/Redis TLS clusters |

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

### EnterpriseAI, Auth, Observability & macOS (15 Components)
- **EnterpriseAI (9)**: `TScheduler` (`pkg/schedule`), `TSwarmBus`, `TMailer` (`blood-mail`), `TSmtpMailer` (`jamesward/blood-smtp`, implicit-TLS port 465 + outbox), `TLlmClient` (`blood-open-responses` + `llama.blood`), `TVoiceRecorder` (`Vein`), `TJobQueue` (`systole`), `TWorkflowGraph` (`bloodgraph`), `TAgentRunner` (`dracula` with human approval gates)
- **Auth (3)**: `TUserStore`, `TAuthMiddleware`, `TAuthProvider` (`blood-oath` + `blood-authkit`)
- **Observability (3)**: `TLogger` (Loki-ready JSONL), `TOtelExporter` (`pkg/otel` + `maple-blood`), `TSecretScanner` (`blood-grimoire/scent-of-blood` — zero-exfiltration, zero-echo secret sniffer reporting only `line/kind/col`, bindable to `TDataGrid`)
- **macOS (1)**: `TMainMenu` (native macOS menu bar items)
