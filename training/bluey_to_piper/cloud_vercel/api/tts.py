"""
Vercel Serverless：GET /api/tts?text=xxx&text_language=zh 返回 MP3。
部署后设备 TTS_SERVER_URL 填：https://你的项目.vercel.app/api/tts
"""
import asyncio
import os
import tempfile
import urllib.parse

from http.server import BaseHTTPRequestHandler

import edge_tts


def get_voice_for_lang(lang: str) -> str:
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


class handler(BaseHTTPRequestHandler):
    def do_GET(self):
        parsed = urllib.parse.urlparse(self.path)
        qs = urllib.parse.parse_qs(parsed.query)
        text = (qs.get("text", [""]) or [""])[0].strip()
        text_lang = (qs.get("text_language", [""]) or [""])[0].strip() or "zh"
        voice = (qs.get("voice", [""]) or [""])[0].strip() or get_voice_for_lang(text_lang)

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
