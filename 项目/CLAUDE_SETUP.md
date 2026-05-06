配置 Claude（本地步骤说明）

重要：我不会使用或存储你的 API Key。切勿将真实密钥推送到公共代码库。

步骤：

1. 复制 [.env.example](.env.example) 为 `.env`，并把 `CLAUDE_API_KEY` 值替换为你的密钥。
2. 在 Windows PowerShell 中运行下面命令（替换为你的密钥）：

```powershell
.\scripts
un_claude_setup.ps1 -Key "你的_Claude_API_Key"
```

或直接使用本仓库提供的脚本：

```powershell
powershell -ExecutionPolicy Bypass -File .\scripts\setup_claude.ps1 -Key "你的_Claude_API_Key"
```

3. 运行后脚本会：
- 在当前会话设置 `CLAUDE_API_KEY` 环境变量；
- 使用 `setx` 将其持久化到当前用户配置（重启终端生效）；
- 如仓库根不存在，会写入 `.env` 文件（便于本地开发读取）。

4. 测试（示例，实际 endpoint/格式以官方文档为准）：

PowerShell 示例（使用环境变量）：

```powershell
$headers = @{ Authorization = "Bearer $env:CLAUDE_API_KEY"; "Content-Type" = "application/json" }
$body = @{ prompt = "Say hello" } | ConvertTo-Json
Invoke-RestMethod -Uri "https://api.anthropic.com/v1/complete" -Method Post -Headers $headers -Body $body
```

警告与建议：
- 不要将真实密钥写入公共仓库；将 `.env` 加入 `.gitignore`。
- 如果你需要我帮你在本地自动运行测试，请在本地运行以上 PowerShell 命令 —— 我不能代替你在本地执行带密钥的网络请求。
