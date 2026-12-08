# Streaming da câmera Logitech 720p + controle do robô pelo teclado (WASD/setas)
# Raspberry Pi 4 (1 GB) — usar Raspberry Pi OS Lite (sem desktop) + dissipador.
# O Arduino fica responsável por motores e sensores; o Pi só manda comandos
# por USB (/dev/ttyACM0) no formato "V <esq> <dir>\n" e mostra o vídeo.
# Requer: pip install flask opencv-python pyserial
# Rode: python3 stream.py — depois abra http://<ip-do-pi>:5000 no PC.

import threading
import time

import cv2
import serial
from flask import Flask, Response, render_template_string

app = Flask(__name__)

# Último comando recebido e quando chegou (watchdog: sem comando, o robô para)
ultimo_cmd = {"esq": 0, "dir": 0, "quando": 0.0}
trava = threading.Lock()

try:
    arduino = serial.Serial("/dev/ttyACM0", 115200, timeout=0.1)
except Exception as e:
    print("Arduino não encontrado em /dev/ttyACM0:", e)
    arduino = None

camera = cv2.VideoCapture(0)
camera.set(cv2.CAP_PROP_FRAME_WIDTH, 640)
camera.set(cv2.CAP_PROP_FRAME_HEIGHT, 480)
camera.set(cv2.CAP_PROP_FPS, 20)


def envia_comandos():
    while True:
        with trava:
            esq, dir_, quando = ultimo_cmd["esq"], ultimo_cmd["dir"], ultimo_cmd["quando"]
        if time.time() - quando > 0.3:
            esq, dir_ = 0, 0  # sem comando há 300 ms: para
        if arduino is not None:
            try:
                arduino.write(f"V {esq} {dir_}\n".encode())
            except Exception:
                pass
        time.sleep(0.05)


threading.Thread(target=envia_comandos, daemon=True).start()

PAGINA = """
<!doctype html><html><body>
<h2>Robô — câmera e controle</h2>
<img src="/video" width="640" height="480"><br>
Use WASD ou as setas do teclado para mover. Soltou a tecla, o robô para.
<script>
const teclas = {};
addEventListener('keydown', e => { teclas[e.key.toLowerCase()] = true; envia(); });
addEventListener('keyup', e => { teclas[e.key.toLowerCase()] = false; envia(); });
function envia() {
  let esq = 0, dir = 0;
  if (teclas['w'] || teclas['arrowup']) { esq = 120; dir = 120; }
  if (teclas['s'] || teclas['arrowdown']) { esq = -120; dir = -120; }
  if (teclas['a'] || teclas['arrowleft']) { esq = -100; dir = 100; }
  if (teclas['d'] || teclas['arrowright']) { esq = 100; dir = -100; }
  fetch(`/cmd?esq=${esq}&dir=${dir}`);
}
</script></body></html>
"""


@app.route("/")
def index():
    return render_template_string(PAGINA)


@app.route("/cmd")
def cmd():
    from flask import request
    with trava:
        ultimo_cmd["esq"] = int(request.args.get("esq", 0))
        ultimo_cmd["dir"] = int(request.args.get("dir", 0))
        ultimo_cmd["quando"] = time.time()
    return "ok"


def frames():
    while True:
        ok, frame = camera.read()
        if not ok:
            time.sleep(0.1)
            continue
        _, buf = cv2.imencode(".jpg", frame)
        yield (b"--frame\r\nContent-Type: image/jpeg\r\n\r\n" + buf.tobytes() + b"\r\n")


@app.route("/video")
def video():
    return Response(frames(), mimetype="multipart/x-mixed-replace; boundary=frame")


if __name__ == "__main__":
    app.run(host="0.0.0.0", port=5000)
