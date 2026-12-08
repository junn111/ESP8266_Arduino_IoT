import tkinter as tk
from tkinter import ttk, messagebox
import threading
import queue
from collections import deque
from datetime import datetime
import serial
from serial.tools import list_ports

class LineBuffer:
    def __init__(self):
        self.pending = bytearray()

    def feed(self, data):
        self.pending.extend(data)
        while True:
            end = self.pending.find(b"\r\n")
            if end < 0:
                # Bound memory for binary streams without CRLF.
                if len(self.pending) > 65536:
                    yield bytes(self.pending[:65536])
                    del self.pending[:65536]
                    continue
                break
            yield bytes(self.pending[:end+2])
            del self.pending[:end+2]

    def flush(self):
        data = bytes(self.pending)
        self.pending.clear()
        return data

class App:
    def __init__(self, root):
        self.root = root
        root.title("Serial Bridge Manager v1.2")
        root.geometry("1000x620")
        root.minsize(650, 420)
        self.events = queue.Queue(maxsize=4000)
        self.stop = threading.Event()
        self.ports = []
        self.workers = []
        self.running = False
        self.closing = False
        self.dropped = 0
        self.controls = []
        top = ttk.Frame(root, padding=12)
        top.pack(fill="x")
        self.coms, self.bauds = [], []
        for i, name in enumerate(("ESP8266", "Arduino UNO")):
            f = ttk.LabelFrame(top, text=name, padding=12)
            f.grid(row=0, column=i, sticky="ew", padx=5)
            top.columnconfigure(i, weight=1)
            ttk.Label(f, text="COM Port").grid(row=0, column=0, sticky="w")
            c = ttk.Combobox(f, state="readonly", width=16)
            c.grid(row=0, column=1, sticky="ew", padx=8, pady=4)
            ttk.Label(f, text="Baud Rate").grid(row=1, column=0, sticky="w")
            b = ttk.Combobox(f, values=(9600,19200,38400,57600,74880,115200,230400,460800), width=16)
            b.set("9600" if i == 0 else "9600")
            b.grid(row=1, column=1, sticky="ew", padx=8, pady=4)
            f.columnconfigure(1, weight=1)
            self.coms.append(c)
            self.bauds.append(b)
        bar = ttk.Frame(root, padding=(17,0,17,10))
        bar.pack(fill="x")
        self.refresh_button = ttk.Button(bar, text="Refresh Ports", command=self.refresh)
        self.refresh_button.pack(side="left")
        self.start_button = ttk.Button(bar, text="Start Bridge", command=self.toggle)
        self.start_button.pack(side="left", padx=10)
        self.status = tk.StringVar(value="Disconnected")
        ttk.Label(bar, textvariable=self.status).pack(side="right")
        options = ttk.LabelFrame(root, text="Global Log Settings", padding=8)
        options.pack(fill="x", padx=17, pady=(0,8))
        self.display_mode = tk.StringVar(value="ASCII")
        self.show_timestamp = tk.BooleanVar(value=True)
        for mode in ("ASCII", "HEX"):
            ttk.Radiobutton(options, text=mode, value=mode,
                            variable=self.display_mode, command=self.redraw).pack(side="left", padx=8)
        ttk.Checkbutton(options, text="Timestamp", variable=self.show_timestamp,
                        command=self.redraw).pack(side="left", padx=20)
        self.history = [deque(maxlen=5000), deque(maxlen=5000)]
        self.clear_before = ["", ""]
        self.line_buffers = [LineBuffer(), LineBuffer()]
        pane = ttk.Panedwindow(root, orient="horizontal")
        pane.pack(fill="both", expand=True, padx=17, pady=(0,17))
        self.logs = []
        self.counts = [0,0]
        self.labels = []
        for i, name in enumerate(("ESP → Arduino", "Arduino → ESP")):
            f = ttk.Frame(pane, padding=5)
            pane.add(f, weight=1)
            header = ttk.Frame(f)
            header.pack(fill="x", pady=(0,6))
            ttk.Label(header, text=name, font=("Segoe UI",11,"bold")).pack(side="left")
            ttk.Button(header, text="Clear", command=lambda j=i:self.clear(j)).pack(side="right")
            label = ttk.Label(f, text="0 bytes forwarded")
            label.pack(anchor="w")
            self.labels.append(label)
            area = ttk.Frame(f)
            area.pack(fill="both", expand=True)
            t = tk.Text(area, wrap="word", bg="#15202b", fg="#83e5aa" if i==0 else "#93c5fd",
                        font=("Consolas",10), state="disabled", width=35)
            s = ttk.Scrollbar(area, command=t.yview)
            t.configure(yscrollcommand=s.set)
            s.pack(side="right", fill="y")
            t.pack(side="left", fill="both", expand=True)
            self.logs.append(t)
        self.refresh()
        root.protocol("WM_DELETE_WINDOW", self.close)
        root.after(40, self.poll)

    def refresh(self):
        names = sorted(p.device for p in list_ports.comports())
        for i,c in enumerate(self.coms):
            old = c.get()
            c["values"] = names
            c.set(old if old in names else names[i] if len(names)>i else "")

    def format_log(self, stamp, data):
        if self.display_mode.get() == "HEX":
            body = data.hex(" ").upper()
        else:
            data = data[:-2] if data.endswith(b"\r\n") else data
            body = "".join(chr(b) if 32 <= b <= 126 else
                           {13: r"\r", 10: r"\n", 9: r"\t"}.get(b, f"\\x{b:02X}")
                           for b in data)
        prefix = f"[{stamp[11:23]}] " if self.show_timestamp.get() else ""
        return prefix + body + "\n"

    def redraw(self):
        for i,t in enumerate(self.logs):
            t.configure(state="normal")
            t.delete("1.0", "end")
            t.insert("end", "".join(self.format_log(stamp,data) for stamp,data in self.history[i]))
            t.see("end")
            t.configure(state="disabled")

    def clear(self, i):
        self.history[i].clear()
        self.line_buffers[i].flush()
        self.clear_before[i] = datetime.now().isoformat(timespec="microseconds")
        t = self.logs[i]
        t.configure(state="normal")
        t.delete("1.0","end")
        t.configure(state="disabled")

    def toggle(self):
        if self.running:
            self.stop.set()
            self.status.set("Stopping...")
            self.start_button.configure(state="disabled")
            return
        names = [c.get() for c in self.coms]
        if not all(names) or names[0]==names[1]:
            messagebox.showerror("Port error","Select two different COM ports.")
            return
        opened = []
        try:
            rates = [int(b.get()) for b in self.bauds]
            if min(rates)<=0: raise ValueError("Baud rate must be positive.")
            for name,rate in zip(names,rates):
                port = serial.Serial(port=None, baudrate=rate, timeout=0.05, write_timeout=1,
                                     rtscts=False, dsrdtr=False, xonxoff=False)
                port.dtr = False
                port.rts = False
                port.port = name
                opened.append(port)
                port.open()
        except Exception as e:
            for port in opened:
                port.close()
            messagebox.showerror("Connection error",str(e))
            return
        self.ports = opened
        self.stop.clear()
        self.running = True
        self.dropped = 0
        self.counts = [0,0]
        self.start_button.configure(text="Stop Bridge")
        self.refresh_button.configure(state="disabled")
        for c in self.coms+self.bauds: c.configure(state="disabled")
        self.status.set("Bridge running")
        self.workers = [threading.Thread(target=self.relay,args=(i,),daemon=True) for i in range(2)]
        for w in self.workers: w.start()

    def relay(self,i):
        source,target = self.ports[i],self.ports[1-i]
        try:
            while not self.stop.is_set():
                data = source.read(min(source.in_waiting or 1,4096))
                if not data: continue
                n = target.write(data)
                if n != len(data): raise IOError("Incomplete serial write")
                self.counts[i] += n
                try:
                    self.events.put_nowait((i,datetime.now().isoformat(timespec="microseconds"),data))
                except queue.Full:
                    self.dropped += 1
        except Exception as e:
            if not self.stop.is_set():
                self.error = str(e)
                self.stop.set()

    def append_log(self, i, stamp, data):
        t = self.logs[i]
        full = len(self.history[i]) == self.history[i].maxlen
        self.history[i].append((stamp,data))
        t.configure(state="normal")
        if full: t.delete("1.0","2.0")
        t.insert("end", self.format_log(stamp,data))
        t.see("end")
        t.configure(state="disabled")

    def poll(self):
        for _ in range(200):
            try: i,stamp,data = self.events.get_nowait()
            except queue.Empty: break
            if stamp <= self.clear_before[i]: continue
            for line in self.line_buffers[i].feed(data):
                self.append_log(i, stamp, line)
        for i,label in enumerate(self.labels):
            label.configure(text=f"{self.counts[i]:,} bytes forwarded")
        if self.running and self.stop.is_set() and not any(w.is_alive() for w in self.workers) and self.events.empty():
            for i, buffer in enumerate(self.line_buffers):
                tail = buffer.flush()
                if tail:
                    self.append_log(i, datetime.now().isoformat(timespec="microseconds"), tail)
            for port in self.ports:
                port.close()
            self.running=False
            self.start_button.configure(text="Start Bridge",state="normal")
            self.refresh_button.configure(state="normal")
            for c in self.coms: c.configure(state="readonly")
            for b in self.bauds: b.configure(state="normal")
            self.status.set("Disconnected" + (f" | {self.dropped} log chunks omitted" if self.dropped else ""))
            if hasattr(self,"error"):
                error=self.error
                del self.error
                if not self.closing: messagebox.showerror("Serial error",error)
        elif self.running and self.dropped:
            self.status.set(f"Bridge running | {self.dropped} log chunks omitted")
        if self.closing and not self.running:
            self.root.destroy()
            return
        self.root.after(40,self.poll)

    def close(self):
        self.closing=True
        self.stop.set()

if __name__ == "__main__":
    root=tk.Tk()
    App(root)
    root.mainloop()
