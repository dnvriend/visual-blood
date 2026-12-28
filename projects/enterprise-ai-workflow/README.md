# Enterprise AI Workflow & Approval Console

Demonstrates Visual Blood's **Phase 3 EnterpriseAI & Messaging** palette components working together in one native macOS app:

- **`TJobQueue`** (`systole`) — durable SQLite-backed background job queue bound to `TDataGrid`
- **`TWorkflowGraph`** (`bloodgraph`) — crash-resilient workflow checkpoints
- **`TAgentRunner`** (`dracula`) — resumable agent sessions with explicit human approval gates
- **`TSmtpMailer`** (`jamesward/blood-smtp`) — implicit-TLS SMTP (port 465) with header-injection-safe address validation and outbox queuing
- **`TNatsBroker`** (`nats-blood`) — pub/sub event broadcast on `workflow.events`

Open `projects/enterprise-ai-workflow/app.vbf.json` in Visual Blood (**File → Open Project**) and press **Run (`⌘R`)** to build and launch.
