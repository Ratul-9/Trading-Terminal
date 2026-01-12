import zmq
import matplotlib.pyplot as plt
from collections import deque

# ------------------ ZeroMQ ------------------
context = zmq.Context()
socket = context.socket(zmq.SUB)
socket.connect("tcp://localhost:6000")
socket.setsockopt_string(zmq.SUBSCRIBE, "")

# ------------------ Buffers ------------------
MAX_POINTS = 500
times = deque(maxlen=MAX_POINTS)
prices = deque(maxlen=MAX_POINTS)

# ------------------ Plot setup ------------------
plt.style.use("dark_background")
plt.ion()

fig, ax = plt.subplots(figsize=(12, 5))
line, = ax.step([], [], where="post", linewidth=1.2)

ax.set_title("Tick Chart – Symbol 100")
ax.set_xlabel("Time (seconds)")
ax.set_ylabel("Price")
ax.grid(True, alpha=0.3)

start_ts = None
counter = 0
PLOT_EVERY = 10   # VERY IMPORTANT

def normalize_time(ts_ns):
    global start_ts
    if start_ts is None:
        start_ts = ts_ns
    return (ts_ns - start_ts) / 1e9

# ------------------ Main loop ------------------
while True:
    msg = socket.recv_string()
    symbol, ts_ns, price = msg.split("|")

    if int(symbol) != 100:
        continue

    t = normalize_time(int(ts_ns))
    p = float(price)

    times.append(t)
    prices.append(p)

    counter += 1
    if counter % PLOT_EVERY != 0:
        continue

    line.set_data(times, prices)
    ax.set_xlim(times[0], times[-1])

    # Stable Y-axis (critical for tick charts)
    mid = prices[-1]
    ax.set_ylim(mid - 0.5, mid + 0.5)

    plt.pause(0.001)
