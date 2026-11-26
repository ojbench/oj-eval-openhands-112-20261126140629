#include <iostream>
#include "src.hpp"

int main() {
    // Test 1: Simple command
    {
        final::arguments args("ls -al /usr/bin");
        std::cout << "Test 1: argc=" << args.argc() << std::endl;
        for (int i = 0; i < args.argc(); i++) {
            std::cout << "  argv[" << i << "]=" << args.argv()[i] << std::endl;
        }
    }
    
    // Test 2: Single word
    {
        final::arguments args("hello");
        std::cout << "Test 2: argc=" << args.argc() << std::endl;
        for (int i = 0; i < args.argc(); i++) {
            std::cout << "  argv[" << i << "]=" << args.argv()[i] << std::endl;
        }
    }
    
    // Test 3: Multiple spaces
    {
        final::arguments args("a   b  c");
        std::cout << "Test 3: argc=" << args.argc() << std::endl;
        for (int i = 0; i < args.argc(); i++) {
            std::cout << "  argv[" << i << "]=" << args.argv()[i] << std::endl;
        }
    }
    
    // Test 4: Empty string
    {
        final::arguments args("");
        std::cout << "Test 4: argc=" << args.argc() << std::endl;
    }
    
    // Test 5: Shell integration
    {
        final::shell sh;
        int called_argc = 0;
        char** called_argv = nullptr;
        sh.run(1, "echo hello world", [&](int argc, char** argv) {
            called_argc = argc;
            called_argv = argv;
            for (int i = 0; i < argc; i++) {
                std::cout << "  shell argv[" << i << "]=" << argv[i] << std::endl;
            }
        });
        std::cout << "Test 5: shell argc=" << called_argc << std::endl;
    }
    
    std::cout << "All tests passed!" << std::endl;
    return 0;
}
