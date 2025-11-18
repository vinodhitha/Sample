# Realtime Service (Placeholder)

This directory will contain the WebSocket service that:
- Provides realtime telemetry updates to dashboard clients
- Manages Socket.IO connections and channels
- Publishes updates when new telemetry arrives

## Planned Implementation

### Dependencies
- Socket.IO for WebSocket connections
- Redis for pub/sub between worker and websocket
- Express for HTTP endpoint

### Key Files (to be created)
- `index.js` - WebSocket server
- `channels.js` - Channel management (vehicle:id, fleet:all)
- `auth.js` - Connection authentication (JWT)
- `package.json` - Dependencies
- `Dockerfile` - Container image

### WebSocket Channels
- `fleet:all` - Subscribe to all vehicle updates
- `vehicle:{id}` - Subscribe to specific vehicle updates
- `alerts` - Critical alerts (battery low, geofence breach)

### Message Format
```json
{
  "type": "telemetry",
  "vehicleId": "V001",
  "timestamp": 1700000000000,
  "lat": 37.7749,
  "lon": -122.4194,
  "speedKph": 65.5,
  "batteryPct": 78
}
```

## Next Steps
1. Implement Socket.IO server with room management
2. Connect to Redis pub/sub
3. Add JWT authentication for connections
4. Implement rate limiting per connection
5. Add reconnection and heartbeat logic
6. Update dashboard to subscribe to WebSocket
