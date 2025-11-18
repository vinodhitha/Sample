# Vehicle Telemetry Visualization System

## Overview
MVP system that ingests vehicle telemetry (Speed, Battery Level, GPS) and visualizes it for fleet operators.

## Architecture
- **ingest-service**: HTTP API for receiving telemetry from vehicles
- **api**: REST API for querying vehicle data and history
- **dashboard**: Web UI for fleet operators (map + charts)
- **worker**: Queue processor (placeholder for future)
- **realtime**: WebSocket service for live updates (placeholder for future)

## Quick Start

### Prerequisites
- Node.js 18+ and npm
- Docker and Docker Compose (optional, for containerized deployment)

### Run Locally

1. **Install dependencies**
```powershell
cd ingest-service; npm install; cd ..
cd api; npm install; cd ..
```

2. **Start services**
```powershell
# Terminal 1 - Ingest service
cd ingest-service
npm start

# Terminal 2 - API service
cd api
npm start

# Terminal 3 - Dashboard (serve static files)
cd dashboard
npx http-server -p 8080
```

3. **Access**
- Dashboard: http://localhost:8080
- Ingest API: http://localhost:3000
- Query API: http://localhost:3001

### Run with Docker Compose
```powershell
docker-compose -f deploy/docker-compose.yml up --build
```

## API Endpoints

### Ingest Service (port 3000)
- `POST /ingest/telemetry` - Ingest single or batch telemetry messages

### Query API (port 3001)
- `GET /api/vehicles` - List all vehicles with last known status
- `GET /api/vehicles/:id/latest` - Latest telemetry for specific vehicle
- `GET /api/vehicles/:id/trace?from=&to=&limit=` - Historical trace

## Telemetry Message Format
```json
{
  "vehicleId": "V001",
  "timestamp": 1700000000000,
  "lat": 37.7749,
  "lon": -122.4194,
  "speedKph": 65.5,
  "batteryPct": 78,
  "seq": 1234,
  "source": "device-v2"
}
```

## Development Roadmap
- [x] Scaffold repository
- [x] Ingest API with validation
- [x] Basic query API
- [x] Dashboard skeleton
- [ ] PostgreSQL + PostGIS storage
- [ ] Queue worker (Redis/Bull)
- [ ] WebSocket realtime updates
- [ ] Authentication (JWT)
- [ ] Unit & integration tests
- [ ] CI/CD pipeline
- [ ] Kubernetes deployment

## Testing
```powershell
# Send test telemetry
curl -X POST http://localhost:3000/ingest/telemetry `
  -H "Content-Type: application/json" `
  -d '{\"vehicleId\":\"V001\",\"timestamp\":1700000000000,\"lat\":37.7749,\"lon\":-122.4194,\"speedKph\":65.5,\"batteryPct\":78}'

# Query vehicles
curl http://localhost:3001/api/vehicles
```

## License
MIT
