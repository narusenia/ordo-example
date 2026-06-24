# ordo-example

A sample workspace project showcasing [Ordo](https://github.com/narusenia/ordo) features.

[日本語版 README](README_ja.md)

## Prerequisites

- [Ordo](https://github.com/narusenia/ordo/releases) v0.1.3+
- [Ninja](https://ninja-build.org/)
- C++20 compiler (Clang recommended)

## Project Structure

```
ordo-example/
├── Ordo.toml                   # Workspace definition
├── libs/
│   └── mathlib/                # Static library
│       ├── Ordo.toml           # Feature flags, profiles, dev-dependencies
│       ├── include/mathlib/
│       │   └── mathlib.h
│       ├── src/
│       │   └── mathlib.cpp
│       └── tests/
│           └── main_test.cpp
└── apps/
    └── demo/                   # Executable
        ├── Ordo.toml           # Path deps, platform-conditional, CLI config
        ├── src/
        │   └── main.cpp
        └── tests/
            └── main_test.cpp
```

## Usage

### Build & Run

```sh
# Default build (dev profile)
ordo build

# Run
ordo run

# Release build
ordo build --release

# Custom profile (bench: release + debug info)
ordo build --profile bench

# Build a specific member
ordo build -p mathlib
```

### Feature Flags

```sh
# Default features: color (demo), logging (mathlib)
ordo build

# Enable all features (color, verbose, logging, simd)
ordo build --all-features

# Disable defaults + enable specific features
ordo build --no-default-features --features simd

# Verify: active/inactive features are shown at runtime
ordo run --all-features
```

### Dependency Tree

```sh
ordo tree
```

## Features Demonstrated

| Feature | Location | Description |
|---------|----------|-------------|
| **Workspace** | `./Ordo.toml` | `members` glob, shared dependencies |
| **Static library** | `libs/mathlib/` | `type = "static-library"` |
| **Path dependency** | `apps/demo/Ordo.toml` | `mathlib = { path = "..." }` |
| **Workspace deps** | `libs/mathlib/Ordo.toml` | `m = { workspace = true }` |
| **system provider** | Various `Ordo.toml` | `m`, `pthread` |
| **Platform-conditional** | `apps/demo/Ordo.toml` | `[target.'cfg(macos)'.dependencies]` |
| **Feature flags** | Both members | `default`, `logging`, `simd`, `color`, `verbose` |
| **Feature prefix** | `[features.config]` | `MATHLIB_*`, `DEMO_*` |
| **Build profiles** | `libs/mathlib/Ordo.toml` | `dev`, `release`, custom `bench` |
| **Sanitizers** | `apps/demo/Ordo.toml` | `sanitize = ["address", "undefined"]` |
| **LTO** | Both members | `lto = "thin"` (release) |
| **Dev dependencies** | `libs/mathlib/Ordo.toml` | Test-only dependencies |
| **CLI style** | `apps/demo/Ordo.toml` | `style = "cargo-like"` |
| **Language config** | Various `Ordo.toml` | `cpp = "c++20"` |
| **Toolchain** | `libs/mathlib/Ordo.toml` | `compiler = "clang"` |

## License

MIT
