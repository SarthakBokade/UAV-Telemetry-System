"""
ground_station.py
---------------------------------------------------
UAV Telemetry & Ground Control System - Ground Station
---------------------------------------------------
A simple, professional Tkinter desktop GUI that connects to the
ESP32 telemetry system over a TCP socket and displays the incoming
CSV telemetry packets in real time.

Packet format (fixed):
LAT,LON,ALT,ROLL,PITCH,YAW,BATTERY_VOLTAGE,BATTERY_PERCENT,GPSFIX,PACKET,TIME,RSSI

No graphs, no maps, no database -- this is a minimal, readable
status console, matching the scope of the embedded telemetry
subsystem it talks to.
---------------------------------------------------
"""

import socket
import threading
import time
import tkinter as tk
from tkinter import ttk, messagebox

# ---------------- CONFIGURATION ----------------
DEFAULT_ESP32_IP = "192.168.1.50"
DEFAULT_ESP32_PORT = 5000
SOCKET_TIMEOUT_SECONDS = 2
RECONNECT_DELAY_SECONDS = 2

EXPECTED_FIELD_COUNT = 12
FIELD_NAMES = [
    "Latitude", "Longitude", "Altitude", "Roll", "Pitch", "Yaw",
    "Battery Voltage", "Battery %", "GPS Fix", "Packet #", "Time", "RSSI"
]


class GroundControlStation:
    """Main application window for the Ground Control Station."""

    def __init__(self, root):
        self.root = root
        self.root.title("UAV Ground Control Station")
        self.root.geometry("480x560")
        self.root.resizable(False, False)

        self.socket_connection = None
        self.receiver_thread = None
        self.running = False
        self.connected = False

        self._build_ui()

    # ------------------------------------------------
    # UI CONSTRUCTION
    # ------------------------------------------------
    def _build_ui(self):
        style = ttk.Style()
        style.theme_use("clam")

        header = ttk.Label(self.root, text="UAV Ground Control Station",
                            font=("Segoe UI", 15, "bold"))
        header.pack(pady=(12, 4))

        # --- Connection panel ---
        conn_frame = ttk.LabelFrame(self.root, text="Connection")
        conn_frame.pack(fill="x", padx=12, pady=8)

        ttk.Label(conn_frame, text="ESP32 IP:").grid(row=0, column=0, padx=6, pady=6, sticky="w")
        self.ip_entry = ttk.Entry(conn_frame, width=16)
        self.ip_entry.insert(0, DEFAULT_ESP32_IP)
        self.ip_entry.grid(row=0, column=1, padx=6, pady=6)

        ttk.Label(conn_frame, text="Port:").grid(row=0, column=2, padx=6, pady=6, sticky="w")
        self.port_entry = ttk.Entry(conn_frame, width=8)
        self.port_entry.insert(0, str(DEFAULT_ESP32_PORT))
        self.port_entry.grid(row=0, column=3, padx=6, pady=6)

        self.connect_button = ttk.Button(conn_frame, text="Connect", command=self.toggle_connection)
        self.connect_button.grid(row=0, column=4, padx=8, pady=6)

        # --- Status indicator ---
        status_frame = ttk.Frame(self.root)
        status_frame.pack(fill="x", padx=12, pady=(0, 8))

        self.status_canvas = tk.Canvas(status_frame, width=18, height=18, highlightthickness=0)
        self.status_dot = self.status_canvas.create_oval(2, 2, 16, 16, fill="red")
        self.status_canvas.pack(side="left")

        self.status_label = ttk.Label(status_frame, text="Disconnected", font=("Segoe UI", 10, "bold"))
        self.status_label.pack(side="left", padx=6)

        # --- Telemetry display panel ---
        telemetry_frame = ttk.LabelFrame(self.root, text="Live Telemetry")
        telemetry_frame.pack(fill="both", expand=True, padx=12, pady=8)

        self.value_labels = {}
        for i, field in enumerate(FIELD_NAMES):
            ttk.Label(telemetry_frame, text=field + ":", font=("Segoe UI", 10)) \
                .grid(row=i, column=0, sticky="w", padx=10, pady=5)

            value_label = ttk.Label(telemetry_frame, text="--", font=("Segoe UI", 10, "bold"))
            value_label.grid(row=i, column=1, sticky="w", padx=10, pady=5)
            self.value_labels[field] = value_label

        footer = ttk.Label(self.root, text="Refreshes automatically as packets arrive (~1 Hz)",
                            font=("Segoe UI", 8), foreground="gray")
        footer.pack(pady=(4, 8))

    # ------------------------------------------------
    # CONNECTION HANDLING
    # ------------------------------------------------
    def toggle_connection(self):
        if self.running:
            self.disconnect()
        else:
            self.connect()

    def connect(self):
        ip = self.ip_entry.get().strip()
        try:
            port = int(self.port_entry.get().strip())
        except ValueError:
            messagebox.showerror("Invalid Port", "Port must be a number.")
            return

        self.running = True
        self.connect_button.config(text="Disconnect")
        self.receiver_thread = threading.Thread(target=self._receiver_loop, args=(ip, port), daemon=True)
        self.receiver_thread.start()

    def disconnect(self):
        self.running = False
        if self.socket_connection:
            try:
                self.socket_connection.close()
            except OSError:
                pass
        self.socket_connection = None
        self._set_connection_status(False)
        self.connect_button.config(text="Connect")

    def _receiver_loop(self, ip, port):
        """Runs on a background thread: connects, reads lines, parses, updates UI."""
        while self.running:
            try:
                self.socket_connection = socket.create_connection((ip, port), timeout=SOCKET_TIMEOUT_SECONDS)
                self.socket_connection.settimeout(SOCKET_TIMEOUT_SECONDS)
                self._set_connection_status(True)

                buffer = ""
                while self.running:
                    try:
                        chunk = self.socket_connection.recv(256).decode("utf-8", errors="ignore")
                    except socket.timeout:
                        continue

                    if not chunk:
                        break  # connection closed by ESP32

                    buffer += chunk
                    while "\n" in buffer:
                        line, buffer = buffer.split("\n", 1)
                        self._handle_packet(line.strip())

            except (OSError, ConnectionRefusedError):
                self._set_connection_status(False)

            if self.running:
                time.sleep(RECONNECT_DELAY_SECONDS)  # retry connection

    # ------------------------------------------------
    # PACKET HANDLING
    # ------------------------------------------------
    def _handle_packet(self, line):
        if not line:
            return

        fields = line.split(",")
        if len(fields) != EXPECTED_FIELD_COUNT:
            return  # ignore malformed/partial packets

        gps_fix_text = "YES" if fields[8] == "1" else "NO"

        display_values = [
            fields[0], fields[1], fields[2] + " m",
            fields[3] + " deg", fields[4] + " deg", fields[5] + " deg",
            fields[6] + " V", fields[7] + " %",
            gps_fix_text, fields[9], fields[10], fields[11] + " dBm"
        ]

        # UI updates must happen on the main thread
        self.root.after(0, self._update_labels, display_values)

    def _update_labels(self, values):
        for field, value in zip(FIELD_NAMES, values):
            self.value_labels[field].config(text=value)

    def _set_connection_status(self, connected):
        self.connected = connected

        def update():
            if connected:
                self.status_canvas.itemconfig(self.status_dot, fill="green")
                self.status_label.config(text="Connected")
            else:
                self.status_canvas.itemconfig(self.status_dot, fill="red")
                self.status_label.config(text="Disconnected")

        self.root.after(0, update)


def main():
    root = tk.Tk()
    app = GroundControlStation(root)
    root.mainloop()


if __name__ == "__main__":
    main()
