# 部署到 Vercel（Serverless）

把 Edge TTS 以 Serverless 形式部署到 Vercel，设备用 `https://你的项目.vercel.app/api/tts` 即可。

1. 在本目录上一级安装 Vercel CLI：`npm i -g vercel`
2. 在本目录执行：`vercel`，按提示登录并部署。
3. 设备 `config.h` 中设置：
   ```c
   #define TTS_SERVER_URL "https://你的项目.vercel.app/api/tts"
   ```
   设备请求的完整 URL 为 `https://你的项目.vercel.app/api/tts?text=xxx&text_language=zh...`，与当前固件一致。

注意：设备需能访问外网（HTTPS 到 Vercel）。Vercel 免费额度对个人使用通常够用。
