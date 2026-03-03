# Edge TTS 与 blue_dog 设备对接

本目录仅保留 **Edge TTS** 相关脚本：单独试听、以及为设备提供 TTS 代理（无需训练、无需树莓派）。

## 依赖

```bash
pip install -r requirements.txt
# 即 pip install edge-tts
```

## 1. 单独测试生成声音

输入一句话，生成 MP3 试听：

```bash
python test_tts.py
python test_tts.py --text "你好，我是布鲁伊" --voice zh-CN-XiaoxiaoNeural --out my_test.mp3
```

查看所有音色：`edge-tts --list-voices`

## 2. 为设备提供 TTS 代理

在**与 blue_dog 设备同一局域网的电脑**上运行（将音色名换成你选的）：

```bash
python edge_tts_proxy.py --voice zh-CN-XiaoxiaoNeural --port 8765
```

在工程 `include/config.h` 中设置：

```c
#define TTS_SERVER_URL     "http://本机IP:8765"
```

重新烧录后，设备会向该地址请求 TTS，代理用 Edge TTS 合成 MP3 并返回播放。

## 3. 云部署（VPS 或 Serverless）

设备不在家、或希望 24 小时可访问时，可把代理部署到云端。**设备需能连外网**（WiFi 能上网），`config.h` 里填云服务的 URL 即可。

### 方式 A：VPS（云主机）

任意一台有公网 IP 的 Linux 主机（阿里云、腾讯云、Oracle 免费机等）均可：

1. 安装 Python 3 与 pip，再 `pip install edge-tts`。
2. 把本目录的 `edge_tts_proxy.py` 拷到服务器。
3. 运行：`python3 edge_tts_proxy.py --host 0.0.0.0 --port 8765`（或使用 systemd / nohup 常驻）。
4. 安全组/防火墙放行 8765 端口（若用 Nginx 反代可只开 80/443）。
5. 设备 `config.h` 中设置：
   ```c
   #define TTS_SERVER_URL     "http://你的公网IP:8765"
   ```
   若做了 HTTPS（Nginx + 证书），可填 `https://你的域名`。

### 方式 B：Serverless（Vercel 示例）

无需长期占一台机器，按请求计费（Vercel 免费额度通常够用）：

1. 进入本目录下的 **`cloud_vercel/`**，按其中 README 用 Vercel CLI 部署。
2. 部署后会得到地址，如 `https://你的项目.vercel.app`。
3. 设备 `config.h` 中设置：
   ```c
   #define TTS_SERVER_URL     "https://你的项目.vercel.app/api/tts"
   ```
   设备当前请求格式为 `TTS_SERVER_URL + "/?text=xxx&..."`，会变成 `https://你的项目.vercel.app/api/tts?text=xxx...`，与 Serverless 接口一致。

**注意**：走云时设备必须能访问互联网（且支持 HTTPS 时需证书校验通过）。
