# Worker Service (Placeholder)

This directory will contain the queue worker service that:
- Consumes telemetry messages from Redis/Kafka queue
- Validates and enriches messages
- Writes to PostgreSQL/TimescaleDB
- Publishes to realtime WebSocket channels

## Planned Implementation

### Dependencies
- Redis/Bull for queue processing
- PostgreSQL client (pg)
- WebSocket client for realtime publishing

### Key Files (to be created)
- `index.js` - Worker main entry point
- `processor.js` - Message processing logic
- `db.js` - Database connection and writes
- `package.json` - Dependencies
- `Dockerfile` - Container image

### Processing Flow
1. Pull messages from queue
2. Deduplicate by vehicleId + seq/timestamp
3. Validate against schema
4. Write to timeseries table
5. Archive raw message to blob storage
6. Publish to WebSocket channel for realtime subscribers
7. Emit metrics (processed count, lag, errors)

## Next Steps
1. Set up PostgreSQL with PostGIS extension
2. Create database schema and migrations
3. Implement Bull queue consumer
4. Add deduplication logic
5. Connect to realtime service
