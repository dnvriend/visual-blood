# Polyglot Data Server (Visual Blood RAD Example)

Full-stack polyglot REST server + native macOS RAD form combining **PostgreSQL 16**, **MariaDB 11**, **Redis 7**, **MongoDB 7**, **SQLite Bearer Auth + RBAC**, **Prometheus `/metrics`** (CPU, RAM, load average, request durations), and **Loki JSONL** logging.

## Quick Start

1. Start all 4 Docker databases:
   ```sh
   docker compose up -d
   ```
2. Open `app.vbf.json` in **Visual Blood** and click **Compile & Run CLI REST Server** (`server.rack`) to compile and launch on `http://127.0.0.1:8090`.
3. Endpoints:
   - `GET /health` · `GET /openapi.json` · `GET /metrics`
   - `POST /auth/register` · `POST /auth/login` · `GET /auth/me` · `POST /auth/logout`
   - `GET /api/orders` (PostgreSQL 16, Bearer)
   - `GET /api/customers` (MariaDB 11, Bearer)
   - `GET|POST /api/cache` (Redis 7, Bearer)
   - `GET|POST /api/events` (MongoDB 7, Bearer)
   - `GET /api/users` (SQLite UserStore, `role:admin`)
