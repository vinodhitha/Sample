const fastify = require('fastify')({ logger: true });
const fs = require('fs');
const path = require('path');

const PORT = process.env.PORT || 3000;
const DATA_DIR = path.join(__dirname, '..', 'data');
const TELEMETRY_FILE = path.join(DATA_DIR, 'telemetry.ndjson');

// Ensure data directory exists
if (!fs.existsSync(DATA_DIR)) {
  fs.mkdirSync(DATA_DIR, { recursive: true });
}

// Telemetry message schema
const telemetrySchema = {
  type: 'object',
  required: ['vehicleId', 'timestamp', 'lat', 'lon', 'speedKph', 'batteryPct'],
  properties: {
    vehicleId: { type: 'string', minLength: 1, maxLength: 50 },
    timestamp: { type: 'integer', minimum: 0 },
    lat: { type: 'number', minimum: -90, maximum: 90 },
    lon: { type: 'number', minimum: -180, maximum: 180 },
    speedKph: { type: 'number', minimum: 0, maximum: 300 },
    batteryPct: { type: 'integer', minimum: 0, maximum: 100 },
    seq: { type: 'integer', minimum: 0 },
    source: { type: 'string', maxLength: 50 }
  }
};

const batchSchema = {
  type: 'array',
  items: telemetrySchema,
  maxItems: 200
};

// Validate single message
function validateMessage(msg) {
  const ajv = new (require('ajv'))();
  const validate = ajv.compile(telemetrySchema);
  return validate(msg) ? null : validate.errors;
}

// Validate batch
function validateBatch(batch) {
  const ajv = new (require('ajv'))();
  const validate = ajv.compile(batchSchema);
  return validate(batch) ? null : validate.errors;
}

// Persist telemetry to NDJSON file
function persistTelemetry(messages) {
  const lines = messages.map(msg => {
    const record = { ...msg, recvTs: Date.now() };
    return JSON.stringify(record);
  }).join('\n') + '\n';
  
  fs.appendFileSync(TELEMETRY_FILE, lines);
}

// Health check
fastify.get('/health', async (request, reply) => {
  return { status: 'ok', service: 'ingest-service', timestamp: Date.now() };
});

// Ingest telemetry endpoint
fastify.post('/ingest/telemetry', async (request, reply) => {
  const body = request.body;
  
  if (!body) {
    return reply.code(400).send({ error: 'Empty body' });
  }

  let messages = [];
  let errors = [];

  // Handle single message or batch
  if (Array.isArray(body)) {
    const batchErrors = validateBatch(body);
    if (batchErrors) {
      return reply.code(400).send({ error: 'Invalid batch', details: batchErrors });
    }
    messages = body;
  } else {
    const msgErrors = validateMessage(body);
    if (msgErrors) {
      return reply.code(400).send({ error: 'Invalid message', details: msgErrors });
    }
    messages = [body];
  }

  try {
    persistTelemetry(messages);
    
    return reply.code(200).send({
      accepted: messages.length,
      rejected: 0,
      timestamp: Date.now()
    });
  } catch (err) {
    fastify.log.error(err);
    return reply.code(500).send({ error: 'Failed to persist telemetry' });
  }
});

// Start server
const start = async () => {
  try {
    await fastify.listen({ port: PORT, host: '0.0.0.0' });
    fastify.log.info(`Ingest service listening on port ${PORT}`);
  } catch (err) {
    fastify.log.error(err);
    process.exit(1);
  }
};

start();
