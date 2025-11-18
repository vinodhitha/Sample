const fastify = require('fastify')({ logger: true });
const fs = require('fs');
const path = require('path');
const readline = require('readline');

const PORT = process.env.PORT || 3001;
const DATA_DIR = path.join(__dirname, '..', 'data');
const TELEMETRY_FILE = path.join(DATA_DIR, 'telemetry.ndjson');

// Enable CORS for frontend
fastify.register(require('fastify-cors'), {
  origin: '*'
});

// Read all telemetry data from NDJSON file
async function readAllTelemetry() {
  if (!fs.existsSync(TELEMETRY_FILE)) {
    return [];
  }

  const data = [];
  const fileStream = fs.createReadStream(TELEMETRY_FILE);
  const rl = readline.createInterface({
    input: fileStream,
    crlfDelay: Infinity
  });

  for await (const line of rl) {
    if (line.trim()) {
      try {
        data.push(JSON.parse(line));
      } catch (err) {
        fastify.log.warn(`Skipping invalid line: ${line}`);
      }
    }
  }

  return data;
}

// Get latest telemetry per vehicle
function getLatestPerVehicle(allData) {
  const vehicleMap = new Map();
  
  for (const record of allData) {
    const current = vehicleMap.get(record.vehicleId);
    if (!current || record.timestamp > current.timestamp) {
      vehicleMap.set(record.vehicleId, record);
    }
  }

  return Array.from(vehicleMap.values()).map(r => ({
    vehicleId: r.vehicleId,
    lat: r.lat,
    lon: r.lon,
    speedKph: r.speedKph,
    batteryPct: r.batteryPct,
    lastSeen: r.timestamp,
    source: r.source || 'unknown'
  }));
}

// Health check
fastify.get('/health', async (request, reply) => {
  return { status: 'ok', service: 'api', timestamp: Date.now() };
});

// List all vehicles with latest status
fastify.get('/api/vehicles', async (request, reply) => {
  try {
    const allData = await readAllTelemetry();
    const vehicles = getLatestPerVehicle(allData);
    
    return reply.code(200).send({
      count: vehicles.length,
      vehicles
    });
  } catch (err) {
    fastify.log.error(err);
    return reply.code(500).send({ error: 'Failed to query vehicles' });
  }
});

// Get latest telemetry for specific vehicle
fastify.get('/api/vehicles/:id/latest', async (request, reply) => {
  const { id } = request.params;
  
  try {
    const allData = await readAllTelemetry();
    const vehicleData = allData.filter(r => r.vehicleId === id);
    
    if (vehicleData.length === 0) {
      return reply.code(404).send({ error: 'Vehicle not found' });
    }

    const latest = vehicleData.reduce((prev, current) => 
      current.timestamp > prev.timestamp ? current : prev
    );

    return reply.code(200).send(latest);
  } catch (err) {
    fastify.log.error(err);
    return reply.code(500).send({ error: 'Failed to query vehicle' });
  }
});

// Get historical trace for specific vehicle
fastify.get('/api/vehicles/:id/trace', async (request, reply) => {
  const { id } = request.params;
  const { from, to, limit = 1000 } = request.query;
  
  try {
    const allData = await readAllTelemetry();
    let vehicleData = allData.filter(r => r.vehicleId === id);
    
    if (from) {
      const fromTs = parseInt(from);
      vehicleData = vehicleData.filter(r => r.timestamp >= fromTs);
    }
    
    if (to) {
      const toTs = parseInt(to);
      vehicleData = vehicleData.filter(r => r.timestamp <= toTs);
    }

    // Sort by timestamp and limit
    vehicleData.sort((a, b) => a.timestamp - b.timestamp);
    vehicleData = vehicleData.slice(0, parseInt(limit));

    return reply.code(200).send({
      vehicleId: id,
      count: vehicleData.length,
      trace: vehicleData
    });
  } catch (err) {
    fastify.log.error(err);
    return reply.code(500).send({ error: 'Failed to query trace' });
  }
});

// Start server
const start = async () => {
  try {
    await fastify.listen({ port: PORT, host: '0.0.0.0' });
    fastify.log.info(`API service listening on port ${PORT}`);
  } catch (err) {
    fastify.log.error(err);
    process.exit(1);
  }
};

start();
