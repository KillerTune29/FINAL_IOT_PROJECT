<!-- Copilot / AI agent instructions for this repository -->
# Repository AI Helper: Quick Guide

This project is a small Flask-based Smart Home backend. These instructions are intended to make AI coding agents immediately productive by documenting architecture, conventions, and concrete examples.

## Big picture
- Single-process Flask API server (`flask_server.py`) that exposes a small REST surface for logging commands and sensor events.
- Persistence is a local SQLite database file (`smart_home.db` by default). Database operations are implemented in `database.py` (also a near-duplicate minimal version appears in `flask_server.py`).
- The server is intended for development / demo use: it runs with `app.run(debug=True)` on `0.0.0.0:5000`.

## Key files
- `flask_server.py`: HTTP API endpoints, CORS enabled, lightweight request validation, and an embedded `SmartHomeDatabase` class (note duplication).
- `database.py`: more fully featured `SmartHomeDatabase` with utility and statistics methods and example CLI usage.

## API surface (examples)
- `POST /api/command` — body: `{ "command": "open lock", "source": "web" }`
- `POST /api/sensor` — body: `{ "sensor_name": "IR", "event_type": "detected", "details": "..." }`
- `GET /api/commands?limit=50`
- `GET /api/sensors?limit=50`
- `GET /api/statistics`
- `POST /api/clear` — body: `{ "days": 30 }` (stubbed in `flask_server.py`, implemented as `clear_old_logs` in `database.py`)

## Project-specific conventions & patterns
- Timestamps use string format `%Y-%m-%d %H:%M:%S` consistently across DB and API.
- Sensor names are short literals like `IR` and `LDR` and event types include `detected`, `cleared`, `daytime`, `nighttime`.
- Command `source` values observed: `web`, `voice`, `manual`.
- DB access uses `sqlite3` connections opened/closed per method (no connection pool). Keep single-call transactions small and commit/close promptly.

## Developer workflows (how to run & debug)
- Start the API server (development):
  - `python flask_server.py`
  - Server logs print to stdout and the API runs at `http://localhost:5000`.
- Inspect or reset the DB: the file `smart_home.db` lives in the same working directory; remove it to recreate schema on next start.
- Quick manual test using `curl` or Postman against the endpoints above.

## Integration points & things agents should know before editing
- There is duplicated `SmartHomeDatabase` code in `flask_server.py` and `database.py`. Preferred approach:
  - Consolidate logic into `database.py` and import it from `flask_server.py` when refactoring.
  - Preserve public method names used by the server (`log_command`, `log_sensor_event`, `get_command_history`, `get_sensor_history`, `get_command_statistics`, `get_sensor_statistics`, `clear_old_logs`).
- Be careful when changing timestamp formats or SQL schema — tests / clients expect the current string format.

## Common automated tasks an AI agent might perform
- Add endpoint parameter validation: follow the lightweight pattern in existing endpoints (return JSON `{error: ...}` and proper HTTP status codes).
- Implement `/api/clear` by calling `SmartHomeDatabase.clear_old_logs(days)` from `database.py` and return deleted counts.
- When adding features that change DB schema, include a migration or clear instructions to delete `smart_home.db` to regenerate tables.

## Safety notes & small gotchas
- The server runs with `debug=True`; do not enable this in production.
- SQLite concurrency: code opens a new connection per request — avoid long-running transactions.
- Error handling is minimal; preserve existing JSON error responses when updating endpoints to avoid breaking clients.

## What to do if tests or runtime errors appear
- Re-run the server to reproduce: `python flask_server.py` and check stack traces printed to console.
- For DB schema issues, delete `smart_home.db` and restart to reinitialize schema.

If anything above is unclear or you want extra conventions added (examples of desired tests, preferred refactor targets, or a sample integration test), tell me what to include and I will iterate.
