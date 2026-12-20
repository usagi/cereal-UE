//! Wire-compatible Rust `serde` types, JSON adapters, and `cereal::PortableBinary` codec
//! for Unreal Engine 4 & Unreal Engine 5 structs serialized with **`cereal-UE`**.

pub mod portable_binary;

use serde::{Deserialize, Deserializer, Serialize, Serializer};
use std::collections::BTreeMap;

/// Unreal Engine 3D vector (`UE::Math::TVector<T>` / `FVector` / `FVector3f` / `FVector3d`).
#[derive(Debug, Clone, Copy, PartialEq, Default, Serialize, Deserialize)]
pub struct UeVector3<T> {
	#[serde(rename = "X")]
	pub x: T,
	#[serde(rename = "Y")]
	pub y: T,
	#[serde(rename = "Z")]
	pub z: T,
}

impl<T> UeVector3<T> {
	#[must_use]
	pub const fn new(x: T, y: T, z: T) -> Self {
		Self { x, y, z }
	}
}

/// UE5 default LWC double-precision `FVector` (`UE::Math::TVector<double>`).
pub type FVector = UeVector3<f64>;
pub type FVector3d = UeVector3<f64>;
/// UE4 `FVector` / UE5 single-precision `FVector3f` (`UE::Math::TVector<float>`).
pub type FVector3f = UeVector3<f32>;

/// Unreal Engine 2D vector (`UE::Math::TVector2<T>` / `FVector2D` / `FVector2f` / `FVector2d`).
#[derive(Debug, Clone, Copy, PartialEq, Default, Serialize, Deserialize)]
pub struct UeVector2<T> {
	#[serde(rename = "X")]
	pub x: T,
	#[serde(rename = "Y")]
	pub y: T,
}

pub type FVector2D = UeVector2<f64>;
pub type FVector2d = UeVector2<f64>;
pub type FVector2f = UeVector2<f32>;

/// Unreal Engine 4D vector (`UE::Math::TVector4<T>` / `FVector4` / `FVector4f` / `FVector4d`).
#[derive(Debug, Clone, Copy, PartialEq, Default, Serialize, Deserialize)]
pub struct UeVector4<T> {
	#[serde(rename = "X")]
	pub x: T,
	#[serde(rename = "Y")]
	pub y: T,
	#[serde(rename = "Z")]
	pub z: T,
	#[serde(rename = "W")]
	pub w: T,
}

pub type FVector4 = UeVector4<f64>;
pub type FVector4d = UeVector4<f64>;
pub type FVector4f = UeVector4<f32>;

/// Unreal Engine quaternion (`UE::Math::TQuat<T>` / `FQuat` / `FQuat4f` / `FQuat4d`).
#[derive(Debug, Clone, Copy, PartialEq, Default, Serialize, Deserialize)]
pub struct UeQuat<T> {
	#[serde(rename = "X")]
	pub x: T,
	#[serde(rename = "Y")]
	pub y: T,
	#[serde(rename = "Z")]
	pub z: T,
	#[serde(rename = "W")]
	pub w: T,
}

pub type FQuat = UeQuat<f64>;
pub type FQuat4d = UeQuat<f64>;
pub type FQuat4f = UeQuat<f32>;

/// Unreal Engine Euler rotator (`UE::Math::TRotator<T>` / `FRotator` / `FRotator3f` / `FRotator3d`).
#[derive(Debug, Clone, Copy, PartialEq, Default, Serialize, Deserialize)]
pub struct UeRotator<T> {
	#[serde(rename = "Pitch")]
	pub pitch: T,
	#[serde(rename = "Yaw")]
	pub yaw: T,
	#[serde(rename = "Roll")]
	pub roll: T,
}

pub type FRotator = UeRotator<f64>;
pub type FRotator3d = UeRotator<f64>;
pub type FRotator3f = UeRotator<f32>;

/// Unreal Engine 3D transform (`UE::Math::TTransform<T>` / `FTransform` / `FTransform3f` / `FTransform3d`).
#[derive(Debug, Clone, Copy, PartialEq, Default, Serialize, Deserialize)]
pub struct UeTransform<T> {
	#[serde(rename = "Rotation")]
	pub rotation: UeQuat<T>,
	#[serde(rename = "Translation")]
	pub translation: UeVector3<T>,
	#[serde(rename = "Scale3D")]
	pub scale_3d: UeVector3<T>,
}

pub type FTransform = UeTransform<f64>;
pub type FTransform3d = UeTransform<f64>;
pub type FTransform3f = UeTransform<f32>;

/// Unreal Engine 3D axis-aligned bounding box (`UE::Math::TBox<T>` / `FBox`).
#[derive(Debug, Clone, Copy, PartialEq, Default, Serialize, Deserialize)]
pub struct UeBox<T> {
	#[serde(rename = "IsValid")]
	pub is_valid: u8,
	#[serde(rename = "Min")]
	pub min: UeVector3<T>,
	#[serde(rename = "Max")]
	pub max: UeVector3<T>,
}

pub type FBox = UeBox<f64>;
pub type FBox3f = UeBox<f32>;

/// Unreal Engine 2D axis-aligned bounding box (`UE::Math::TBox2<T>` / `FBox2D`).
#[derive(Debug, Clone, Copy, PartialEq, Default, Serialize, Deserialize)]
pub struct UeBox2D<T> {
	#[serde(rename = "bIsValid")]
	pub is_valid: bool,
	#[serde(rename = "Min")]
	pub min: UeVector2<T>,
	#[serde(rename = "Max")]
	pub max: UeVector2<T>,
}

