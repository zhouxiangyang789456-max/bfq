param(
    [string]$Key
)

if (-not $Key) {
    Write-Host "用法: .\scripts\setup_claude.ps1 -Key '<your_key>'"
    exit 1
}

# 在当前会话设置环境变量
$env:CLAUDE_API_KEY = $Key
Write-Host "已为当前会话设置 CLAUDE_API_KEY。"

# 持久化到当前用户环境（setx 需要重启终端生效）
setx CLAUDE_API_KEY $Key | Out-Null
Write-Host "已通过 setx 持久化 CLAUDE_API_KEY（请重启终端以生效）。"

# 在仓库根创建 .env（若不存在），便于本地开发读取
$envPath = Join-Path -Path (Get-Location) -ChildPath ".env"
if (-not (Test-Path $envPath)) {
    "CLAUDE_API_KEY=$Key" | Out-File -FilePath $envPath -Encoding utf8
    Write-Host "已在仓库根创建 .env（包含密钥）。请在提交前移除或加入 .gitignore。"
} else {
    Write-Host ".env 已存在；不会覆盖。"
}

Write-Host "完成。注意：此脚本不会向任何远端发送你的密钥，也不会在聊天中回传密钥。"
