import zmq

ctx = zmq.Context()
sock = ctx.socket(zmq.SUB)
sock.connect("tcp://localhost:6000")
sock.setsockopt_string(zmq.SUBSCRIBE, "")

print("Waiting for data...")

while True:
    msg = sock.recv_string()
    print("RECV:", msg)
