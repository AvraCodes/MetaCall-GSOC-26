# MetaCall Reflect API - Direct Usage (No Loaders)

## What You Asked For

You wanted to confirm: **Can I use MetaCall's reflect API to create function metadata programmatically, without any loaders?**

**Answer: YES ✓**

## Proof

The existing test `reflect-scope-testd` proves this. It creates functions manually using the reflect API and serializes them to JSON.

## How It Works

### 1. Initialize (No Loaders)

```c
// No loaders - just core MetaCall
metacall_initialize();
```

### 2. Create a Scope (Module)

```c
scope sp = scope_create("test_module");
```
- A scope is like a Python module or JS file
- Contains functions, classes, objects

### 3. Create Types

```c
type string_type = type_create(TYPE_STRING, "String", NULL, NULL);
type int_type = type_create(TYPE_INT, "Integer", NULL, NULL);
```
- Define parameter and return types
- MetaCall has a unified type system across languages

### 4. Create Function Interface (Mock Implementation)

```c
// Minimal interface - function won't actually execute
function_interface mock_function_singleton() {
    static struct function_interface_type interface = {
        &create_callback,   // Setup
        &invoke_callback,   // Execute (stub)
        &await_callback,    // Async (stub)
        &destroy_callback   // Cleanup
    };
    return &interface;
}
```
- This is the execution layer (not needed for static analysis)
- You provide stubs that do nothing

### 5. Create Function

```c
function_impl impl = malloc(sizeof(struct function_impl_type));
function f = function_create("greet", 2, impl, &mock_function_singleton);
```
- `"greet"` - function name
- `2` - number of parameters
- `impl` - implementation data (can be empty)
- `&mock_function_singleton` - execution interface (stubbed)

### 6. Set Signature (After Creation)

```c
signature sig = function_signature(f);  // Get the function's signature object
signature_set(sig, 0, "name", string_type);  // Parameter 0: name (String)
signature_set(sig, 1, "age", int_type);      // Parameter 1: age (Integer)
signature_set_return(sig, string_type);       // Return: String
```

### 7. Register in Scope

```c
value func_value = value_create_function(f);  // Wrap in a value
scope_define(sp, "greet", func_value);        // Add to scope
```

### 8. Serialize

```c
// Use serial API directly on the scope
serial s = serial_create("rapid_json");
char *json = serial_serialize_scope(s, sp);
printf("%s\n", json);
```

**OR** if scope is registered globally:

```c
char *json = metacall_inspect(&size, allocator);
```

## Output Example

```json
{
  "name": "test_module",
  "funcs": [
    {
      "name": "greet",
      "signature": {
        "ret": {
          "type": {
            "name": "String",
            "id": 7
          }
        },
        "args": [
          {
            "name": "name",
            "type": {
              "name": "String",
              "id": 7
            }
          },
          {
            "name": "age",
            "type": {
              "name": "Integer",
              "id": 3
            }
          }
        ]
      },
      "async": false
    }
  ],
  "classes": [],
  "objects": []
}
```

## Your Tree-sitter Integration Path

```
Tree-sitter Parse
      ↓
Extract AST Info (function names, params, types)
      ↓
Call Reflect API (scope_create, function_create, signature_set)
      ↓
Serialize (metacall_inspect or serial_serialize_scope)
      ↓
JSON Output (same format as runtime loaders)
```

## Key Insight

The reflect API is a **programmatic interface for creating metadata**. 

- **Loaders** (py_loader, js_loader) use this internally
- **You can use it directly** without loaders
- Your Tree-sitter parser will call the same API the loaders call

## Existing Test Reference

File: `/Users/avra/metacall/core/source/tests/reflect_scope_test/source/reflect_scope_test.cpp`

This test:
1. Creates functions manually (no Python/JS code)
2. Sets signatures
3. Adds to scope
4. Serializes to JSON

Output from running the test:
```json
{"name":"test","funcs":[{"name":"example","signature":{"ret":{"type":{"name":"","id":20}},"args":[{"name":"c","type":{"name":"char","id":1}},{"name":"i","type":{"name":"int","id":3}},{"name":"p","type":{"name":"ptr","id":11}}]},"async":false}, ...]}
```

## Next Steps

1. ✅ **Understand** - The reflect API can be used without loaders
2. ✅ **Verify** - Run `./reflect-scope-testd` to see it work
3. 🔜 **Experiment** - Modify the test to try different function signatures
4. 🔜 **Prototype** - Create a minimal C program that hardcodes one function
5. 🔜 **Integrate** - Connect Tree-sitter AST → Reflect API calls

## Compilation Note

Compiling standalone reflect programs is complex due to many header dependencies. The easiest approach:

**Option 1: Add to MetaCall's CMake**
```cmake
# In source/tests/CMakeLists.txt
add_subdirectory(your_tree_sitter_test)
```

**Option 2: Use existing test as template**
```bash
cp source/tests/reflect_scope_test source/tests/my_parser_test
# Modify the test, rebuild
```

**Option 3: Link as library** (advanced)
```bash
# Install MetaCall first
sudo cmake --install build/

# Then your program can link against installed libs
gcc my_parser.c -lmetacall -lreflect
```

## Confirmation for Mentor

**Question**: Can the reflect system be used to create metadata without loaders?

**Answer**: ✅ YES - Demonstrated by `reflect-scope-testd`

The reflect API is the **internal interface** that all loaders use. Your static parser will use the same interface to register metadata extracted from Tree-sitter ASTs.

**This is the correct architectural approach.**
