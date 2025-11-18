# Sample Telemetry Data

This directory contains sample telemetry messages for testing.

## Generate Sample Data

```powershell
# Send single telemetry message
curl -X POST http://localhost:3000/ingest/telemetry `
  -H "Content-Type: application/json" `
  -d '{\"vehicleId\":\"V001\",\"timestamp\":1700000000000,\"lat\":37.7749,\"lon\":-122.4194,\"speedKph\":65.5,\"batteryPct\":78,\"source\":\"test\"}'

# Send batch of messages
curl -X POST http://localhost:3000/ingest/telemetry `
  -H "Content-Type: application/json" `
  -d '[{\"vehicleId\":\"V001\",\"timestamp\":1700000000000,\"lat\":37.7749,\"lon\":-122.4194,\"speedKph\":65.5,\"batteryPct\":78},{\"vehicleId\":\"V002\",\"timestamp\":1700000001000,\"lat\":37.7849,\"lon\":-122.4094,\"speedKph\":45.2,\"batteryPct\":92}]'
```

## Sample Vehicles

### V001 - Downtown Route
- Start: 37.7749, -122.4194 (San Francisco)
- Battery: 78%
- Speed: 65.5 km/h

### V002 - Bay Area Loop
- Start: 37.7849, -122.4094
- Battery: 92%
- Speed: 45.2 km/h

### V003 - Low Battery Alert
- Start: 37.7649, -122.4294
- Battery: 15%
- Speed: 30.0 km/h
