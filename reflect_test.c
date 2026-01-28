#include <metacall/metacall.h>
#include <reflect/reflect_scope.h>
#include <reflect/reflect_function.h>
#include <reflect/reflect_signature.h>
#include <reflect/reflect_type.h>
#include <reflect/reflect_value_type.h>
#include <reflect/reflect_value.h>
#include <stdio.h>
#include <stdlib.h>

int main() {
    // 1. Initialize MetaCall (no loaders needed)
    if (metacall_initialize() != 0) {
        fprintf(stderr, "Failed to initialize MetaCall\n");
        return 1;
    }

    // 2. Create a scope (represents a module/namespace)
    scope sp = scope_create("test_module");
    if (sp == NULL) {
        fprintf(stderr, "Failed to create scope\n");
        metacall_destroy();
        return 1;
    }

    // 3. Create parameter and return types
    // Function: greet(name: String, age: Integer) -> String
    type name_type = type_create(TYPE_STRING, "String", NULL, NULL);
    type age_type = type_create(TYPE_INT, "Integer", NULL, NULL);
    type ret_type = type_create(TYPE_STRING, "String", NULL, NULL);

    // 4. Create the function (NULL for impl and singleton - no execution needed)
    function f = function_create("greet", 2, NULL, NULL);
    if (f == NULL) {
        fprintf(stderr, "Failed to create function\n");
        scope_destroy(sp);
        metacall_destroy();
        return 1;
    }

    // 5. Set signature AFTER function creation
    signature sig = function_signature(f);
    signature_set(sig, 0, "name", name_type);
    signature_set(sig, 1, "age", age_type);
    signature_set_return(sig, ret_type);

    // 6. Register function into scope (wrap in value)
    value func_value = value_create_function(f);
    scope_define(sp, "greet", func_value);

    printf("✓ Created function 'greet' in scope 'test_module'\n");
    printf("✓ Signature: greet(name: String, age: Integer) -> String\n\n");

    // 8. Serialize and inspect
    size_t size = 0;
    struct metacall_allocator_std_type std_ctx = { &malloc, &realloc, &free };
    void *allocator = metacall_allocator_create(METACALL_ALLOCATOR_STD, (void *)&std_ctx);
    
    char* json = metacall_inspect(&size, allocator);
    
    if (json != NULL) {
        printf("=== MetaCall Inspect Output ===\n");
        printf("Size: %zu bytes\n\n", size);
        printf("%s\n", json);
        
        metacall_allocator_free(allocator, json);
    } else {
        fprintf(stderr, "Failed to inspect\n");
    }

    metacall_allocator_destroy(allocator);

    // 9. Cleanup
    metacall_destroy();
    
    return 0;
}