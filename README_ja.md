# ordo-example

[Ordo](https://github.com/narusenia/ordo) の機能を一通り試せるサンプルワークスペースプロジェクト。

[English README](README.md)

## 前提

- [Ordo](https://github.com/narusenia/ordo/releases) v0.1.3+
- [Ninja](https://ninja-build.org/)
- C++20 対応コンパイラ（Clang 推奨）

## プロジェクト構成

```
ordo-example/
├── Ordo.toml                   # ワークスペース定義
├── libs/
│   └── mathlib/                # 静的ライブラリ
│       ├── Ordo.toml           # フィーチャーフラグ、プロファイル、dev-dependencies
│       ├── include/mathlib/
│       │   └── mathlib.h
│       ├── src/
│       │   └── mathlib.cpp
│       └── tests/
│           └── main_test.cpp
└── apps/
    └── demo/                   # 実行可能バイナリ
        ├── Ordo.toml           # パス依存、platform-conditional、CLI設定
        ├── src/
        │   └── main.cpp
        └── tests/
            └── main_test.cpp
```

## 使い方

### ビルド & 実行

```sh
# デフォルトビルド（dev プロファイル）
ordo build

# 実行
ordo run

# リリースビルド
ordo build --release

# カスタムプロファイル（bench: release + debug info）
ordo build --profile bench

# 特定メンバーだけビルド
ordo build -p mathlib
```

### フィーチャーフラグ

```sh
# デフォルトフィーチャー: color (demo), logging (mathlib)
ordo build

# 全フィーチャー有効（color, verbose, logging, simd）
ordo build --all-features

# デフォルト無効 + 個別指定
ordo build --no-default-features --features simd

# 確認: フィーチャーの有効/無効が実行時に表示される
ordo run --all-features
```

### 依存ツリー

```sh
ordo tree
```

## デモされる機能

| 機能 | 場所 | 説明 |
|------|------|------|
| **ワークスペース** | `./Ordo.toml` | `members` グロブ、共有依存 |
| **静的ライブラリ** | `libs/mathlib/` | `type = "static-library"` |
| **パス依存** | `apps/demo/Ordo.toml` | `mathlib = { path = "..." }` |
| **ワークスペース依存** | `libs/mathlib/Ordo.toml` | `m = { workspace = true }` |
| **system プロバイダ** | 各 `Ordo.toml` | `m`, `pthread` |
| **platform-conditional** | `apps/demo/Ordo.toml` | `[target.'cfg(macos)'.dependencies]` |
| **フィーチャーフラグ** | 両メンバー | `default`, `logging`, `simd`, `color`, `verbose` |
| **フィーチャープレフィックス** | `[features.config]` | `MATHLIB_*`, `DEMO_*` |
| **ビルドプロファイル** | `libs/mathlib/Ordo.toml` | `dev`, `release`, カスタム `bench` |
| **サニタイザ** | `apps/demo/Ordo.toml` | `sanitize = ["address", "undefined"]` |
| **LTO** | 両メンバー | `lto = "thin"` (release) |
| **dev-dependencies** | `libs/mathlib/Ordo.toml` | テスト用依存 |
| **CLI スタイル** | `apps/demo/Ordo.toml` | `style = "cargo-like"` |
| **言語設定** | 各 `Ordo.toml` | `cpp = "c++20"` |
| **ツールチェイン指定** | `libs/mathlib/Ordo.toml` | `compiler = "clang"` |

## ライセンス

MIT
