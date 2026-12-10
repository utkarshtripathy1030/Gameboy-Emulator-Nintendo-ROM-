$ErrorActionPreference = "Stop"

$preset = if ($args.Count -gt 0) { $args[0] } else { "windows-clang-debug" }
cmake --preset $preset
cmake --build --preset $preset
