import zmq
import pyqtgraph as pg
from pyqtgraph.Qt import QtCore, QtWidgets
from collections import deque
import sys

# ---------- ZeroMQ ----------
context = zmq.Context()
socket = context.socket(zmq.SUB)
socket.connect("tcp://localhost:6000")
socket.setsockopt_string(zmq.SUBSCRIBE, "")

# ---------- Buffers ----------
MAX_POINTS = 1000
times = deque(maxlen=MAX_POINTS)
prices = deque(maxlen=MAX_POINTS)

start_ts = None

def normalize_time(ts_ns):
    global start_ts
    if start_ts is None:
        start_ts = ts_ns
    return (ts_ns - start_ts) / 1e9

# ---------- Qt App ----------
app = QtWidgets.QApplication(sys.argv)
win = pg.GraphicsLayoutWidget(title="Tick Chart – Symbol 100")
win.resize(1200, 500)

plot = win.addPlot()
plot.setLabel("left", "Price")
plot.setLabel("bottom", "Time (s)")
plot.showGrid(x=True, y=True)
plot.setDownsampling(auto=True)
plot.setClipToView(True)

curve = plot.plot(pen=pg.mkPen(width=1.5))

win.show()

# ---------- Timer-driven update (CRITICAL) ----------
def update():
    try:
        while True:
            msg = socket.recv_string(flags=zmq.NOBLOCK)
            symbol, price, ts_ns = msg.split("|")

            if int(symbol) != 100:
                continue

            t = normalize_time(int(ts_ns))
            p = float(price)
            

            times.append(t)
            prices.append(p)

    except zmq.Again:
        pass

    if prices:
        
        curve.setData(list(times), list(prices))

# 60 FPS update loop
timer = QtCore.QTimer()
timer.timeout.connect(update)
timer.start(500)

sys.exit(app.exec_())
