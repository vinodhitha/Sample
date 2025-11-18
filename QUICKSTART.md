# Quick Start Guide

## Prerequisites Installation

### Install Node.js
1. Download Node.js 18+ from https://nodejs.org/
2. Run installer and restart terminal
3. Verify: `node --version` and `npm --version`

### Install Docker Desktop (Optional)
1. Download from https://www.docker.com/products/docker-desktop/
2. Run installer and restart
3. Verify: `docker --version`

## Option 1: Run with Node.js (Recommended for Development)

### 1. Install dependencies
```powershell
# Install ingest service dependencies
cd ingest-service
npm install
cd ..

# Install API service dependencies
cd api
npm install
cd ..

# Install dashboard dependencies (optional, for local server)
cd dashboard
npm install
cd ..
```

### 2. Start services (3 separate terminals)

**Terminal 1 - Ingest Service:**
```powershell
cd ingest-service
npm start
```
Service will start on http://localhost:3000

**Terminal 2 - API Service:**
```powershell
cd api
npm start
```
Service will start on http://localhost:3001

**Terminal 3 - Dashboard:**
```powershell
cd dashboard
npm start
```
Dashboard will open on http://localhost:8080

### 3. Test with sample data

**Send test telemetry (PowerShell):**
```powershell
# Single message
Invoke-RestMethod -Uri http://localhost:3000/ingest/telemetry `
  -Method POST `
  -ContentType "application/json" `
  -Body '{"vehicleId":"V001","timestamp":1700000000000,"lat":37.7749,"lon":-122.4194,"speedKph":65.5,"batteryPct":78}'

# Batch of 3 vehicles
Invoke-RestMethod -Uri http://localhost:3000/ingest/telemetry `
  -Method POST `
  -ContentType "application/json" `
  -Body '[
    {"vehicleId":"V001","timestamp":1700000000000,"lat":37.7749,"lon":-122.4194,"speedKph":65.5,"batteryPct":78},
    {"vehicleId":"V002","timestamp":1700000001000,"lat":37.7849,"lon":-122.4094,"speedKph":45.2,"batteryPct":92},
    {"vehicleId":"V003","timestamp":1700000002000,"lat":37.7649,"lon":-122.4294,"speedKph":30.0,"batteryPct":15}
  ]'

# Query vehicles
Invoke-RestMethod -Uri http://localhost:3001/api/vehicles
```

**View Dashboard:**
Open http://localhost:8080 in your browser to see the fleet map.

## Option 2: Run with Docker Compose (Production-like)

### 1. Build and start all services
```powershell
cd deploy
docker-compose up --build
```

### 2. Access services
- Dashboard: http://localhost:8080
- Ingest API: http://localhost:3000
- Query API: http://localhost:3001

### 3. Stop services
```powershell
docker-compose down
```

## Testing Scenarios

### Scenario 1: Single Vehicle Journey
```powershell
# Send sequential updates for V001 moving through city
$baseTime = [DateTimeOffset]::UtcNow.ToUnixTimeMilliseconds()
$locations = @(
    @{lat=37.7749; lon=-122.4194; speed=65.5; battery=78},
    @{lat=37.7799; lon=-122.4144; speed=70.2; battery=77},
    @{lat=37.7849; lon=-122.4094; speed=55.8; battery=76},
    @{lat=37.7899; lon=-122.4044; speed=48.3; battery=75}
)

$i = 0
foreach ($loc in $locations) {
    $body = @{
        vehicleId = "V001"
        timestamp = $baseTime + ($i * 60000)  # 1 minute apart
        lat = $loc.lat
        lon = $loc.lon
        speedKph = $loc.speed
        batteryPct = $loc.battery
    } | ConvertTo-Json

    Invoke-RestMethod -Uri http://localhost:3000/ingest/telemetry `
      -Method POST `
      -ContentType "application/json" `
      -Body $body
    
    Write-Host "Sent update $i for V001"
    $i++
    Start-Sleep -Seconds 2
}
```

### Scenario 2: Fleet Simulation (Multiple Vehicles)
```powershell
# Simulate 5 vehicles with random data
1..5 | ForEach-Object {
    $vid = "V{0:D3}" -f $_
    $body = @{
        vehicleId = $vid
        timestamp = [DateTimeOffset]::UtcNow.ToUnixTimeMilliseconds()
        lat = 37.7749 + (Get-Random -Minimum -10 -Maximum 10) / 100
        lon = -122.4194 + (Get-Random -Minimum -10 -Maximum 10) / 100
        speedKph = Get-Random -Minimum 20 -Maximum 100
        batteryPct = Get-Random -Minimum 10 -Maximum 100
    } | ConvertTo-Json

    Invoke-RestMethod -Uri http://localhost:3000/ingest/telemetry `
      -Method POST `
      -ContentType "application/json" `
      -Body $body
    
    Write-Host "Sent telemetry for $vid"
}
```

### Scenario 3: Low Battery Alert
```powershell
# Vehicle with critical battery
$body = @{
    vehicleId = "V999"
    timestamp = [DateTimeOffset]::UtcNow.ToUnixTimeMilliseconds()
    lat = 37.7649
    lon = -122.4294
    speedKph = 15.0
    batteryPct = 8
} | ConvertTo-Json

Invoke-RestMethod -Uri http://localhost:3000/ingest/telemetry `
  -Method POST `
  -ContentType "application/json" `
  -Body $body
```

## API Documentation

### Ingest Endpoints
- `POST /ingest/telemetry` - Ingest telemetry (single or batch)
- `GET /health` - Health check

### Query Endpoints
- `GET /api/vehicles` - List all vehicles with latest status
- `GET /api/vehicles/{id}/latest` - Latest telemetry for vehicle
- `GET /api/vehicles/{id}/trace?from=&to=&limit=` - Historical trace
- `GET /health` - Health check

See `api/swagger.yaml` for full OpenAPI specification.

## Troubleshooting

### Services won't start
- Check if ports 3000, 3001, 8080 are already in use
- Verify Node.js is installed: `node --version`
- Check logs in terminal for error messages

### Dashboard shows "Failed to load vehicles"
- Ensure API service is running on port 3001
- Check browser console for CORS errors
- Verify API health: http://localhost:3001/health

### No vehicles appear on dashboard
- Send test telemetry first (see scenarios above)
- Click Refresh button in dashboard
- Check if data file exists: `data/telemetry.ndjson`

## Next Steps

1. **Add PostgreSQL storage**: Replace NDJSON file with PostgreSQL + PostGIS
2. **Implement worker queue**: Add Redis/Bull for async processing
3. **Add WebSocket realtime**: Implement Socket.IO for live updates
4. **Authentication**: Add JWT auth for API and dashboard
5. **Testing**: Add unit tests and integration tests
6. **Monitoring**: Add Prometheus metrics and Grafana dashboards
7. **CI/CD**: Set up GitHub Actions pipeline

## Project Structure
```
STC/
├── ingest-service/     # Telemetry ingestion API
│   ├── index.js        # Main service
│   ├── package.json    # Dependencies
│   └── Dockerfile      # Container image
├── api/                # Query API
│   ├── index.js        # Main service
│   ├── swagger.yaml    # OpenAPI spec
│   ├── package.json    # Dependencies
│   └── Dockerfile      # Container image
├── dashboard/          # Web UI
│   ├── index.html      # Main page
│   └── package.json    # Dependencies
├── worker/             # Queue processor (placeholder)
├── realtime/           # WebSocket service (placeholder)
├── data/               # Telemetry data storage
├── deploy/             # Deployment configs
│   └── docker-compose.yml
└── README.md           # This file
```
