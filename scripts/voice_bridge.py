import sys
import subprocess

text = sys.argv[1]

subprocess.run(
    [
        "/home/lubna/Projects/Paylio/.venv/bin/piper",
        "--model", "/home/lubna/Projects/Paylio/en_US-lessac-medium.onnx",
        "--output_file", "/tmp/paylio_voice.wav"
    ],
    input=text.encode(),
    check=True
)

subprocess.run(
    ["aplay", "/tmp/paylio_voice.wav"],
    check=True
)
