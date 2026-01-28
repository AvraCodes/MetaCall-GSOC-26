# MetaCall GSoC 2026 - Multi-Language Parser Project

**Student**: Avra  
**Organization**: MetaCall  
**Project**: Implement Multi-Language Parser using Tree-sitter

## Overview

This repository contains my work for the GSoC 2026 starter task and subsequent development of a static multi-language parser for MetaCall.

### Project Goal

Build a Tree-sitter-based static parser that extracts function/class metadata from source code (before runtime) and outputs it in the same JSON format as MetaCall's `metacall_inspect` API.

## Starter Task Summary

### Objectives Completed

✅ Built MetaCall Core locally (macOS, clang, CMake)  
✅ Enabled Python loader and tested `metacall_inspect`  
✅ Analyzed JSON output structure  
✅ Cross-referenced with MetaCall protocol  
✅ Verified reflect API works without loaders  

### Key Findings

1. **JSON Protocol**: MetaCall's inspect output follows a well-defined schema with modules, functions, classes, signatures, and types
2. **Reflect API**: Can be used programmatically without loaders to create metadata
3. **Integration Path**: Tree-sitter → Reflect API → JSON output (same format as runtime loaders)

## Repository Structure

```
.
├── README.md                      # This file
├── ANALYSIS.md                    # Detailed analysis of metacall_inspect output
├── EXPECTED_OUTPUT.md             # Target JSON format for static parser
├── REFLECT_API_EXPLAINED.md       # Documentation of MetaCall reflect API
├── test_module.py                 # Sample Python file for testing
├── inspect_test.c                 # C program using metacall_inspect
├── inspect_test.py                # Python version (requires py_port)
├── reflect_test.c                 # Reflect API usage example (incomplete)
├── format_json.py                 # JSON formatting utility
└── CMakeLists.txt                 # Build configuration
```

## How to Use

### Prerequisites

- MetaCall Core built locally
- Python 3.x
- clang compiler

### Running the Inspector

1. **Build MetaCall Core** (if not already done):
   ```bash
   cd /path/to/metacall/core
   mkdir build && cd build
   cmake .. -DCMAKE_C_COMPILER=clang -DOPTION_BUILD_LOADERS_PY=ON
   cmake --build . --parallel
   ```

2. **Compile the test program**:
   ```bash
   cd gsoc-2026-starter-task
   clang inspect_test.c \
     -I/path/to/metacall/core/source/metacall/include \
     -L/path/to/metacall/core/build \
     -lmetacalld \
     -Wl,-rpath,/path/to/metacall/core/build \
     -o inspect_test
   ```

3. **Run**:
   ```bash
   ./inspect_test
   ```

### Viewing Formatted Output

```bash
python3 format_json.py
```

## Next Steps

1. Clone `metacall/protocol` and study TypeScript interfaces
2. Design Tree-sitter integration architecture
3. Prototype single-language parser (Python)
4. Implement reflect API integration
5. Validate output against runtime inspection

## Documentation

- [ANALYSIS.md](ANALYSIS.md) - Complete analysis of the inspect system
- [REFLECT_API_EXPLAINED.md](REFLECT_API_EXPLAINED.md) - How to use reflect API without loaders
- [EXPECTED_OUTPUT.md](EXPECTED_OUTPUT.md) - Target schema for the static parser

## Resources

- [MetaCall Core](https://github.com/metacall/core)
- [MetaCall Protocol](https://github.com/metacall/protocol)
- [Tree-sitter](https://tree-sitter.github.io/tree-sitter/)

## License

This work is part of MetaCall GSoC 2026 and follows MetaCall's licensing.
