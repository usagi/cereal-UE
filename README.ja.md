# cereal-UE

**[English](README.md)** | **[日本語](README.ja.md)**

[![CI](https://github.com/usagi/cereal-UE/actions/workflows/ci.yml/badge.svg)](https://github.com/usagi/cereal-UE/actions/workflows/ci.yml)
[![Release](https://img.shields.io/github/v/release/usagi/cereal-UE)](https://github.com/usagi/cereal-UE/releases)
[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](LICENSE)

**`cereal-UE`**（旧称 `cereal-UE4`）は、C++ ヘッダーオンリー・シリアライズライブラリー **[cereal](https://uscilab.github.io/cereal/)** で **Unreal Engine 4 / Unreal Engine 5** の各種データ型をそのままシリアライズできるようにする、ゼロオーバーヘッド・ヘッダーオンリーの C++ アダプターライブラリーです。

さらに `2.0.0` では、UE5 C++ クライアントと外部の **Rust 製ゲームサーバー／ロボティクス／通信バックエンド** を直結できる純 Rust 製コンパニオンクレート **[`cereal-ue-serde`](rust/)**（`serde` JSON & `cereal::PortableBinary` 完全互換・`#![forbid(unsafe_code)]`）を同梱しています。

> [!NOTE]
> **`cereal-UE4` との完全後方互換性**  
> 既存の `#include "cereal-UE4.hxx"`（および `#include "cereal-UE4/FVector.hxx"` 等の個別インクルード）はすべてそのまま動作します。既存プロジェクトのコード変更は不要です。

---

## 主な特徴

1. **UE5 Large World Coordinates（LWC：`double` / `float` テンプレート）完全対応**
   - `UE::Math::TVector<T>`、`TQuat<T>`、`TRotator<T>`、`TTransform<T>`（SIMD 非公開メンバ環境対応）、`TBox<T>` 等をテンプレートレベルでサポート。
   - UE5 標準の `FVector`（`= TVector<double>`）と単精度の `FVector3f`（`= TVector<float>`）を同一構造体内で混在させても精度落ちやシンボル衝突なしにシリアライズできます。
2. **`USTRUCT` でも通常の C++ 構造体でも非侵入で使える（C++17 / C++20 / C++23 検証済）**
   - UE4（`Cpp17`）、UE5 の UnrealBuildTool 既定値（`CppStandardVersion.Cpp20`）、および `CppStandardVersion.Latest`（**C++23** / MSVC `/std:c++23preview`・`/std:c++latest` / GCC・Clang `-std=c++23`）すべてで警告ゼロ動作を CI 検証しています（※MSVC C++23 環境で本家 `USCiLab/cereal` v1.3.2 内部の `std::aligned_storage` 非推奨警告が出る場合は `_SILENCE_CXX23_ALIGNED_STORAGE_DEPRECATION_WARNING` を定義してください）。
   - 仮想関数（`vtable`）を一切要求しないため、POD / 標準レイアウト構造体のメモリ配置を壊さず、`JSON`・`XML`・`Binary`・エンディアン安全な `PortableBinary` の4形式を単一の `serialize()` 関数で扱えます。
3. **標準 C++ STL および Rust `serde` とワイヤーフォーマット互換**
   - `TArray<T>` は算術型（`uint8`, `int32`, `float`, `double` 等）に対して `cereal::binary_data` による高速バルク転送を行い、標準 C++ の `std::vector<T>` や Rust の `Vec<T>` とバイナリレベルで同一レイアウトになります。
   - `FString`（長さ安全な UTF-8 変換）、`FName`、`FText`、`FGuid`（RFC 4122 ハイフン付き UUID 文字列）、`FDateTime`（ISO-8601）、`FTimespan`、`FSoftObjectPath` はすべてクリーンな UTF-8 文字列として入出力されます。
   - `TOptional<T>`、`TPair<K, V>`、`TMap<K, V>`、`TSet<T>` も `cereal` 標準の `std::optional` / `std::pair` / `std::map` / `std::set` と同一フォーマットです。

---

## 対応している Unreal Engine 型一覧（40種以上）

- **コンテナ・汎用型**: `TArray<T>`, `TMap<K, V>`, `TSet<T>`, `TOptional<T>`, `TPair<K, V>` / `TTuple<K, V>`, `TInterval<T>` (`FFloatInterval`, `FInt32Interval`), `TBigInt<Bits, Signed>`
- **文字列・ID・アセット参照**: `FString`, `FName`, `FText`, `FGuid`, `FSoftObjectPath`, `TSoftObjectPtr<T>`
- **日時・時間**: `FDateTime`, `FTimespan`
- **ベクトル・回転・変換**: `FVector` (`FVector3f` / `FVector3d`), `FVector2D` (`FVector2f` / `FVector2d`), `FVector4` (`FVector4f` / `FVector4d`), `FQuat` (`FQuat4f` / `FQuat4d`), `FQuat2D`, `FRotator` (`FRotator3f` / `FRotator3d`), `FTransform` (`FTransform3f` / `FTransform3d`)
- **幾何・境界・行列**: `FBox` (`FBox3f` / `FBox3d`), `FBox2D` (`FBox2f` / `FBox2d`), `FBoxSphereBounds` (`FCompactBoxSphereBounds`), `FSphere`, `FCapsuleShape`, `FOrientedBox`, `FPlane`, `FMatrix`, `FMatrix2x2` (`FMatrix2x2d`), `FScale`, `FScale2D`, `FShear2D`, `FTwoVectors`
- **整数座標・矩形**: `FIntPoint` / `FUintPoint`, `FIntVector` / `FIntVector2`, `FIntVector4` / `FUintVector4`, `FIntRect`
- **カラー**: `FColor`, `FLinearColor`

---

## 使い方（UE4 / UE5）

1. プロジェクトの `ThirdParty/` 等に `USCiLab/cereal` と `usagi/cereal-UE` を配置し、`<YourModule>.Build.cs` にインクルードパスを追加します：

```csharp
string ThirdPartyPath = Path.GetFullPath(Path.Combine(ModuleDirectory, "..", "..", "ThirdParty"));
PublicSystemIncludePaths.Add(Path.Combine(ThirdPartyPath, "cereal", "include"));
PublicIncludePaths.Add(Path.Combine(ThirdPartyPath, "cereal-UE", "include"));
```

2. `#include "cereal-UE.hxx"` を読み込んで `serialize` を定義するだけで、`JSON` でも `PortableBinary` でも自在に保存・復元できます（サンプルは [`example/CerealUETester.h`](example/CerealUETester.h) を参照）。

---

## おまけ：Rust バックエンド連携（`rust/` — `cereal-ue-serde`）

UE5（C++）から `cereal::JSONOutputArchive` または `cereal::PortableBinaryOutputArchive` で送出したパケットを、Rust 側の `serde` 構造体でそのままゼロ変換デコード・エンコードできます：

```rust
use std::collections::BTreeMap;
use cereal_ue_serde::{FLinearColor, FRotator, FTransform, FVector, cereal_map, cereal_optional, portable_binary};
use serde::{Deserialize, Serialize};

#[derive(Debug, PartialEq, Serialize, Deserialize)]
pub struct RoverTelemetry {
	#[serde(rename = "AgentName")]
	pub agent_name: String,
	#[serde(rename = "SessionId")]
	pub session_id: String,
	#[serde(rename = "TimestampUtc")]
	pub timestamp_utc: String,
	#[serde(rename = "Pose")]
	pub pose: FTransform,
	#[serde(rename = "HeadAngles")]
	pub head_angles: FRotator,
	#[serde(rename = "BeaconColor")]
	pub beacon_color: FLinearColor,
	#[serde(rename = "JointAngles")]
	pub joint_angles: Vec<f32>,
	#[serde(rename = "Metrics", with = "cereal_map")]
	pub metrics: BTreeMap<String, i32>,
	#[serde(rename = "Waypoint", with = "cereal_optional")]
	pub waypoint: Option<FVector>,
}

let packet: RoverTelemetry = portable_binary::from_slice(&bytes_from_ue5)?;
```

---

## 単体テスト（Unreal Engine 本体不要）

UE4（単精度 `float`）および UE5（LWC `double` / `float` 混在）のモック単体テストと、C++ ⇄ Rust 実ファイル相互ラウンドトリップ検証を CMake & Cargo で実行できます：

```bash
cmake -S . -B build -DCEREAL_UE_BUILD_TESTS=ON
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure

cd rust
CEREAL_UE_CPP_TEST_BIN=../build/test_cereal_ue5 cargo test
```

---

## License & Author

- **License**: [MIT](LICENSE)
- **Author**: Usagi Ito — USAGI.NETWORK (<https://usagi.network>)
