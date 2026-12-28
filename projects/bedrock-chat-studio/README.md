# Bedrock Chat Studio

Native macOS streaming chatbot example built with Visual Blood's **`TChatView`** visual component bound directly to **`TAwsBedrock`** (`eu.amazon.nova-micro-v1:0` in `eu-central-1`).

## Features
- **AWS Profile Selector**: auto-discovers profiles from `~/.aws/config` & `~/.aws/credentials` (zero profile names hardcoded in `.vbf.json`)
- **Model Selector**: switch live between `eu.amazon.nova-micro-v1:0`, `eu.amazon.nova-lite-v1:0`, and `eu.anthropic.claude-haiku-4-5-20251001-v1:0`
- **Editable System Prompt**: inline `System:` bar with Show/Hide toggle
- **Enter-to-Submit (`enter_to_submit`)**: toggleable in both Object Inspector and live composer bar (`Enter ↵`)
- **Auto-Scroll (`auto_scroll`)**: smoothly follows new messages and incoming streamed tokens to the bottom; toggleable in both Object Inspector and live composer bar (`Auto-scroll`)
- **Streaming Event Handlers**:
  - `on_submit(mut app: App, prompt: str)` — fires when a prompt is submitted
  - `on_stream_token(mut app: App, delta: str)` — fires on every incoming streamed token chunk
  - `on_stream_complete(mut app: App, reply: str)` — fires once when the full response finishes streaming
- **Non-blocking 40ms token streaming loop** (`blood_swift_kit.set_poll_ms(40)` + `std.sys.spawn_io` + `IoChild.read_stdout_within`) with **Stop** and **Clear** controls
