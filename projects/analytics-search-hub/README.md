# OLAP, Hybrid Search & Geospatial Hub

Demonstrates Visual Blood's **Search, Vector & OLAP Data** components bound directly to native `TDataGrid`, `TChart`, and `TFilterBar`:

- **`TOlapEngine`** (`duckblood` / `iceblood`) — vectorized Parquet/Iceberg SQL queries feeding both `TDataGrid` and `TChart`
- **`TClickHouseConnection`** (`slaughterhouse`) — ClickHouse analytics queries
- **`TSearchEngine`** (`sic`) — Meilisearch-compatible full-text + vector hybrid search
- **`TVectorIndex`** (`hnsw`) — local SIMD HNSW vector index
- **`TGeoSpatial`** (`blood-geo`) — pure-Blood GeoJSON and bounding-box spatial queries

Open `projects/analytics-search-hub/app.vbf.json` in Visual Blood (**File → Open Project**) and press **Run (`⌘R`)**.
