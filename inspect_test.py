#!/usr/bin/env python3
"""
Simple Python script to test metacall_inspect using MetaCall's Python port.
Much easier than writing C code!
"""

import sys
import json

# Add the py_port to Python path
sys.path.insert(0, '/Users/avra/metacall/core/build/source/ports/py_port')

from metacall import metacall_load_from_file, metacall_inspect

# Load the Python test module
metacall_load_from_file('py', ['test_module.py'])

# Call metacall_inspect - returns a Python dict (not JSON string!)
metadata = metacall_inspect()

# Pretty print the result
print("=== MetaCall Inspect Output (Python Dict) ===\n")
print(json.dumps(metadata, indent=2))

# Focus on just the test_module.py data
print("\n\n=== test_module.py Only ===\n")
if 'py' in metadata:
    for module in metadata['py']:
        if 'test_module.py' in module['name']:
            print(json.dumps(module, indent=2))
