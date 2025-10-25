# Network Monitor (Simple Educational Tool)

This small C++ project demonstrates a simple network packet capture, display, dissection, filtering, and replay pipeline using raw sockets and in-memory queues.

> Warning: The code uses Linux raw sockets (AF_PACKET) and low-level headers; it requires root privileges and runs on Linux. It is not directly compatible with Windows.

## Features

- Capture raw Ethernet frames from a network interface (requires root).
- Store captured frames in a circular packet queue.
- Dissect packets to identify layers (Ethernet, IPv4/IPv6, TCP/UDP).
- Filter packets by source/destination IP and size threshold.
- Replay filtered packets with basic retry and backup mechanics.
- Simple console UI to exercise the pipeline.

## Project structure

- `includes/`
  - `CaptureManager.hpp` — Raw socket capture manager and capture loop.
  - `DisplayManager.hpp` — Console display helpers (packet lists, dissected layers, delays).
  - `Dissector.hpp` — Simple dissector using a PacketStack abstraction.
  - `FilterManager.hpp` — Packet filtering logic by IP and size threshold.
  - `Packet.hpp` — Packet model (raw data, metadata, layers, timestamp).
  - `PacketQueue.hpp` — Fixed-size circular queue for packets.
  - `PacketStack.hpp` — Tiny LIFO stack used by the dissector.
  - `ReplayManager.hpp` — Simulated packet replay and retry/backup handling.

- `src/`
  - `CaptureManager.cpp` — Implementation of raw socket capture (AF_PACKET).
  - `DisplayManager.cpp` — Implementation of console display methods.
  - `Dissector.cpp` — Implementation of the dissector.
  - `FilterManager.cpp` — Implementation of filtering logic.
  - `Packet.cpp` — Implementation of the Packet model.
  - `PacketQueue.cpp` — Implementation of the circular packet queue.
  - `ReplayManager.cpp` — Implementation of replay logic and simulated send.
  - `main.cpp` — Console menu driver demonstrating features.
  - `testAll` — (present in repository; run if applicable)

- `MakeFIle` — Project Makefile (if present/usable on your system).

## Build (Linux)

This project uses only the standard library and system headers. To compile on a Linux machine with g++:

```bash
# from the project root
g++ -std=c++17 src/*.cpp -Iincludes -o network_monitor -pthread
```

Notes:
- The code uses Linux headers like `<netinet/if_*.h>`, `AF_PACKET`, and `ethhdr` — so compile on Linux.
- You may need additional flags on some distributions, but the above is a minimal command.

If a `Makefile` is provided, you can try:

```bash
make
```

## Run (Linux, root required)

Capturing with raw sockets requires root privileges. Run the compiled binary as root (or with sudo):

```bash
sudo ./Network Monitor
```

The program presents a simple menu with options to start/stop capture, show captured packets, dissect, filter, display with simulated delays, and replay packets.

Important runtime notes:
- The `CaptureManager` uses `AF_PACKET` and `recvfrom` directly; it will only work on Linux.
- The default interface in `main.cpp` is `eth0`; change it to your interface (for example `wlan0`) before capturing.
- Running as root is required to open a raw socket.

## Usage hints

- Start capture (option 1) — the program will capture for a preset duration in the demo loop. You can modify `main.cpp` if you want interactive continuous capture.
- Use option 4 to dissect packets — the dissector prints layer names discovered.
- Use option 5 to filter packets by source/destination IP and size threshold.
- Use option 7 to replay filtered packets; the replay simulates occasional failures and uses a backup queue.

## Platform limitations and portability

- This code targets Linux. The raw socket approach (`AF_PACKET`) is Linux-specific.
- To port to other OSes (macOS/Windows), use `libpcap`/`WinPcap`/`Npcap` for packet capture and adjust headers/logic accordingly.

## Tests and further development

- There is a `testAll` binary (check `src/testAll`) — run it if present to exercise unit-like functionality.
- Consider adding unit tests (Catch2/GoogleTest) for `PacketQueue`, `FilterManager`, and `ReplayManager`.
- Improve error handling and add graceful shutdown signals (SIGINT) handling for the capture thread.

## Contribution

This is a small educational repo. Feel free to open issues or submit pull requests to improve portability, robustness, and tests.

## How to run

Two quick ways to run the project:

- Run the precompiled `testAll` executable (if present):
  - PowerShell / Windows: `.\testAll.exe` or `.\src\testAll.exe` (adjust path if the binary lives in `src/`)
  - macOS / Linux: `./testAll` or `./src/testAll`

- Compile and run the main program (example commands):
  - C++ (g++ example - Windows/PowerShell with MinGW or Linux/macOS):
    - Compile (Windows PowerShell):
      - `g++ -std=c++17 src\\*.cpp -Iincludes -o network_monitor.exe -pthread`
      - Run: `.\network_monitor.exe`
    - Compile (Linux/macOS):
      - `g++ -std=c++17 src/*.cpp -Iincludes -o network_monitor -pthread`
      - Run (Linux, root required for capture): `sudo ./network_monitor`

  - Java (if the project had Java sources):
    - `javac Main.java`
    - `java Main`