/// Unreal Engine 8-bit RGBA color (`FColor`).
#[derive(Debug, Clone, Copy, PartialEq, Eq, Default, Serialize, Deserialize)]
pub struct FColor {
	#[serde(rename = "R")]
	pub r: u8,
	#[serde(rename = "G")]
	pub g: u8,
	#[serde(rename = "B")]
	pub b: u8,
	#[serde(rename = "A")]
	pub a: u8,
}

/// Unreal Engine linear floating-point RGBA color (`FLinearColor`).
#[derive(Debug, Clone, Copy, PartialEq, Default, Serialize, Deserialize)]
pub struct FLinearColor {
	#[serde(rename = "R")]
	pub r: f32,
	#[serde(rename = "G")]
	pub g: f32,
	#[serde(rename = "B")]
	pub b: f32,
	#[serde(rename = "A")]
	pub a: f32,
}

/// Unreal Engine integer 2D point (`FIntPoint` / `UE::Math::TIntPoint<T>`).
#[derive(Debug, Clone, Copy, PartialEq, Eq, Default, Serialize, Deserialize)]
pub struct UeIntPoint<T> {
	#[serde(rename = "X")]
	pub x: T,
	#[serde(rename = "Y")]
	pub y: T,
}

pub type FIntPoint = UeIntPoint<i32>;

/// Unreal Engine integer 3D vector (`FIntVector` / `UE::Math::TIntVector3<T>`).
#[derive(Debug, Clone, Copy, PartialEq, Eq, Default, Serialize, Deserialize)]
pub struct UeIntVector<T> {
	#[serde(rename = "X")]
	pub x: T,
	#[serde(rename = "Y")]
	pub y: T,
	#[serde(rename = "Z")]
	pub z: T,
}

pub type FIntVector = UeIntVector<i32>;

/// Unreal Engine numeric interval (`TInterval<T>` / `FFloatInterval` / `FInt32Interval`).
#[derive(Debug, Clone, Copy, PartialEq, Default, Serialize, Deserialize)]
pub struct UeInterval<T> {
	#[serde(rename = "Min")]
	pub min: T,
	#[serde(rename = "Max")]
	pub max: T,
}

/// `serde` adapter for `TMap<K, V>` (`cereal::make_map_item` wire layout in both JSON and `PortableBinary`).
pub mod cereal_map {
	use super::{BTreeMap, Deserialize, Deserializer, Serialize, Serializer};

	#[derive(Serialize, Deserialize)]
	struct MapEntry<K, V> {
		key: K,
		value: V,
	}

	/// Serializes a `BTreeMap<K, V>` as `cereal`'s sequence of `{ key, value }` items.
	///
	/// # Errors
	/// Returns any serialization error from the underlying `Serializer`.
	pub fn serialize<S, K, V>(map: &BTreeMap<K, V>, serializer: S) -> Result<S::Ok, S::Error>
	where
		S: Serializer,
		K: Serialize,
		V: Serialize,
	{
		let entries: Vec<MapEntry<&K, &V>> = map.iter().map(|(key, value)| MapEntry { key, value }).collect();
		entries.serialize(serializer)
	}

	/// Deserializes a `BTreeMap<K, V>` from `cereal`'s sequence of `{ key, value }` items.
	///
	/// # Errors
	/// Returns any deserialization error from the underlying `Deserializer`.
	pub fn deserialize<'de, D, K, V>(deserializer: D) -> Result<BTreeMap<K, V>, D::Error>
	where
		D: Deserializer<'de>,
		K: Deserialize<'de> + Ord,
		V: Deserialize<'de>,
	{
		let entries = Vec::<MapEntry<K, V>>::deserialize(deserializer)?;
		Ok(entries.into_iter().map(|e| (e.key, e.value)).collect())
	}
}

/// `serde` adapter for `TOptional<T>` / `std::optional<T>` (`nullopt` + `data` wire layout in both JSON and `PortableBinary`).
pub mod cereal_optional {
	use super::{Deserialize, Deserializer, Serialize, Serializer};
	use serde::ser::SerializeStruct;

	#[derive(Deserialize)]
	#[serde(bound(deserialize = "T: Deserialize<'de>"))]
	struct JsonOptional<T> {
		nullopt: bool,
		#[serde(default = "Option::default")]
		data: Option<T>,
	}

	/// Serializes `Option<T>` using `cereal`'s `nullopt` + `data` layout.
	///
	/// # Errors
	/// Returns any serialization error from the underlying `Serializer`.
	pub fn serialize<S, T>(opt: &Option<T>, serializer: S) -> Result<S::Ok, S::Error>
	where
		S: Serializer,
		T: Serialize,
	{
		if serializer.is_human_readable() {
			match opt {
				None => {
					let mut st = serializer.serialize_struct("TOptional", 1)?;
					st.serialize_field("nullopt", &true)?;
					st.end()
				}
				Some(val) => {
					let mut st = serializer.serialize_struct("TOptional", 2)?;
					st.serialize_field("nullopt", &false)?;
					st.serialize_field("data", val)?;
					st.end()
				}
			}
		} else {
			opt.serialize(serializer)
		}
	}

	/// Deserializes `Option<T>` from `cereal`'s `nullopt` + `data` layout.
	///
	/// # Errors
	/// Returns any deserialization error from the underlying `Deserializer`.
	pub fn deserialize<'de, D, T>(deserializer: D) -> Result<Option<T>, D::Error>
	where
		D: Deserializer<'de>,
		T: Deserialize<'de>,
	{
		if deserializer.is_human_readable() {
			let helper = JsonOptional::<T>::deserialize(deserializer)?;
			if helper.nullopt {
				Ok(None)
			} else {
				helper.data.map(Some).ok_or_else(|| serde::de::Error::missing_field("data"))
			}
		} else {
			Option::<T>::deserialize(deserializer)
		}
	}
}
