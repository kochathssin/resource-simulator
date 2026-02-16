# Resource Simulator

A configurable system simulator written in C++ for testing and benchmarking memory, CPU, and I/O workloads via JSON-defined tasks. This tool allows you to define complex simulation workflows in a JSON configuration file to model realistic application resource usage patterns.

---

## 📋 Overview

The Resource Simulator is designed for developers, system administrators, and performance engineers who need to:

- **Benchmark applications** under various workload conditions
- **Profile system behavior** with controlled resource allocation
- **Test performance** across different hardware configurations
- **Simulate real-world scenarios** with customizable CPU, memory, and I/O patterns
- **Analyze resource utilization** through detailed CSV-based logging

Perfect for educational purposes, performance testing, and system optimization studies.

---

## ✨ Features

### Memory Simulation
- **Configurable allocation sizes** (in MB)
- **Linear allocation mode**: Gradual memory allocation with 10ms delays between blocks
- **Immediate allocation mode**: Fast bulk memory allocation
- **CSV logging** of memory usage over time
- **Customizable duration** for each memory operation

### CPU Workload Simulation
- **Two operation modes**:
  - **Cycle Mode**: Sleep-based cycles with configurable CPU utilization percentage
  - **Thread Mode**: Multi-threaded approach with CPU core affinity (Windows optimized)
- **Intensity control** (0-100% CPU utilization)
- **Duration-based execution**
- **Performance timing and logging**

### I/O Operations Simulation
- **Multi-file support** for input and output operations
- **Configurable transfer rates** (MB/s) for read and write operations
- **Real-time bandwidth control**
- **CSV performance logging** including:
  - Bytes read/written
  - Elapsed time
  - Read/Write bandwidth in KB/s
- **Support for varying transfer rates** across multiple files

### Workflow Management
- **Multiple task execution** in a single configuration
- **Sequential task processing**
- **Independent task logging** with timestamped CSV files
- **Task-specific resource tracking

---

## 🏗️ Project Structure

```
resource-simulator/
├── main.cpp                    # Main entry point - orchestrates workflow execution
├── config.json                 # Configuration file with task definitions
├── CPUTask.h/cpp               # CPU workload simulation implementation
├── IOTasks.h/cpp               # I/O operations simulation
├── MemoryAllocator.h/cpp       # Memory allocation management
├── JsonParsers.h/cpp           # JSON configuration parsing
├── TransferRateController.h/cpp # Bandwidth control for I/O operations
├── CONFIG_README.md            # Detailed configuration guide
└── CMakeLists.txt              # CMake build configuration
```

---

## 🚀 Getting Started

### Prerequisites
- C++17 or higher
- CMake 3.10 or higher
- nlohmann/json library (for JSON parsing)
- Windows or Linux environment

### Building the Project

```bash
git clone https://github.com/kochathssin/resource-simulator.git
cd resource-simulator
mkdir build
cd build
cmake ..
make
```

### Running the Simulator

```bash
./resource-simulator
# The tool will:
# 1. Read config.json
# 2. Parse workflow and tasks
# 3. Execute each task sequentially
# 4. Generate CSV logs with performance metrics
```

---

## ⚙️ Configuration Guide

### Basic Structure

Create a `config.json` file with the following structure:

```json
{
  "workflows": {
    "tasks": [
      {
        "name": "Task Name",
        "memory": [...],
        "CPUWork": [...],
        "inputFiles": [...],
        "outputFiles": [...],
        "I/Ospecifcs": [...]
      }
    ]
  }
}
```

### Memory Allocation Configuration

```json
{
  "time": 3,
  "size": 10000,
  "linear": false
}
```

- **time**: Duration in seconds for the memory operation
- **size**: Memory size in MB to allocate
- **linear**: Boolean (`true` for linear allocation, `false` for immediate allocation)

Example:
```json
"memory": [
  {
    "time": 3,
    "size": 10000,
    "linear": false
  },
  {
    "time": 3,
    "size": 350,
    "linear": true
  }
]
```

### CPU Workload Configuration

```json
{
  "time": 3,
  "intensity": 25,
  "cycles": false
}
```

- **time**: Duration in seconds for CPU operation
- **intensity**: CPU utilization percentage (0-100)
- **cycles**: Boolean (`true` for cycle mode; `false` for thread mode)

Example:
```json
"CPUWork": [
  {
    "time": 5,
    "intensity": 15,
    "cycles": true
  },
  {
    "time": 3,
    "intensity": 75,
    "cycles": false
  }
]
```

### File Configuration

#### Input Files:
```json
"inputFiles": [
  "input1.txt",
  "input2.txt"
]
```
#### Output Files:
```json
"outputFiles": [
  "output1.txt",
  "output3.txt"
]
```

These arrays specify the files used for I/O operations during simulation.

### I/O Operations Configuration

```json
{
  "time": 2,
  "rdTR": 230,
  "wrtTR": [200, 109]
}
```

- **time**: Duration in seconds for I/O operation
- **rdTR**: Read transfer rate in MB/s (single value or array)
- **wrtTR**: Write transfer rate in MB/s (single value or array)

Example:
```json
"I/Ospecifcs": [
  {
    "time": 2,
    "rdTR": 230,
    "wrtTR": 150
  },
  {
    "time": 3,
    "rdTR": 55,
    "wrtTR": 24
  }
]
```

For detailed configuration examples, see [CONFIG_README.md](CONFIG_README.md).

---

## 📊 Output & Logging

The simulator generates CSV files for analysis:

### Memory Logs
- **Format**: `{TaskName}.csv`
- **Columns**: size, time
- **Usage**: Track memory allocation patterns over time

### I/O Logs
- **Format**: `{TaskName}IO.csv`
- **Columns**: BytesRead, BytesWritten, Time(s), ReadBandwidth(KB/s), WriteBandwidth(KB/s)
- **Usage**: Analyze I/O performance and bandwidth utilization

Example Output:
```
BytesRead,BytesWritten,Time(s),ReadBandwidth(KB/s),WriteBandwidth(KB/s)
241500000,150000000,2.145,112500,70000
```

---

## 💡 Use Cases

1. **Performance Benchmarking**: Test how applications handle various workload combinations
2. **System Profiling**: Understand resource bottlenecks and optimization opportunities
3. **Capacity Planning**: Simulate future workloads to determine hardware requirements
4. **Educational**: Learn about resource allocation and system behavior
5. **CI/CD Testing**: Integrate into build pipelines for consistent performance testing

---

## 🔧 Platform Support

- **Windows**: Full support with CPU core affinity optimization
- **Linux**: Supported (thread mode defaults to single-threaded with 8-core fallback)
- **macOS**: Supported with limitations on thread mode

---

## 📝 Example Configuration

See `config.json` for complete examples including:
- **Simulation A**: Multi-operation task with varying memory, CPU, and I/O patterns
- **Simulation F**: Complex workload with sequential CPU and memory operations

---

## 🤝 Contributing

Contributions are welcome! Please feel free to submit pull requests or open issues for bugs and feature requests.

---

## 📄 License

This project is open source and available under an open license.

---

## 👤 Author

**kochathssin** - [GitHub Profile](https://github.com/kochathssin)

---

## 📮 Support

For questions, issues, or suggestions, please open an issue on the [GitHub repository](https://github.com/kochathssin/resource-simulator/issues).

---

**Last Updated**: 2026-02-16 14:13:21