#!/usr/bin/env python3
"""
Edge TTS 代理：接收与 blue_dog 设备相同的 GET 请求，用 Edge TTS 合成后返回 MP3 流。
设备只需把 config.h 里的 TTS_SERVER_URL 指到本服务即可，无需改固件。

依赖：pip install edge-tts
用法：
  1. 选好音色（见下方 --voice），运行：
     python edge_tts_proxy.py --voice zh-CN-XiaoxiaoNeural --port 8765
  2. 在 config.h 中设置：
     #define TTS_SERVER_URL "http://本机IP:8765"
  3. 设备与运行本脚本的电脑需在同一局域网。
"""

import argparse
import asyncio
import os
import tempfile
import urllib.parse
from http.server import HTTPServer, BaseHTTPRequestHandler

# 可选：若未装 edge_tts 会提示
try:
    import edge_tts
except ImportError:
    edge_tts = None


def get_voice_for_lang(lang: str) -> str:
    """根据 text_language 给一个默认音色。"""
    if (lang or "").strip().lower().startswith("zh"):
        return "zh-CN-XiaoxiaoNeural"
    return "en-US-JennyNeural"


async def synthesize(text: str, voice: str) -> bytes:
    if not text or not text.strip():
        return b""
    communicate = edge_tts.Communicate(text.strip(), voice)
    with tempfile.NamedTemporaryFile(suffix=".mp3", delete=False) as f:
        path = f.name
    try:
        await communicate.save(path)
        with open(path, "rb") as f:
            return f.read()
    finally:
        try:
            os.unlink(path)
        except Exception:
            pass


class TTSHandler(BaseHTTPRequestHandler):
    def do_GET(self):
        parsed = urllib.parse.urlparse(self.path)
        if parsed.path != "/" and parsed.path != "":
            self.send_error(404)
            return
        qs = urllib.parse.parse_qs(parsed.query)
        text_list = qs.get("text", [])
        text = (text_list[0] if text_list else "").strip()
        text_lang = (qs.get("text_language", [""]) or [""])[0].strip() or "zh"
        # 允许请求里覆盖音色，例如 ?voice=zh-CN-XiaoyiNeural
        voice_override = (qs.get("voice", []) or [""])[0].strip()
        voice = voice_override or self.server.voice or get_voice_for_lang(text_lang)
        if not text:
            self.send_response(400)
            self.end_headers()
            self.wfile.write(b"missing text")
            return
        try:
            loop = asyncio.new_event_loop()
            asyncio.set_event_loop(loop)
            data = loop.run_until_complete(synthesize(text, voice))
            loop.close()
        except Exception as e:
            self.send_response(500)
            self.end_headers()
            self.wfile.write(str(e).encode("utf-8"))
            return
        if not data:
            self.send_response(204)
            self.end_headers()
            return
        self.send_response(200)
        self.send_header("Content-Type", "audio/mpeg")
        self.send_header("Content-Length", str(len(data)))
        self.end_headers()
        self.wfile.write(data)

    def log_message(self, format, *args):
        print(format % args)


def main():
    ap = argparse.ArgumentParser(description="Edge TTS 代理，供 blue_dog 设备调用")
    ap.add_argument("--voice", default="zh-CN-YunxiaNeural",
                    help="Edge TTS 音色，如 zh-CN-XiaoxiaoNeural / zh-CN-XiaoyiNeural / en-US-JennyNeural；可用 edge-tts --list-voices 查看")
    ap.add_argument("--port", type=int, default=8765, help="监听端口，默认 8765")
    ap.add_argument("--host", default="0.0.0.0", help="监听地址，默认 0.0.0.0（本机所有网卡）")
    args = ap.parse_args()
    if edge_tts is None:
        print("请先安装: pip install edge-tts")
        return 1
    server = HTTPServer((args.host, args.port), TTSHandler)
    server.voice = args.voice
    print(f"Edge TTS 代理: http://{args.host}:{args.port}  音色: {args.voice}")
    print("设备端在 config.h 中设置 TTS_SERVER_URL 为本机 IP 与端口，例如:")
    print('  #define TTS_SERVER_URL "http://192.168.1.100:8765"')
    print("按 Ctrl+C 停止")
    try:
        server.serve_forever()
    except KeyboardInterrupt:
        pass
    return 0


if __name__ == "__main__":
    exit(main() or 0)
