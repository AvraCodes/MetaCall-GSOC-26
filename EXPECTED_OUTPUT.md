# Static Parser Output Example

This shows what your Tree-sitter parser should output for test_module.py

## Source Code (test_module.py)

```python
def greet(name: str, age: int = 25) -> str:
    """Greets a person with their name and age."""
    return f"Hello {name}, you are {age} years old"

class Calculator:
    """A simple calculator class."""
    
    def add(self, a: float, b: float) -> float:
        """Adds two numbers."""
        return a + b
    
    def multiply(self, x: float, y: float) -> float:
        """Multiplies two numbers."""
        return x * y

PI = 3.14159
```

## Expected Output from Your Static Parser

```json
{
  "py": [
    {
      "name": "test_module.py",
      "scope": {
        "name": "global_namespace",
        "funcs": [
          {
            "name": "greet",
            "signature": {
              "ret": {
                "type": {
                  "name": "str"
                }
              },
              "args": [
                {
                  "name": "name",
                  "type": {
                    "name": "str"
                  }
                },
                {
                  "name": "age",
                  "type": {
                    "name": "int"
                  }
                }
              ]
            },
            "async": false
          }
        ],
        "classes": [
          {
            "name": "Calculator",
            "methods": [
              {
                "name": "add",
                "signature": {
                  "ret": {
                    "type": {
                      "name": "float"
                    }
                  },
                  "args": [
                    {
                      "name": "self",
                      "type": {
                        "name": ""
                      }
                    },
                    {
                      "name": "a",
                      "type": {
                        "name": "float"
                      }
                    },
                    {
                      "name": "b",
                      "type": {
                        "name": "float"
                      }
                    }
                  ]
                },
                "async": false,
                "visibility": "public"
              },
              {
                "name": "multiply",
                "signature": {
                  "ret": {
                    "type": {
                      "name": "float"
                    }
                  },
                  "args": [
                    {
                      "name": "self",
                      "type": {
                        "name": ""
                      }
                    },
                    {
                      "name": "x",
                      "type": {
                        "name": "float"
                      }
                    },
                    {
                      "name": "y",
                      "type": {
                        "name": "float"
                      }
                    }
                  ]
                },
                "async": false,
                "visibility": "public"
              }
            ],
            "static_methods": [],
            "constructors": [],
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

## Key Simplifications

1. **Omitted `type.id`** - Not needed for static analysis
2. **Omitted Python internals** - No `__module__`, `__doc__`, etc.
3. **Empty type for `self`** - Convention for instance methods
4. **Empty arrays** - No constructors/attributes in this example
5. **Module-level constant `PI`** - Could be added to `objects` array if needed

## Validation Checklist

- [ ] Module name matches file path
- [ ] All functions extracted
- [ ] Parameter names correct
- [ ] Types extracted from annotations
- [ ] Classes with all methods
- [ ] Method visibility inferred correctly
- [ ] Async flag set correctly
- [ ] Return types captured
- [ ] JSON is valid and parseable
- [ ] Schema matches metacall_inspect format
