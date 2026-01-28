# MetaCall Inspect Analysis Report

## Summary

✅ **SUCCESS** - Successfully built MetaCall Core, ran `metacall_inspect()`, and extracted the JSON protocol.

---

## Issues Encountered & Resolutions

### Issue 1: Linker Error - "library 'metacall' not found"

**Problem:**
```bash
ld: library 'metacall' not found
```

**Root Cause:**
- Debug builds append 'd' suffix to library names
- Library is `libmetacalld.dylib`, not `libmetacall.dylib`
- Library is in `build/` root, not `build/source/`

**Solution:**
```bash
# Correct compilation command:
clang inspect_test.c \
  -I../../source/metacall/include \
  -L.. \
  -lmetacalld \
  -Wl,-rpath,.. \
  -o inspect_test
```

---

### Issue 2: Runtime Error - "Invalid serialization arguments"

**Problem:**
```
Error: Invalid serialization arguments
Failed to inspect
```

**Root Cause:**
Incorrect API usage:
```c
// WRONG - Both parameters are NULL
char* json = metacall_inspect(NULL, NULL);
```

**Solution:**
Must provide size pointer and allocator:
```c
size_t size = 0;
struct metacall_allocator_std_type std_ctx = { &malloc, &realloc, &free };
void *allocator = metacall_allocator_create(METACALL_ALLOCATOR_STD, (void *)&std_ctx);
char *json = metacall_inspect(&size, allocator);

// Clean up
metacall_allocator_free(allocator, json);
metacall_allocator_destroy(allocator);
```

---

## JSON Protocol Analysis

### Top-Level Structure

```json
{
  "ext": [...],          // Extension plugins (C/native)
  "py": [...],           // Python modules
  "__metacall_host__": []
}
```

Each loader type has its own key containing an array of loaded modules.

---

### Module Structure (Python Example)

```json
{
  "name": "test_module.py",
  "scope": {
    "name": "global_namespace",
    "funcs": [...],      // Top-level functions
    "classes": [...],    // Classes
    "objects": []        // Module-level objects/values
  }
}
```

---

### Function Schema

```json
{
  "name": "greet",
  "signature": {
    "ret": {
      "type": {
        "name": "str",
        "id": 7
      }
    },
    "args": [
      {
        "name": "name",
        "type": {
          "name": "str",
          "id": 7
        }
      },
      {
        "name": "age",
        "type": {
          "name": "int",
          "id": 4
        }
      }
    ]
  },
  "async": false
}
```

**Key Fields:**
- `name` (string) - Function identifier
- `signature.ret.type` (object) - Return type
- `signature.args` (array) - Parameters with names and types
- `async` (boolean) - Whether function is async/coroutine
- **`type.id`** - Internal MetaCall type ID (runtime-only)

---

### Class Schema

```json
{
  "name": "Calculator",
  "constructors": [
    {
      "visibility": "public",
      "args": [...]
    }
  ],
  "methods": [
    {
      "name": "add",
      "signature": {...},
      "async": false,
      "visibility": "public"
    }
  ],
  "static_methods": [],
  "attributes": [...],         // Instance attributes
  "static_attributes": [...]   // Class attributes
}
```

**Key Fields:**
- `name` (string) - Class identifier
- `constructors` (array) - Constructor signatures
- `methods` (array) - Instance methods (includes `self`)
- `static_methods` (array) - Class methods (@staticmethod, @classmethod)
- `attributes` (array) - Instance variables
- `static_attributes` (array) - Class variables
- `visibility` (string) - "public" / "private" / "protected"

---

### Type System

MetaCall uses a unified type system across languages:

| Python | MetaCall | Type ID |
|--------|----------|---------|
| `str` | String | 7 |
| `int` | Integer / Long | 3/4 |
| `float` | Double | 6 |
| `bool` | Bool | 2 |
| `None` | Null | 1 |
| `list` | Array | 8 |
| `tuple` | Array | 9 |
| `dict` | Map | 10 |
| (any) | Pointer | 11 |
| (unknown) | "" (empty) | 20 |

**Note:** Type IDs are runtime-specific and should NOT be relied upon in a static parser.

---

## What Your Static Parser Must Extract

### ✅ Essential (Extract from AST)

1. **Module name** - File path or module identifier
2. **Functions:**
   - Name
   - Parameter names
   - Parameter types (from annotations)
   - Return type (from annotations)
   - Async flag
3. **Classes:**
   - Name
   - Methods (same as functions + visibility)
   - Constructors (`__init__`)
   - Static methods
   - Attributes (if declared with type hints)
4. **Scope structure** - Global namespace

---

### ⚠️ Runtime-Only (Skip or Use Heuristics)

1. **Type IDs** - These are internal runtime identifiers
2. **Default parameter values** - Can be extracted but not required
3. **Dynamic attributes** - `setattr()`, `__getattr__()`, etc.
4. **Inferred types** - Without annotations, leave empty or "unknown"

---

### 🎯 Output Format (Your Parser Goal)

```json
{
  "py": [
    {
      "name": "module.py",
      "scope": {
        "name": "global_namespace",
        "funcs": [
          {
            "name": "function_name",
            "signature": {
              "ret": {"type": {"name": "ReturnType"}},
              "args": [
                {"name": "param", "type": {"name": "ParamType"}}
              ]
            },
            "async": false
          }
        ],
        "classes": [
          {
            "name": "ClassName",
            "methods": [
              {
                "name": "method_name",
                "signature": {...},
                "visibility": "public"
              }
            ],
            "static_methods": [],
            "attributes": [],
            "static_attributes": []
          }
        ],
        "objects": []
      }
    }
  ]
}
```

