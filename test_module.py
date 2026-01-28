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
