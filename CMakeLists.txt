cmake_minimum_required(VERSION 4.2)
project(dsa C)

set(CMAKE_C_STANDARD 11)

# Generate build/compile_commands.json so clangd (LSP) understands the project
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

# Build everything with AddressSanitizer + debug info.
# Set here (before add_subdirectory) so it applies to utils and every problem.
add_compile_options(-fsanitize=address -g)
add_link_options(-fsanitize=address)

# Shared utilities (data structures, helpers) reused across problems.
add_subdirectory(utils)

# One subdirectory per problem; each defines its own target.
add_subdirectory(505_the_maze_two)
