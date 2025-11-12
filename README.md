# Real-Time Drone Telemetry Simulator (Single Drone Version)

Qt Widgets desktop app that simulates and displays real-time telemetry for a **single drone**.
The app is modular, multithreaded, uses a 500 ms update cadence, and showcases several classic design patterns.

https://github.com/yourname/qt-drone-telemetry-sim

> Tested with Qt 6.5+ and CMake 3.16+ on Linux. Should work similarly on Windows/macOS with a Qt 6 toolchain.

## Build & Run (CMake)

```bash
# Configure
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release

# Build all (app + tests)
cmake --build build -j

# Run the app
./build/src/DroneTelemetrySim

# Run tests
ctest --test-dir build/tests -V
```

If Qt is not found, ensure your environment is set (e.g. `source ~/Qt/6.5.0/gcc_64/bin/qt-env.sh` or use your platform's Qt setup).

## What you get

- **Telemetry shown in the GUI** (updated every 500 ms):
  - Drone ID
  - Latitude, Longitude
  - Altitude
  - Heading (°)
  - Speed (m/s)
  - Battery (%)
  - GPS Fix Status (No Fix / 2D / 3D)
- **Toggle** to “Simulate Failure”:
  - Drops GPS fix status
  - Rapidly reduces battery
- **Strategy selector**: choose different movement behaviors (Hovering, Random Walk)
- **Start/Stop** simulation
- **Threaded worker** ensures the UI stays responsive
- **Centralized file logger** (`app.log`)

## Design Patterns Used

### 1) Observer – UI updates from drone data model
- `DroneModel` is a `QObject` emitting `telemetryUpdated(const Telemetry&)` whenever values change.
- `MainWindow` observes the model via Qt signals/slots and updates labels live.
- Files: `src/DroneModel.*`, `src/MainWindow.*`

### 2) Factory – Create the drone movement strategy
- `SimulatorFactory::create(const QString&)` returns a concrete `MovementStrategy` (e.g., Hovering, Random Walk).
- Files: `src/SimulatorFactory.*`, `src/Strategies.*`

### 3) Strategy – Different drone movement behaviors
- `MovementStrategy` interface with `step(Telemetry&, bool failure)`.
- Implementations:
  - `HoverStrategy`: minimal drift, slow battery drain.
  - `RandomWalkStrategy`: randomized heading/speed within limits.
- Files: `src/Simulator.h`, `src/Strategies.*`

### 4) Singleton – Centralized Logger
- `Logger::instance()` returns a thread-safe singleton writing to `app.log` and forwarding to `qDebug()`.
- Files: `src/Logger.*`

## Architecture Overview

```
+----------------+     signal: telemetryUpdated     +-------------+
|  SimulatorWorker|  ------------------------------> |  MainWindow |
|  (QThread +     |                                 |  (labels,   |
|   QTimer 500 ms)|    setTelemetry()                |  controls)  |
+--------+------- +                                 +------+------ +
         |   uses Strategy via Factory                      ^
         |                                                  |
    step(Telemetry&)                                        |
         v                                                  |
  +------+-------------------+                              |
  |  MovementStrategy        |                              |
  |  (Hover/RandomWalk)      |                              |
  +--------------------------+                              |
               ^                                           |
               | updates                                   |
         +-----+----+                                      |
         | DroneModel| -- emits telemetryUpdated ----------+
         +---------- +

Logger (Singleton) logs events from UI and worker threads.
```

## Tests

Located under `tests/` using `Qt::Test`:
- `test_simulation.cpp` checks:
  - Battery drains faster during failure mode
  - GPS fix drops during failure
  - Strategy switching changes heading/speed variance

> Tests target logic/simulation only; UI isn’t tested.

## Notes

- The simulation uses small geographic deltas computed from speed and heading; no geodesic library required.
- Update cadence is fixed at **500 ms** via `QTimer` in the worker thread.
- Thread-safety: model is owned by GUI; worker emits signals with immutable `Telemetry` copies. Updates are dispatched to the GUI thread by Qt's queued connections.

MIT License.
