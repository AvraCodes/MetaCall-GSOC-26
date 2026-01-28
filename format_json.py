#!/usr/bin/env python3
import json
import sys

# Read the raw JSON from the inspect_test output
raw = """{"ext":[{"name":"plugin_extension","scope":{"name":"global_namespace","funcs":[{"name":"plugin_load_from_path","signature":{"ret":{"type":{"name":"Int","id":3}},"args":[{"name":"","type":{"name":"String","id":7}},{"name":"","type":{"name":"Pointer","id":11}}]},"async":false}],"classes":[],"objects":[]}},{"name":"plugins/backtrace_plugin/backtrace_plugin","scope":{"name":"global_namespace","funcs":[],"classes":[],"objects":[]}},{"name":"plugins","scope":{"name":"global_namespace","funcs":[],"classes":[],"objects":[]}}],"py":[{"name":"test_module.py","scope":{"name":"global_namespace","funcs":[{"name":"greet","signature":{"ret":{"type":{"name":"str","id":7}},"args":[{"name":"name","type":{"name":"str","id":7}},{"name":"age","type":{"name":"int","id":4}}]},"async":false}],"classes":[{"name":"Calculator","constructors":[{"visibility":"public","args":[{"name":"kwargs","type":{"name":"","id":20}}]}],"methods":[{"name":"add","signature":{"ret":{"type":{"name":"float","id":6}},"args":[{"name":"self","type":{"name":"","id":20}},{"name":"a","type":{"name":"float","id":6}},{"name":"b","type":{"name":"float","id":6}}]},"async":false,"visibility":"public"},{"name":"multiply","signature":{"ret":{"type":{"name":"float","id":6}},"args":[{"name":"self","type":{"name":"","id":20}},{"name":"x","type":{"name":"float","id":6}},{"name":"y","type":{"name":"float","id":6}}]},"async":false,"visibility":"public"}],"static_methods":[],"attributes":[{"name":"__module__","type":{"name":"str","id":7},"visibility":"public"},{"name":"__doc__","type":{"name":"str","id":7},"visibility":"public"},{"name":"__firstlineno__","type":{"name":"int","id":4},"visibility":"public"},{"name":"__static_attributes__","type":{"name":"tuple","id":9},"visibility":"public"}],"static_attributes":[{"name":"__module__","type":{"name":"str","id":7},"visibility":"public"},{"name":"__doc__","type":{"name":"str","id":7},"visibility":"public"},{"name":"__firstlineno__","type":{"name":"int","id":4},"visibility":"public"},{"name":"__static_attributes__","type":{"name":"tuple","id":9},"visibility":"public"}]}],"objects":[]}}],"__metacall_host__":[]}"""

parsed = json.loads(raw)
print(json.dumps(parsed, indent=2))

# Print a focused view of the test_module.py data
print("\n\n=== FOCUSED VIEW: test_module.py ===\n")
for loader in parsed.get("py", []):
    if loader["name"] == "test_module.py":
        print(json.dumps(loader, indent=2))
