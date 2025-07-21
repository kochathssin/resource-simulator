# System Simulation Configuration Guide

This document explains how to configure and use the `config.json` file for the system simulation tool. The configuration file defines workflows containing tasks that simulate various system operations including memory allocation, CPU workload, and I/O operations.

## Configuration File Structure

The configuration file uses JSON format with the following structure:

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

## Task Configuration

Each task in the workflows array contains five main sections:

### 1. Task Identification
- **name**: String identifier for the task (e.g., "Simulation A", "Simulation B")

### 2. Memory Allocation Configuration

The `memory` array defines memory allocation operations:

```json
{
  "time": 3,
  "size": 10000,
  "linear": false
}
```

**Parameters:**
- **time**: Duration in seconds for the memory operation
- **size**: Memory size in MB to allocate
- **linear**: Boolean flag determining allocation behavior
  - `true`: Linear allocation with 10ms delays between memory blocks
  - `false`: Immediate allocation without delays

**Example:**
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

### 3. CPU Workload Configuration

The `CPUWork` array defines CPU intensive operations:

```json
{
  "time": 3,
  "intensity": 25,
  "cycles": false
}
```

**Parameters:**
- **time**: Duration in seconds for CPU operation
- **intensity**: CPU utilization percentage (0-100)
- **cycles**: Boolean flag determining CPU usage pattern
  - `true`: Sleep-based cycles (sleeps for calculated time, then runs intensive task)
  - `false`: Multi-threaded approach (spawns threads based on CPU cores and intensity)

**Example:**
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

### 4. File Configuration

**Input Files:**
```json
"inputFiles": [
  "input1.txt",
  "input2.txt"
]
```

**Output Files:**
```json
"outputFiles": [
  "output1.txt",
  "output3.txt"
]
```

These arrays specify the files used for I/O operations during simulation.

### 5. I/O Operations Configuration

The `I/Ospecifcs` array defines file I/O operations:

```json
{
  "time": 2,
  "rdTR": 230,
  "wrtTR": [200, 109]
}
```

**Parameters:**
- **time**: Duration in seconds for I/O operation
- **rdTR**: Read transfer rate in MB/s
  - Can be a single value: `230`
  - Can be an array: `[200, 109]` (for multiple input files)
- **wrtTR**: Write transfer rate in MB/s
  - Can be a single value: `500`
  - Can be an array: `[200, 109]` (for multiple output files)

**Example:**
```json
"I/Ospecifcs": [
  {
    "time": 2,
    "rdTR": 230,
    "wrtTR": [200, 109]
  },
  {
    "time": 3,
    "rdTR": 500,
    "wrtTR": 500
  }
]
```

## Complete example of a task configuration

```json
{
  "name": "Example Task",
  "memory": [
    {
      "time": 3,
      "size": 5000,
      "linear": false
    },
    {
      "time": 2,
      "size": 1000,
      "linear": true
    }
  ],
  "CPUWork": [
    {
      "time": 4,
      "intensity": 50,
      "cycles": false
    },
    {
      "time": 3,
      "intensity": 75,
      "cycles": true
    }
  ],
  "inputFiles": [
    "input1.txt",
    "input2.txt"
  ],
  "outputFiles": [
    "output1.txt"
  ],
  "I/Ospecifcs": [
    {
      "time": 2,
      "rdTR": [100, 200],
      "wrtTR": 150
    },
    {
      "time": 3,
      "rdTR": 300,
      "wrtTR": 250
    }
  ]
}
```

## Execution Order

For each task, the simulation executes operations in the following order:

1. **I/O Operations**: All I/O specifications are processed sequentially
2. **Memory Allocation**: All memory operations are processed sequentially
3. **CPU Workload**: All CPU work operations are processed sequentially

## Output Files

The simulation generates the following output files:

- `{TaskName}.csv`: Memory allocation data with columns: size, time
- `{TaskName}IO.csv`: I/O operation data with columns: BytesRead, BytesWritten, Time(s), ReadBandwidth(KB/s), WriteBandwidth(KB/s)

## Notes

- Memory sizes are specified in MB but internally converted to bytes
- Transfer rates are specified in MB/s
- For write operations above 350 MB/s, a multiplication factor of 2 is applied due to platform-specific optimizations
- The `linear` flag in memory allocation affects timing behavior with 10ms delays between blocks
- CPU cycles mode calculates sleep time based on target percentage and available CPU time

## Usage

- Create or modify the `config.json` file with your desired task configurations
- Ensure input files exist in the working directory