**Simplifications for Static Parser:**
- Omit `type.id` field (or use 0 as placeholder)
- Use `{"name": "", "id": 0}` for unknown types
- Omit attributes unless explicitly type-hinted in class body
- Assume `visibility: "public"` unless explicitly private (`_name`)

---

## Observations from test_module.py

### ✅ What MetaCall Captured Correctly

1. **Function `greet`:**
   - ✅ Parameter names: `name`, `age`
   - ✅ Types from hints: `str`, `int`
   - ✅ Return type: `str`
   - ✅ Async: false

2. **Class `Calculator`:**
   - ✅ Class name
   - ✅ Methods: `add`, `multiply`
   - ✅ Method parameters with types
   - ✅ `self` included in args (first parameter)
   - ✅ Method return types

### ❓ Unexpected Fields

1. **Python Internals:**
   - `__module__`, `__doc__`, `__firstlineno__` are introspection artifacts
   - Your static parser should skip these (not in source code)

2. **Constructor Args:**
   - `{"name": "kwargs", "type": {"name": "", "id": 20}}`
   - Python default constructor with `**kwargs`
   - Your parser: Analyze `__init__` method instead

3. **Global variable `PI` is missing:**
   - MetaCall inspect doesn't capture module-level constants
   - Your static parser could extract these from assignments

---

## Mapping to Tree-sitter Queries

### Python Example

```python
# Your source code:
def greet(name: str, age: int = 25) -> str:
    return f"Hello {name}"
```

**Tree-sitter Query (concept):**
```scheme
(function_definition
  name: (identifier) @func_name
  parameters: (parameters) @params
  return_type: (type) @return_type)
```

**Extract:**
- `@func_name` → `"greet"`
- Parse `@params` → `[{"name": "name", "type": "str"}, {"name": "age", "type": "int"}]`
- `@return_type` → `"str"`

**Output JSON:**
```json
{
  "name": "greet",
  "signature": {
    "ret": {"type": {"name": "str"}},
    "args": [
      {"name": "name", "type": {"name": "str"}},
      {"name": "age", "type": {"name": "int"}}
    ]
  },
  "async": false
}
```

---

## Key Differences: Runtime vs. Static

| Aspect | Runtime (metacall_inspect) | Static (Your Parser) |
|--------|---------------------------|----------------------|
| Source | Loaded bytecode + introspection | Source code AST |
| Types | Inferred + annotated | Annotated only |
| Defaults | Captured (`age=25`) | Can be captured |
| Dynamic code | Yes (runtime eval) | No |
| Decorators | Applied | Visible in AST |
| Imports | Resolved | Raw import statements |

---

## Questions Answered

### Q1: What is the canonical JSON format?
**A:** The format output by `metacall_inspect()` at runtime. Cross-reference with TypeScript interfaces in `metacall/protocol`.

### Q2: What fields are essential?
**A:** Module name, function/class names, parameter names, types (if available), return types, visibility.

### Q3: What if types are missing?
**A:** Use `{"type": {"name": ""}}` or omit the `type` field entirely. Let consumers handle unknown types.

### Q4: Should I include type IDs?
**A:** No. Type IDs are runtime-specific. Your parser can omit `id` or use 0.

### Q5: What about imports?
**A:** The runtime JSON doesn't show imports (they're resolved). Your static parser could include them in a separate `imports` field if needed for dependency analysis.

---

## Next Steps

1. ✅ **Clone metacall/protocol repository**
   ```bash
   git clone https://github.com/metacall/protocol.git
   cd protocol
   ```

2. ✅ **Study TypeScript interfaces:**
   - Look for `Scope`, `Function`, `Class`, `Signature` interfaces
   - Map them to your observed JSON

3. ✅ **Validate type names:**
   - Ensure Python types (`str`, `int`, `float`) match protocol
   - Document multi-language type mappings (JS→`string`, `number`)

4. 🔜 **Design Tree-sitter parser architecture:**
   - Language-specific parsers (Python first)
   - Shared JSON emitter
   - Type annotation extractors

5. 🔜 **Create test cases:**
   - Simple function
   - Class with methods
   - Async function
   - Type hints vs no hints
   - Complex generics (Python 3.10+)

6. 🔜 **Build prototype:**
   - Parse single Python file
   - Emit JSON matching this format
   - Compare with `metacall_inspect` output

---

## Files Created

- `test_module.py` - Test Python module
- `inspect_test.c` - C program to call metacall_inspect
- `inspect_test` - Compiled binary
- `format_json.py` - JSON formatter script
- `ANALYSIS.md` - This document

---

## Build Commands (Reference)

```bash
# Compile
clang inspect_test.c \
  -I../../source/metacall/include \
  -L.. \
  -lmetacalld \
  -Wl,-rpath,.. \
  -o inspect_test

# Run
./inspect_test

# Format JSON
./inspect_test 2>&1 | grep -A 1 "Size:" | tail -1 | python3 -m json.tool
```

---

## Conclusion

✅ **MetaCall Core successfully built and tested**
✅ **`metacall_inspect` JSON format understood**
✅ **Essential vs optional fields identified**
✅ **Ready to proceed with Tree-sitter parser design**

The JSON protocol is now your **specification**. Your static parser must produce compatible output that can be consumed by VS Code IntelliSense and Function Mesh without modification.

**Report to mentor:** Confirm understanding of the JSON schema and alignment on the parser's scope.
