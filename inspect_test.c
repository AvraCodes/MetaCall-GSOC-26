#include <metacall/metacall.h>           // Core initialization
#include <reflect/reflect_context.h>      // reflect_context_get
#include <reflect/reflect_scope.h>        // scope creation
#include <reflect/reflect_function.h>     // function creation
#include <reflect/reflect_signature.h>    // signature creation
#include <reflect/reflect_type.h>         // type definitions

int main() {
    if (metacall_initialize() != 0) {
        fprintf(stderr, "Failed to initialize MetaCall\n");
        return 1;
    }

    const char* py_scripts[] = { "test_module.py" };
    
    if (metacall_load_from_file("py", py_scripts, 1, NULL) != 0) {
        fprintf(stderr, "Failed to load Python script\n");
        metacall_destroy();
        return 1;
    }

    // Create an allocator for metacall_inspect
    size_t size = 0;
    struct metacall_allocator_std_type std_ctx = { &malloc, &realloc, &free };
    void *allocator = metacall_allocator_create(METACALL_ALLOCATOR_STD, (void *)&std_ctx);
    
    // Call inspect with proper allocator
    char* json = metacall_inspect(&size, allocator);
    
    if (json != NULL) {
        printf("=== MetaCall Inspect JSON Output ===\n");
        printf("Size: %zu bytes\n\n", size);
        printf("%s\n", json);
        
        // Free using the same allocator
        metacall_allocator_free(allocator, json);
        metacall_allocator_destroy(allocator);
    } else {
        fprintf(stderr, "Failed to inspect\n");
        metacall_allocator_destroy(allocator);
    }

    metacall_destroy();
    return 0;
}
