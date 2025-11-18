# Test Telemetry Data Generator

# Generate sample telemetry for 3 vehicles in San Francisco area

$baseTime = [DateTimeOffset]::UtcNow.ToUnixTimeMilliseconds()

# Vehicle V001 - Downtown route, good battery
$v001 = @{
    vehicleId = "V001"
    timestamp = $baseTime
    lat = 37.7749
    lon = -122.4194
    speedKph = 65.5
    batteryPct = 78
    source = "test-script"
}

# Vehicle V002 - North route, excellent battery
$v002 = @{
    vehicleId = "V002"
    timestamp = $baseTime + 1000
    lat = 37.7849
    lon = -122.4094
    speedKph = 45.2
    batteryPct = 92
    source = "test-script"
}

# Vehicle V003 - South route, LOW BATTERY WARNING
$v003 = @{
    vehicleId = "V003"
    timestamp = $baseTime + 2000
    lat = 37.7649
    lon = -122.4294
    speedKph = 30.0
    batteryPct = 15
    source = "test-script"
}

$batch = @($v001, $v002, $v003)
$json = $batch | ConvertTo-Json

Write-Host "Sending batch of 3 vehicles to http://localhost:3000/ingest/telemetry"
Write-Host ""

try {
    $response = Invoke-RestMethod -Uri http://localhost:3000/ingest/telemetry `
        -Method POST `
        -ContentType "application/json" `
        -Body $json
    
    Write-Host "✓ Success!" -ForegroundColor Green
    Write-Host "  Accepted: $($response.accepted)" -ForegroundColor Green
    Write-Host "  Rejected: $($response.rejected)" -ForegroundColor Green
    Write-Host ""
    Write-Host "Now open http://localhost:8080 to view the dashboard" -ForegroundColor Cyan
} catch {
    Write-Host "✗ Error sending telemetry:" -ForegroundColor Red
    Write-Host $_.Exception.Message -ForegroundColor Red
    Write-Host ""
    Write-Host "Make sure services are running:" -ForegroundColor Yellow
    Write-Host "  cd ingest-service && npm start" -ForegroundColor Yellow
}
