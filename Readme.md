# Data Collection Service

## Requirements

The Data Collection Service is a Linux-based C++ application that collects and aggregates real-time market data from Binance's WebSocket API. The service must operate stably 24/7, handling all potential failure modes such as network disconnections, parsing errors, and queue overflows.

### Core Functionality
- Connect to Binance's public WebSocket streams (no authentication required).
- Subscribe to multiple market trade streams (e.g., `btcusdt@trade`, `ethusdt@trade`).
- Aggregate statistics in real-time for each trading pair:
  - Number of trades
  - Total volume (sum of `price × quantity`)
  - Minimum and maximum price
  - Count of buyer-initiated vs. seller-initiated trades
- Perform aggregation using fixed time windows based on exchange timestamps (e.g., 1-second windows).
- Write aggregated statistics to a file every N seconds (wall-clock time).
- Skip writing statistics for trading pairs that have not received any trades since the last write.
- Output format:
  ```
  timestamp=2026-01-12T14:23:20Z
  symbol=BTCUSDT trades=154 volume=23.51 min=43012.1 max=43189.4 buy=82 sell=72
  symbol=ETHUSDT trades=231 volume=112.7 min=2289.2 max=2301.8 buy=120 sell=111
  ```

### Configuration
- Read configuration from a file (any format acceptable):
  - List of trading pairs to subscribe to
  - Aggregation window duration in milliseconds
  - Serialization interval in milliseconds

### Technical Constraints
- C++11 or later
- Use standard library (`std`) and Boost
- Target platform: Linux
- Permitted open-source libraries: WebSocket, JSON (e.g., RapidJSON, nlohmann/json), configuration, logging, unit testing
- Build system: Conan and CMake

### Data Source
- Binance WebSocket API: https://developers.binance.com/docs/binance-spot-api-docs/web-socket-streams
- Note: Binance may drop subscribed streams; the service must detect and handle such events (e.g., via heartbeat monitoring or stream silence detection).

### Testing and Quality
- Covered with comprehensive unit tests
- Architecture must be justified and documented

## Overview

The Data Collection Service is a high-performance, multi-threaded application designed for real-time data collection from cryptocurrency exchanges, specifically Binance. It employs a decoupled architecture to ensure efficient data ingestion, processing, and persistence without blocking the primary data stream.

## System Architecture

The system is built around a producer-consumer pattern with multiple threads handling distinct responsibilities:

### Configuration Management
- **ConfigLoader**: A singleton class responsible for parsing user-defined configurations from a JSON file. This allows for flexible, runtime-adjustable parameters such as aggregation windows, serialization intervals, and connection settings.

### Data Ingestion
- **WebSocket Client**: Establishes a persistent connection to Binance's WebSocket API using specified trade parameters. Responses are immediately pushed to a lock-free Boost queue to prevent blocking the network stream.

### Data Processing Pipeline
- **Parser Thread**: Consumes raw messages from the input queue, extracts trade information, and performs deduplication based on trade IDs. Valid trade events are forwarded to the trade queue.
- **Aggregator Thread**: Processes trade events from the trade queue, aggregating statistics over configurable time windows. This component maintains in-memory state for real-time analytics.

### Data Persistence
- **Stats Writer**: A dedicated component that periodically serializes aggregated statistics to disk at user-defined intervals. This ensures data durability while maintaining system performance.

### Monitoring and Metrics
- **Monitoring Thread**: Provides runtime visibility into system health, tracking queue drops, parse errors, and other key metrics. Outputs are logged to stdout for external monitoring systems.

### Threading Model
The application utilizes four primary threads:
1. Network thread for WebSocket communication
2. Parser thread for data extraction and validation
3. Aggregator thread for statistical computation
4. Monitoring thread for system observability

All threads operate concurrently, communicating through lock-free queues to minimize contention and ensure high throughput.

## Architectural Rationale

The architecture is designed to address the challenges of high-frequency, real-time data processing in financial markets:

### Producer-Consumer Pattern
- **Decoupling**: Separates data ingestion from processing, allowing the WebSocket client to continuously stream data without waiting for downstream processing.
- **Scalability**: Each stage can be optimized independently, and additional consumer threads can be added if processing becomes a bottleneck.
- **Fault Isolation**: Failures in one component (e.g., parsing errors) don't block the entire pipeline.

### Lock-Free Queues
- **Performance**: Eliminates the overhead of mutexes and condition variables, critical for microsecond-level latency requirements.
- **Throughput**: Boost's lock-free implementation ensures high throughput under concurrent access patterns.
- **Reliability**: Prevents deadlocks and priority inversion issues common in traditional locking approaches.

### Multi-Threaded Design
- **Resource Utilization**: Leverages multi-core architectures to parallelize I/O-bound (network) and CPU-bound (parsing/aggregation) operations.
- **Responsiveness**: Network operations don't block computational tasks, maintaining real-time performance.
- **Modularity**: Each thread has a single responsibility, simplifying debugging and maintenance.

### In-Memory Aggregation with Periodic Persistence
- **Real-Time Analytics**: Maintains current state in memory for immediate access while batching writes to disk.
- **I/O Efficiency**: Reduces disk I/O frequency through configurable serialization intervals, minimizing performance impact.
- **Data Integrity**: Ensures statistics are written atomically, preventing partial writes during system interruptions.

### Dedicated Monitoring Thread
- **Observability**: Provides runtime metrics for queue health, error rates, and system performance.
- **Operational Support**: Enables integration with monitoring systems for alerting and capacity planning.
- **Debugging**: Facilitates identification of bottlenecks and data quality issues in production.

This design prioritizes performance, reliability, and maintainability for mission-critical financial data processing.

## Installation

### Dependencies
Install required dependencies using Conan:

```bash
conan profile detect
conan install . --output-folder=build --build=missing
```

## Building

Configure the project with CMake:

```bash
cmake -B build -S . \
  -DCMAKE_TOOLCHAIN_FILE=build/conan_toolchain.cmake \
  -DCMAKE_BUILD_TYPE=Release
```

Build the project:

```bash
cmake --build build
```

## Running

Execute the data collector:

```bash
./build/src/data_collector
```

## Testing

Run the test suite using CTest:

```bash
ctest --test-dir build --output-on-failure
```

## Configuration

The application is configured via `config.json`. Key parameters include:
- Aggregation window duration
- Serialization interval
- WebSocket connection settings
- Trade symbol filters

Refer to the configuration file for detailed options.