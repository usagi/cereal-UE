# cereal-ue-serde

Pure safe-Rust (`#![forbid(unsafe_code)]`, Rust `1.100.1`, `edition = "2024"`) companion crate for **[`cereal-UE`](../README.md)**.

Provides:
1. **Wire-compatible Unreal Engine 4 & 5 data types** (`FVector`, `FVector3f`, `FVector3d`, `FVector2D`, `FVector4`, `FQuat`, `FRotator`, `FTransform`, `FBox`, `UeBox2D`, `FColor`, `FLinearColor`, `FIntPoint`, `FIntVector`, `UeInterval`) with `serde::Serialize` and `serde::Deserialize`.
2. **`serde` container adapters** (`cereal_map` for `TMap<K, V>`, `cereal_optional` for `TOptional<T>`) that work identically across both `serde_json` and `portable_binary`.
3. **Byte-exact `cereal::PortableBinaryArchive` codec** (`portable_binary::to_vec` / `portable_binary::from_slice`, supporting both little-endian `0x01` and big-endian `0x00` streams).
