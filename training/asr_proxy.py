#!/usr/bin/env python3
"""
ASR 代理：接收设备 POST 的 PCM 音频，转成文本返回。
设备在 config.h 中设置 ASR_HTTP_URL 指向本机，例如 http://192.168.1.100:9000/asr

请求：POST /asr，Body 为 raw PCM 16kHz 16bit 单声道，头可选 X-Audio-Rate: 16000
响应：JSON {"text": "识别结果"} 或纯文本

用法：
  pip install flask openai-whisper  # 或只用 flask 做 mock
  python asr_proxy.py --port 9000
"""
import argparse
import io
import wave

try:
    import whisper
    HAS_WHISPER = True
except ImportError:
    HAS_WHISPER = False

try:
    import flask
    from flask import Flask, request, jsonify
    HAS_FLASK = True
except ImportError:
    HAS_FLASK = False

if HAS_FLASK:
    app = Flask(__name__)
    model = None

    @app.route("/asr", methods=["POST"])
    def asr():
        data = request.get_data()
        if not data:
            return jsonify({"text": ""}), 400
        rate = int(request.headers.get("X-Audio-Rate", 16000))
        if HAS_WHISPER and model is not None and len(data) > 1000:
            with io.BytesIO() as wav_io:
                with wave.open(wav_io, "wb") as wav:
                    wav.setnchannels(1)
                    wav.setsampwidth(2)
                    wav.setframerate(rate)
                    wav.writeframes(data)
                wav_io.seek(0)
                result = model.transcribe(wav_io, language="zh", fp16=False)
                text = (result.get("text") or "").strip()
        else:
            text = "[ASR 未配置: pip install openai-whisper 并指定 --whisper]"
        return jsonify({"text": text})

    def main():
        global model
        ap = argparse.ArgumentParser(description="ASR 代理，供 blue_dog 设备调用")
        ap.add_argument("--port", type=int, default=9000)
        ap.add_argument("--host", default="0.0.0.0")
        ap.add_argument("--whisper", default="base", help="Whisper 模型: tiny/base/small 或留空不用")
        args = ap.parse_args()
        if args.whisper and HAS_WHISPER:
            print("Loading Whisper model:", args.whisper)
            model = whisper.load_model(args.whisper)
        else:
            model = None
        print("ASR proxy: http://%s:%d/asr" % (args.host, args.port))
        app.run(host=args.host, port=args.port, threaded=True)
else:
    def main():
        print("请安装: pip install flask openai-whisper")
        return 1

if __name__ == "__main__":
    exit(main() or 0)
