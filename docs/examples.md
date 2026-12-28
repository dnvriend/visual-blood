# Visual Blood — Example Projects

All example projects live under [`projects/`](../projects/) and can be opened directly in Visual Blood via **File → Open Project** (or driven live over MCP with `visual-blood mcp <path>/app.vbf.json`).

| Project | Path | Focus & Featured Components |
|---|---|---|
| **Audacity Studio** | [`projects/audacity-studio/app.vbf.json`](../projects/audacity-studio/app.vbf.json) | Composable multi-track Audacity-style DAW using `TFrame` sub-frames (`TAudacityTransport`, `TDualLevelMeters`, `TTrackHeaderRail`, `TWaveformTimeline`, `TEffectRackPanel`, `TSpectrumPlotter`, `TUndoHistoryPanel`) bound to `TAudioProject`, `TAudioDspRack`, `TAudioIoEngine`, and `TAudioRecorder` ([README](../projects/audacity-studio/README.md)). |
| **Takt Studio** | [`projects/takt-studio/app.vbf.json`](../projects/takt-studio/app.vbf.json) | Polyrhythmic groovebox & waveform workbench composed from 13 atomic Audio UI controls in 5 `TFrame` sub-frames bound to `TAudioEngine` ([README](../projects/takt-studio/README.md)). |
| **Bedrock Chat Studio** | [`projects/bedrock-chat-studio/app.vbf.json`](../projects/bedrock-chat-studio/app.vbf.json) | Streaming native macOS LLM chat studio pairing `TChatView` with `TAwsBedrock`. |
| **Palette Gallery** | [`projects/palette-gallery/app.vbf.json`](../projects/palette-gallery/app.vbf.json) | Showcases native macOS controls across Standard, Choices, Values, and Display categories. |
| **AWS S3 Explorer** | [`projects/aws-s3-explorer/app.vbf.json`](../projects/aws-s3-explorer/app.vbf.json) | Multi-form pure-Blood S3 browser (`TAwsS3`, AWS profile picker, folder navigation, inline image/text preview modal, upload/download). |
| **JSONPlaceholder Explorer** | [`projects/jsonplaceholder-explorer/app.vbf.json`](../projects/jsonplaceholder-explorer/app.vbf.json) | 3-level live REST master-detail cascade (`TRestConnection`, `TRestQuery`, `TDataSource`, `TDataGrid`, `TFilterBar`). |
| **REST Auth Server** | [`projects/rest-auth-server/app.vbf.json`](../projects/rest-auth-server/app.vbf.json) | Full-stack JSON REST API + SQLite `TUserStore` + `TAuthMiddleware` + OpenAPI 3.1 + JSONL logging. |
| **Polyglot Data Server** | [`projects/polyglot-data-server/app.vbf.json`](../projects/polyglot-data-server/app.vbf.json) | Multi-database server combining SQLite, PostgreSQL, MariaDB/MySQL, MongoDB, Redis, KV, and Parquet with Docker Compose. |
| **Enterprise AI Workflow** | [`projects/enterprise-ai-workflow/app.vbf.json`](../projects/enterprise-ai-workflow/app.vbf.json) | Durable `TJobQueue` (`systole`), `TWorkflowGraph` (`bloodgraph`), `TAgentRunner` (`dracula` approval gates), `TNatsBroker`, and `TSmtpMailer` (`jamesward/blood-smtp`, port 465 implicit TLS). |
| **Analytics & Search Hub** | [`projects/analytics-search-hub/app.vbf.json`](../projects/analytics-search-hub/app.vbf.json) | `TOlapEngine` (`duckblood`), `TClickHouseConnection`, `TSearchEngine` (`sic`), `TVectorIndex` (`hnsw`), and `TGeoSpatial` bound to `TDataGrid` & `TChart`. |
| **AWS 1.5.0 Cloud Studio** | [`projects/aws-cloud-studio/app.vbf.json`](../projects/aws-cloud-studio/app.vbf.json) | `blood-aws 1.5.0` (`TAwsCloudFront` signed URLs/cookies, `TAwsElastiCache` IAM tokens, `TAwsLambda` Extensions + OTel) plus `TOfficeDocument`, `TTemplateEngine`, `TScriptSandbox`, and `TRssFeed`. |

## Quick Launch

```sh
# Build and open the native macOS IDE
make run-gui

# Or drive any example project from an AI agent over stdio MCP
./dist/visual-blood mcp projects/audacity-studio/app.vbf.json
./dist/visual-blood mcp projects/enterprise-ai-workflow/app.vbf.json
```
