# cereal-UE

**[English](README.md)** | **[日本語](README.ja.md)**

[![CI](https://github.com/usagi/cereal-UE/actions/workflows/ci.yml/badge.svg)](https://github.com/usagi/cereal-UE/actions/workflows/ci.yml)
[![Release](https://img.shields.io/github/v/release/usagi/cereal-UE)](https://github.com/usagi/cereal-UE/releases)
[![License: MIT](https://img.shields.io/badge/License-MIT-yellow.svg)](LICENSE)

**`cereal-UE`** (formerly `cereal-UE4`) is a zero-overhead, **header-only C++ adapter library** that bridges **[cereal](https://uscilab.github.io/cereal/)** with **Unreal Engine 4 & Unreal Engine 5** types — accompanied by an optional pure-Rust **[`cereal-ue-serde`](rust/)** crate for seamless **UE5 C++ ⇄ Rust (`serde` JSON & `PortableBinary`)** backend / robotics / game-server interoperability.

> [!NOTE]
> **100% Backward-Compatible with `cereal-UE4`**  
> Existing projects using `#include "cereal-UE4.hxx"` (or `#include "cereal-UE4/FVector.hxx"`) continue to compile without changing a single line of code.

---

## Why `cereal-UE`?

Unreal Engine's built-in serializers (`FArchive`, `FJsonObjectConverter`, `FJsonSerializable`) are tightly coupled to `UObject`/`USTRUCT` reflection macros or virtual inheritance (`vtable` overhead, broken standard layout), and lack direct portable support for many everyday math, container, and utility types.

With **`cereal-UE`**:
- **Header-only & non-intrusive (C++17 / C++20 / C++23 verified)**: Works seamlessly whether your Unreal module uses UE4's `Cpp17`, UE5 UnrealBuildTool's default `CppStandardVersion.Cpp20`, or `CppStandardVersion.Latest` (**C++23** / `/std:c++latest` / `-std=c++23`), with zero `vtable` and zero engine modifications. Note: if enabling C++23 with upstream `USCiLab/cereal` v1.3.2 on MSVC, define `_SILENCE_CXX23_ALIGNED_STORAGE_DEPRECATION_WARNING` for `cereal`'s internal `std::aligned_storage`.
- **Full UE5 Large World Coordinates (LWC) support**: Directly templates `UE::Math::TVector<T>`, `TQuat<T>`, `TRotator<T>`, `TTransform<T>`, `TBox<T>`, etc., so **`FVector` (`double`), `FVector3d`, and `FVector3f` (`float`)** all serialize side-by-side without precision loss or symbol collisions.
- **4 archive formats from one `serialize()` function**: `JSON`, `XML`, `Binary`, and endian-safe `PortableBinary`.
- **Wire-identical to standard C++ STL & Rust `serde`**:
  - `TArray<T>` is binary-wire-identical to `std::vector<T>` (including fast bulk `cereal::binary_data` copies for arithmetic buffers like `TArray<uint8>` and `TArray<float>`).
  - `FString`, `FName`, `FText`, `FGuid` (RFC 4122 UUID), `FDateTime` (ISO-8601), `FTimespan`, and `FSoftObjectPath` serialize as clean UTF-8 strings (`std::string` / Rust `String`).
  - `TOptional<T>`, `TPair<K, V>`, `TMap<K, V>`, and `TSet<T>` match `cereal`'s `std::optional`, `std::pair`, `std::map`, and `std::set` wire layouts.

---

## Supported Unreal Engine Types (40+ Types & Templates)

| Category | Supported Types (UE4 & UE5 LWC `float` / `double`) |
| :--- | :--- |
| **Containers & Algebraic** | `TArray<T>` *(with bulk binary fast-path)*, `TMap<K, V>`, `TSet<T>`, `TOptional<T>`, `TPair<K, V>` / `TTuple<K, V>`, `TInterval<T>` (`FFloatInterval`, `FInt32Interval`), `TBigInt<Bits, Signed>` |
| **Strings, IDs & Assets** | `FString` *(length-safe UTF-8)*, `FName`, `FText`, `FGuid` *(RFC 4122 UUID string)*, `FSoftObjectPath`, `TSoftObjectPtr<T>` |
| **Time** | `FDateTime` *(ISO-8601)*, `FTimespan` |
| **Vectors, Rotations & Transforms** | `FVector` (`TVector<T>`: `FVector3f` / `FVector3d`), `FVector2D` (`TVector2<T>`), `FVector4` (`TVector4<T>`), `FQuat` (`TQuat<T>`: `FQuat4f` / `FQuat4d`), `FQuat2D` (`TQuat2<T>`), `FRotator` (`TRotator<T>`: `FRotator3f` / `FRotator3d`), `FTransform` (`TTransform<T>`: SIMD-safe `FTransform3f` / `FTransform3d`) |
| **Geometry, Bounds & Matrices** | `FBox` (`TBox<T>`), `FBox2D` (`TBox2<T>`), `FBoxSphereBounds` (`TBoxSphereBounds<T, TExtent>` / `FCompactBoxSphereBounds`), `FSphere` (`TSphere<T>`), `FCapsuleShape`, `FOrientedBox`, `FPlane` (`TPlane<T>`), `FMatrix` (`TMatrix<T>`), `FMatrix2x2` (`TMatrix2x2<T>`), `FScale` (`TScale<T>`), `FScale2D` (`TScale2<T>`), `FShear2D` (`TShear2<T>`), `FTwoVectors` |
| **Integer Coordinates** | `FIntPoint` / `FUintPoint` (`TIntPoint<T>`), `FIntVector` / `FIntVector2` (`TIntVector3<T>` / `TIntVector2<T>`), `FIntVector4` / `FUintVector4` (`TIntVector4<T>`), `FIntRect` (`TIntRect<T>`) |
| **Colors** | `FColor`, `FLinearColor` |

---

## Quick Start (Unreal Engine 4 & 5)

### 1. Add `cereal` and `cereal-UE` to `ThirdParty`

```bash
cd <YourUnrealProject>
mkdir -p ThirdParty && cd ThirdParty
git clone https://github.com/USCiLab/cereal.git
git clone https://github.com/usagi/cereal-UE.git
```

### 2. Configure `<YourModule>.Build.cs`

```csharp
using System.IO;
using UnrealBuildTool;

public class YourModule : ModuleRules
{
  public YourModule(ReadOnlyTargetRules Target) : base(Target)
  {
    string ThirdPartyPath = Path.GetFullPath(Path.Combine(ModuleDirectory, "..", "..", "ThirdParty"));
    PublicSystemIncludePaths.Add(Path.Combine(ThirdPartyPath, "cereal", "include"));
    PublicIncludePaths.Add(Path.Combine(ThirdPartyPath, "cereal-UE", "include"));
  }
}
```

### 3. Serialize Any `USTRUCT` or Plain C++ Struct

```cpp
#include "cereal/cereal.hpp"
#include "cereal/archives/json.hpp"
#include "cereal/archives/portable_binary.hpp"
#include "cereal-UE.hxx"
#include <sstream>

USTRUCT(BlueprintType)
struct FRoverTelemetry
{
  GENERATED_BODY()

  UPROPERTY(BlueprintReadWrite) FString AgentName;
  UPROPERTY(BlueprintReadWrite) FGuid SessionId;
  UPROPERTY(BlueprintReadWrite) FTransform Pose;
  UPROPERTY(BlueprintReadWrite) FRotator HeadAngles;
  FVector3f VelocityFloat = FVector3f(0.0f, 0.0f, 0.0f);
  UPROPERTY(BlueprintReadWrite) TArray<float> JointAngles;
  UPROPERTY(BlueprintReadWrite) TMap<FString, int32> Metrics;
  TOptional<FVector> Waypoint;
};

template <typename Archive>
void serialize(Archive& ar, FRoverTelemetry& p)
{
  ar(
    cereal::make_nvp("AgentName", p.AgentName),
    cereal::make_nvp("SessionId", p.SessionId),
    cereal::make_nvp("Pose", p.Pose),
    cereal::make_nvp("HeadAngles", p.HeadAngles),
    cereal::make_nvp("VelocityFloat", p.VelocityFloat),
    cereal::make_nvp("JointAngles", p.JointAngles),
    cereal::make_nvp("Metrics", p.Metrics),
    cereal::make_nvp("Waypoint", p.Waypoint)
  );
}
```

```cpp
FRoverTelemetry Packet;
Packet.AgentName = TEXT("USAGI-Rover-01 (兎)");
Packet.SessionId = FGuid::NewGuid();
Packet.Pose = FTransform(FQuat::Identity, FVector(12.5, -4.25, 88.0), FVector::OneVector);
Packet.JointAngles = { 0.25f, -0.5f, 1.25f };
Packet.Metrics.Emplace(TEXT("fps"), 120);
Packet.Waypoint = FVector(100.0, 200.0, 30.0);

// -> JSON
std::stringstream JsonStream;
{
  cereal::JSONOutputArchive Ar(JsonStream);
  Ar(cereal::make_nvp("Telemetry", Packet));
}

// -> Compact Endian-Safe PortableBinary (for TCP / UDP / WebSocket / Zenoh)
std::stringstream BinStream(std::ios::in | std::ios::out | std::ios::binary);
{
  cereal::PortableBinaryOutputArchive Ar(BinStream);
  Ar(Packet);
}
```

---

## Bonus: UE5 C++ ⇄ Rust (`serde`) Direct Wire Interop (`rust/`)

Need an external game server, robotics node, or telemetry service in **Rust** talking directly to Unreal Engine C++?  
The companion **[`cereal-ue-serde`](rust/)** crate (`#![forbid(unsafe_code)]`, Rust `1.100.1`, `edition = "2024"`) decodes and encodes **both `cereal::JSONArchive` and `cereal::PortableBinaryArchive`** byte-for-byte:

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

// Decode a C++ cereal::PortableBinaryOutputArchive packet directly in safe Rust:
let mut packet: RoverTelemetry = portable_binary::from_slice(&raw_bytes_from_ue5)?;
packet.metrics.insert("rust_ack".to_owned(), 1);
let reply_bytes: Vec<u8> = portable_binary::to_vec(&packet)?;
```

---

## Running Standalone Tests (No Unreal Engine Install Needed)

`cereal-UE` ships with a self-contained **C++23** (and C++20) UE4 + UE5 LWC mock test suite across all 4 `cereal` archives (`JSON`, `XML`, `Binary`, `PortableBinary`) plus live C++ ⇄ Rust round-trip verification:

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
