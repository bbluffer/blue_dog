#!/usr/bin/env python3
"""
单独测试 TTS 生成声音：输入一句话，生成 MP3 文件，用播放器试听即可。
依赖：pip install edge-tts
用法：
  python test_tts.py
  python test_tts.py --text "你好，我是布鲁伊"
  python test_tts.py --voice zh-CN-XiaoyiNeural --out my_test.mp3
"""

import argparse
import asyncio
import sys

try:
    import edge_tts
except ImportError:
    print("请先安装: pip install edge-tts")
    sys.exit(1)


async def run(text: str, voice: str, out_path: str) -> None:
    communicate = edge_tts.Communicate(text, voice)
    await communicate.save(out_path)


def main():
    ap = argparse.ArgumentParser(description="单独测试 TTS：生成一句话的 MP3 试听")
    ap.add_argument("--text", "-t", default="阮知薇你好，我是布鲁伊。很高兴见到你",
                    help="要合成的文字")
    ap.add_argument("--voice", "-v", default="zh-CN-YunxiaNeural",
                    help="音色，如 zh-CN-XiaoxiaoNeural；可用 edge-tts --list-voices 查看")
    ap.add_argument("--out", "-o", default="test_tts.mp3",
                    help="输出 MP3 文件路径，默认 test_tts.mp3")
    args = ap.parse_args()
    if not args.text.strip():
        print("请提供 --text 或使用默认句子。")
        sys.exit(1)
    print(f"合成中: 「{args.text[:50]}{'...' if len(args.text) > 50 else ''}」")
    print(f"音色: {args.voice}")
    asyncio.run(run(args.text.strip(), args.voice, args.out))
    print(f"已保存 → {args.out}")
    print("用系统播放器或任意音乐软件打开试听即可。")


if __name__ == "__main__":
    main()
