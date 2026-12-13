<#
.SYNOPSIS
    Builds and deploys a dedicated Civ5TurboNet ARM64 Rust AWS Lambda WebSocket endpoint
    using cargo-lambda + AWS SAM.

    NOTE: Civ5TurboNet already ships preconfigured with the live AWS Lambda endpoint
    (`wss://s2wxcyxkv5.execute-api.eu-west-1.amazonaws.com/prod`), so deploying your own
    stack is completely optional!

.EXAMPLE
    powershell -ExecutionPolicy Bypass -File .\lambda\deploy.ps1 -Region eu-west-1
#>
param(
    [string]$StackName = "civ5-turbonet-serverless",
    [string]$Region = "eu-west-1",
    [string]$RoomSecret = ""
)

$ErrorActionPreference = "Stop"
Push-Location $PSScriptRoot
try {
    foreach ($tool in @("aws", "sam", "cargo-lambda")) {
        if (-not (Get-Command $tool -ErrorAction SilentlyContinue)) {
            throw "Required tool '$tool' not found in PATH. Install AWS CLI, AWS SAM CLI, and cargo-lambda."
        }
    }

    Write-Host "[deploy] Building ARM64 Rust Lambda with SAM + cargo-lambda..." -ForegroundColor Cyan
    sam build --beta-features
    if ($LASTEXITCODE -ne 0) { throw "sam build failed" }

    Write-Host "[deploy] Deploying stack '$StackName' to $Region..." -ForegroundColor Cyan
    sam deploy `
        --stack-name $StackName `
        --region $Region `
        --capabilities CAPABILITY_IAM `
        --resolve-s3 `
        --no-confirm-changeset `
        --no-fail-on-empty-changeset `
        --parameter-overrides "RoomSecret=$RoomSecret"
    if ($LASTEXITCODE -ne 0) { throw "sam deploy failed" }

    $wsUrl = aws cloudformation describe-stacks `
        --stack-name $StackName `
        --region $Region `
        --query "Stacks[0].Outputs[?OutputKey=='WebSocketUrl'].OutputValue" `
        --output text

    Write-Host "`n[deploy] Deployed! Endpoint URL:" -ForegroundColor Green
    Write-Host "  $wsUrl"
    Write-Host "Use with: .\dist\civ5-cli.exe install --server-url `"$wsUrl`""
} finally {
    Pop-Location
}
