//! Pure safe-Rust `serde` implementation of `cereal::PortableBinaryOutputArchive`
//! and `cereal::PortableBinaryInputArchive`.
//!
//! Wire format summary (`USCiLab/cereal` `portable_binary.hpp`):
//! - 1-byte stream header: `1` (`0x01`) for little-endian payload, `0` (`0x00`) for big-endian payload.
//! - Booleans: 1 byte (`0` or `1`).
//! - Integers & IEEE-754 floats (`i8`..`i64`, `u8`..`u64`, `f32`, `f64`): fixed width in stream endianness.
//! - Strings, byte buffers, sequences, and maps: `u64` element/byte count followed by raw elements.
//! - `TOptional<T>` / `std::optional<T>`: `bool` (`nullopt`: `true` = empty, `false` = followed by `T`).
//! - Structs & tuples: fields concatenated in declaration order with zero field-name overhead.

use serde::de::{self, DeserializeSeed, MapAccess, SeqAccess, Visitor};
use serde::ser::{
	self, SerializeMap, SerializeSeq, SerializeStruct, SerializeStructVariant, SerializeTuple, SerializeTupleStruct, SerializeTupleVariant,
};
use serde::{Deserialize, Serialize};
use std::fmt;

/// Error returned by `cereal` `PortableBinary` serialization or deserialization.
#[derive(Debug, Clone, PartialEq, Eq)]
pub enum Error {
	Message(String),
	UnexpectedEof,
	InvalidEndianHeader(u8),
	InvalidBool(u8),
	InvalidUtf8,
	InvalidChar(u32),
	LengthOverflow,
	TrailingBytes(usize),
	Unsupported(&'static str),
}

impl fmt::Display for Error {
	fn fmt(&self, f: &mut fmt::Formatter<'_>) -> fmt::Result {
		match self {
			Self::Message(msg) => f.write_str(msg),
			Self::UnexpectedEof => f.write_str("unexpected end of cereal PortableBinary stream"),
			Self::InvalidEndianHeader(b) => write!(f, "invalid cereal PortableBinary endianness flag: {b:#04x}"),
			Self::InvalidBool(b) => write!(f, "invalid boolean byte in cereal PortableBinary stream: {b:#04x}"),
			Self::InvalidUtf8 => f.write_str("invalid UTF-8 string in cereal PortableBinary stream"),
			Self::InvalidChar(c) => write!(f, "invalid Unicode scalar value: {c:#x}"),
			Self::LengthOverflow => f.write_str("sequence length exceeds platform capacity"),
			Self::TrailingBytes(n) => write!(f, "{n} trailing unconsumed byte(s) in cereal PortableBinary stream"),
			Self::Unsupported(what) => write!(f, "unsupported type for cereal PortableBinary: {what}"),
		}
	}
}

impl std::error::Error for Error {}

impl ser::Error for Error {
	fn custom<T: fmt::Display>(msg: T) -> Self {
		Self::Message(msg.to_string())
	}
}

impl de::Error for Error {
	fn custom<T: fmt::Display>(msg: T) -> Self {
		Self::Message(msg.to_string())
	}
}

/// Serializes `value` into a `cereal::PortableBinaryOutputArchive` little-endian byte buffer.
///
/// # Errors
/// Returns [`Error`] if `value` contains an unsupported construct or sequence length overflows `u64`.
pub fn to_vec<T: Serialize + ?Sized>(value: &T) -> Result<Vec<u8>, Error> {
	let mut ser = PortableBinarySerializer {
		buf: Vec::with_capacity(128),
	};
	// cereal PortableBinary header: 1u8 = LittleEndian
	ser.buf.push(1u8);
	value.serialize(&mut ser)?;
	Ok(ser.buf)
}

/// Deserializes `T` from a `cereal::PortableBinaryInputArchive` byte slice (supports both little- and big-endian streams).
///
/// # Errors
/// Returns [`Error`] if the stream is truncated, malformed, or leaves trailing bytes.
pub fn from_slice<'de, T: Deserialize<'de>>(bytes: &'de [u8]) -> Result<T, Error> {
	let (&endian_flag, rest) = bytes.split_first().ok_or(Error::UnexpectedEof)?;
	let little_endian = match endian_flag {
		1 => true,
		0 => false,
		other => return Err(Error::InvalidEndianHeader(other)),
	};
	let mut de = PortableBinaryDeserializer {
		input: rest,
		little_endian,
	};
	let val = T::deserialize(&mut de)?;
	if !de.input.is_empty() {
		return Err(Error::TrailingBytes(de.input.len()));
	}
	Ok(val)
}

struct PortableBinarySerializer {
	buf: Vec<u8>,
}

impl ser::Serializer for &mut PortableBinarySerializer {
	type Ok = ();
	type Error = Error;
	type SerializeSeq = Self;
	type SerializeTuple = Self;
	type SerializeTupleStruct = Self;
	type SerializeTupleVariant = Self;
	type SerializeMap = Self;
	type SerializeStruct = Self;
	type SerializeStructVariant = Self;

	fn is_human_readable(&self) -> bool {
		false
	}

	fn serialize_bool(self, v: bool) -> Result<(), Error> {
		self.buf.push(u8::from(v));
		Ok(())
	}

	fn serialize_i8(self, v: i8) -> Result<(), Error> {
		self.buf.extend_from_slice(&v.to_le_bytes());
		Ok(())
	}

	fn serialize_i16(self, v: i16) -> Result<(), Error> {
		self.buf.extend_from_slice(&v.to_le_bytes());
		Ok(())
	}

	fn serialize_i32(self, v: i32) -> Result<(), Error> {
		self.buf.extend_from_slice(&v.to_le_bytes());
		Ok(())
	}

	fn serialize_i64(self, v: i64) -> Result<(), Error> {
		self.buf.extend_from_slice(&v.to_le_bytes());
		Ok(())
	}

	fn serialize_u8(self, v: u8) -> Result<(), Error> {
		self.buf.push(v);
		Ok(())
	}

	fn serialize_u16(self, v: u16) -> Result<(), Error> {
		self.buf.extend_from_slice(&v.to_le_bytes());
		Ok(())
	}

	fn serialize_u32(self, v: u32) -> Result<(), Error> {
		self.buf.extend_from_slice(&v.to_le_bytes());
		Ok(())
	}

	fn serialize_u64(self, v: u64) -> Result<(), Error> {
		self.buf.extend_from_slice(&v.to_le_bytes());
		Ok(())
	}

	fn serialize_f32(self, v: f32) -> Result<(), Error> {
		self.buf.extend_from_slice(&v.to_le_bytes());
		Ok(())
	}

	fn serialize_f64(self, v: f64) -> Result<(), Error> {
		self.buf.extend_from_slice(&v.to_le_bytes());
		Ok(())
	}

	fn serialize_char(self, v: char) -> Result<(), Error> {
		self.serialize_u32(u32::from(v))
	}

	fn serialize_str(self, v: &str) -> Result<(), Error> {
		self.serialize_bytes(v.as_bytes())
	}

	fn serialize_bytes(self, v: &[u8]) -> Result<(), Error> {
		let len = u64::try_from(v.len()).map_err(|_| Error::LengthOverflow)?;
		self.serialize_u64(len)?;
		self.buf.extend_from_slice(v);
		Ok(())
	}

	/// `cereal` `std::optional` / `TOptional`: `nullopt = true` (1 byte) when empty.
	fn serialize_none(self) -> Result<(), Error> {
		self.serialize_bool(true)
	}

	/// `cereal` `std::optional` / `TOptional`: `nullopt = false` (1 byte) followed by value.
	fn serialize_some<T: ?Sized + Serialize>(self, value: &T) -> Result<(), Error> {
		self.serialize_bool(false)?;
		value.serialize(self)
	}

	fn serialize_unit(self) -> Result<(), Error> {
		Ok(())
	}

	fn serialize_unit_struct(self, _name: &'static str) -> Result<(), Error> {
		Ok(())
	}

	fn serialize_unit_variant(self, _name: &'static str, variant_index: u32, _variant: &'static str) -> Result<(), Error> {
		self.serialize_u32(variant_index)
	}

	fn serialize_newtype_struct<T: ?Sized + Serialize>(self, _name: &'static str, value: &T) -> Result<(), Error> {
		value.serialize(self)
	}

	fn serialize_newtype_variant<T: ?Sized + Serialize>(
		self,
		_name: &'static str,
		variant_index: u32,
		_variant: &'static str,
		value: &T,
	) -> Result<(), Error> {
		self.serialize_u32(variant_index)?;
		value.serialize(self)
	}

	fn serialize_seq(self, len: Option<usize>) -> Result<Self::SerializeSeq, Error> {
		let n = len.ok_or(Error::Unsupported("sequence without known length"))?;
		let n_u64 = u64::try_from(n).map_err(|_| Error::LengthOverflow)?;
		self.serialize_u64(n_u64)?;
		Ok(self)
	}

	fn serialize_tuple(self, _len: usize) -> Result<Self::SerializeTuple, Error> {
		Ok(self)
	}

	fn serialize_tuple_struct(self, _name: &'static str, _len: usize) -> Result<Self::SerializeTupleStruct, Error> {
		Ok(self)
	}

	fn serialize_tuple_variant(
		self,
		_name: &'static str,
		variant_index: u32,
		_variant: &'static str,
		_len: usize,
	) -> Result<Self::SerializeTupleVariant, Error> {
		self.serialize_u32(variant_index)?;
		Ok(self)
	}

	fn serialize_map(self, len: Option<usize>) -> Result<Self::SerializeMap, Error> {
		let n = len.ok_or(Error::Unsupported("map without known length"))?;
		let n_u64 = u64::try_from(n).map_err(|_| Error::LengthOverflow)?;
		self.serialize_u64(n_u64)?;
		Ok(self)
	}

	fn serialize_struct(self, _name: &'static str, _len: usize) -> Result<Self::SerializeStruct, Error> {
		Ok(self)
	}

	fn serialize_struct_variant(
		self,
		_name: &'static str,
		variant_index: u32,
		_variant: &'static str,
		_len: usize,
	) -> Result<Self::SerializeStructVariant, Error> {
		self.serialize_u32(variant_index)?;
		Ok(self)
	}
}

impl SerializeSeq for &mut PortableBinarySerializer {
	type Ok = ();
	type Error = Error;

	fn serialize_element<T: ?Sized + Serialize>(&mut self, value: &T) -> Result<(), Error> {
		value.serialize(&mut **self)
	}

	fn end(self) -> Result<(), Error> {
		Ok(())
	}
}

impl SerializeTuple for &mut PortableBinarySerializer {
	type Ok = ();
	type Error = Error;

	fn serialize_element<T: ?Sized + Serialize>(&mut self, value: &T) -> Result<(), Error> {
		value.serialize(&mut **self)
	}

	fn end(self) -> Result<(), Error> {
		Ok(())
	}
}

impl SerializeTupleStruct for &mut PortableBinarySerializer {
	type Ok = ();
	type Error = Error;

	fn serialize_field<T: ?Sized + Serialize>(&mut self, value: &T) -> Result<(), Error> {
		value.serialize(&mut **self)
	}

	fn end(self) -> Result<(), Error> {
		Ok(())
	}
}

impl SerializeTupleVariant for &mut PortableBinarySerializer {
	type Ok = ();
	type Error = Error;

	fn serialize_field<T: ?Sized + Serialize>(&mut self, value: &T) -> Result<(), Error> {
		value.serialize(&mut **self)
	}

	fn end(self) -> Result<(), Error> {
		Ok(())
	}
}

impl SerializeMap for &mut PortableBinarySerializer {
	type Ok = ();
	type Error = Error;

	fn serialize_key<T: ?Sized + Serialize>(&mut self, key: &T) -> Result<(), Error> {
		key.serialize(&mut **self)
	}

	fn serialize_value<T: ?Sized + Serialize>(&mut self, value: &T) -> Result<(), Error> {
		value.serialize(&mut **self)
	}

	fn end(self) -> Result<(), Error> {
		Ok(())
	}
}

impl SerializeStruct for &mut PortableBinarySerializer {
	type Ok = ();
	type Error = Error;

	fn serialize_field<T: ?Sized + Serialize>(&mut self, _key: &'static str, value: &T) -> Result<(), Error> {
		value.serialize(&mut **self)
	}

	fn end(self) -> Result<(), Error> {
		Ok(())
	}
}

impl SerializeStructVariant for &mut PortableBinarySerializer {
	type Ok = ();
	type Error = Error;

	fn serialize_field<T: ?Sized + Serialize>(&mut self, _key: &'static str, value: &T) -> Result<(), Error> {
		value.serialize(&mut **self)
	}

	fn end(self) -> Result<(), Error> {
		Ok(())
	}
}

struct PortableBinaryDeserializer<'de> {
	input: &'de [u8],
	little_endian: bool,
}

impl<'de> PortableBinaryDeserializer<'de> {
	fn take<const N: usize>(&mut self) -> Result<[u8; N], Error> {
		if self.input.len() < N {
			return Err(Error::UnexpectedEof);
		}
		let (head, tail) = self.input.split_at(N);
		self.input = tail;
		let mut arr = [0u8; N];
		arr.copy_from_slice(head);
		Ok(arr)
	}

	fn take_slice(&mut self, len: usize) -> Result<&'de [u8], Error> {
		if self.input.len() < len {
			return Err(Error::UnexpectedEof);
		}
		let (head, tail) = self.input.split_at(len);
		self.input = tail;
		Ok(head)
	}

	fn read_u64(&mut self) -> Result<u64, Error> {
		let b = self.take::<8>()?;
		Ok(if self.little_endian {
			u64::from_le_bytes(b)
		} else {
			u64::from_be_bytes(b)
		})
	}

	fn read_len(&mut self) -> Result<usize, Error> {
		let raw = self.read_u64()?;
		usize::try_from(raw).map_err(|_| Error::LengthOverflow)
	}
}

impl<'de> de::Deserializer<'de> for &mut PortableBinaryDeserializer<'de> {
	type Error = Error;

	fn is_human_readable(&self) -> bool {
		false
	}

	fn deserialize_any<V: Visitor<'de>>(self, _visitor: V) -> Result<V::Value, Error> {
		Err(Error::Unsupported("deserialize_any (PortableBinary is non-self-describing)"))
	}

	fn deserialize_bool<V: Visitor<'de>>(self, visitor: V) -> Result<V::Value, Error> {
		let [b] = self.take::<1>()?;
		match b {
			0 => visitor.visit_bool(false),
			1 => visitor.visit_bool(true),
			other => Err(Error::InvalidBool(other)),
		}
	}

	fn deserialize_i8<V: Visitor<'de>>(self, visitor: V) -> Result<V::Value, Error> {
		let [b] = self.take::<1>()?;
		visitor.visit_i8(i8::from_le_bytes([b]))
	}

	fn deserialize_i16<V: Visitor<'de>>(self, visitor: V) -> Result<V::Value, Error> {
		let b = self.take::<2>()?;
		visitor.visit_i16(if self.little_endian {
			i16::from_le_bytes(b)
		} else {
			i16::from_be_bytes(b)
		})
	}

	fn deserialize_i32<V: Visitor<'de>>(self, visitor: V) -> Result<V::Value, Error> {
		let b = self.take::<4>()?;
		visitor.visit_i32(if self.little_endian {
			i32::from_le_bytes(b)
		} else {
			i32::from_be_bytes(b)
		})
	}

	fn deserialize_i64<V: Visitor<'de>>(self, visitor: V) -> Result<V::Value, Error> {
		let b = self.take::<8>()?;
		visitor.visit_i64(if self.little_endian {
			i64::from_le_bytes(b)
		} else {
			i64::from_be_bytes(b)
		})
	}

	fn deserialize_u8<V: Visitor<'de>>(self, visitor: V) -> Result<V::Value, Error> {
		let [b] = self.take::<1>()?;
		visitor.visit_u8(b)
	}

	fn deserialize_u16<V: Visitor<'de>>(self, visitor: V) -> Result<V::Value, Error> {
		let b = self.take::<2>()?;
		visitor.visit_u16(if self.little_endian {
			u16::from_le_bytes(b)
		} else {
			u16::from_be_bytes(b)
		})
	}

	fn deserialize_u32<V: Visitor<'de>>(self, visitor: V) -> Result<V::Value, Error> {
		let b = self.take::<4>()?;
		visitor.visit_u32(if self.little_endian {
			u32::from_le_bytes(b)
		} else {
			u32::from_be_bytes(b)
		})
	}

	fn deserialize_u64<V: Visitor<'de>>(self, visitor: V) -> Result<V::Value, Error> {
		visitor.visit_u64(self.read_u64()?)
	}

	fn deserialize_f32<V: Visitor<'de>>(self, visitor: V) -> Result<V::Value, Error> {
		let b = self.take::<4>()?;
		visitor.visit_f32(if self.little_endian {
			f32::from_le_bytes(b)
		} else {
			f32::from_be_bytes(b)
		})
	}

	fn deserialize_f64<V: Visitor<'de>>(self, visitor: V) -> Result<V::Value, Error> {
		let b = self.take::<8>()?;
		visitor.visit_f64(if self.little_endian {
			f64::from_le_bytes(b)
		} else {
			f64::from_be_bytes(b)
		})
	}

	fn deserialize_char<V: Visitor<'de>>(self, visitor: V) -> Result<V::Value, Error> {
		let b = self.take::<4>()?;
		let raw = if self.little_endian {
			u32::from_le_bytes(b)
		} else {
			u32::from_be_bytes(b)
		};
		let ch = char::from_u32(raw).ok_or(Error::InvalidChar(raw))?;
		visitor.visit_char(ch)
	}

	fn deserialize_str<V: Visitor<'de>>(self, visitor: V) -> Result<V::Value, Error> {
		let len = self.read_len()?;
		let bytes = self.take_slice(len)?;
		let s = std::str::from_utf8(bytes).map_err(|_| Error::InvalidUtf8)?;
		visitor.visit_borrowed_str(s)
	}

	fn deserialize_string<V: Visitor<'de>>(self, visitor: V) -> Result<V::Value, Error> {
		self.deserialize_str(visitor)
	}

	fn deserialize_bytes<V: Visitor<'de>>(self, visitor: V) -> Result<V::Value, Error> {
		let len = self.read_len()?;
		let bytes = self.take_slice(len)?;
		visitor.visit_borrowed_bytes(bytes)
	}

	fn deserialize_byte_buf<V: Visitor<'de>>(self, visitor: V) -> Result<V::Value, Error> {
		let len = self.read_len()?;
		let bytes = self.take_slice(len)?;
		visitor.visit_byte_buf(bytes.to_vec())
	}

	fn deserialize_option<V: Visitor<'de>>(self, visitor: V) -> Result<V::Value, Error> {
		let [nullopt] = self.take::<1>()?;
		match nullopt {
			1 => visitor.visit_none(),
			0 => visitor.visit_some(self),
			other => Err(Error::InvalidBool(other)),
		}
	}

	fn deserialize_unit<V: Visitor<'de>>(self, visitor: V) -> Result<V::Value, Error> {
		visitor.visit_unit()
	}

	fn deserialize_unit_struct<V: Visitor<'de>>(self, _name: &'static str, visitor: V) -> Result<V::Value, Error> {
		visitor.visit_unit()
	}

	fn deserialize_newtype_struct<V: Visitor<'de>>(self, _name: &'static str, visitor: V) -> Result<V::Value, Error> {
		visitor.visit_newtype_struct(self)
	}

	fn deserialize_seq<V: Visitor<'de>>(self, visitor: V) -> Result<V::Value, Error> {
		let remaining = self.read_len()?;
		visitor.visit_seq(CountedAccess { de: self, remaining })
	}

	fn deserialize_tuple<V: Visitor<'de>>(self, len: usize, visitor: V) -> Result<V::Value, Error> {
		visitor.visit_seq(CountedAccess { de: self, remaining: len })
	}

	fn deserialize_tuple_struct<V: Visitor<'de>>(self, _name: &'static str, len: usize, visitor: V) -> Result<V::Value, Error> {
		self.deserialize_tuple(len, visitor)
	}

	fn deserialize_map<V: Visitor<'de>>(self, visitor: V) -> Result<V::Value, Error> {
		let remaining = self.read_len()?;
		visitor.visit_map(CountedAccess { de: self, remaining })
	}

	fn deserialize_struct<V: Visitor<'de>>(
		self,
		_name: &'static str,
		fields: &'static [&'static str],
		visitor: V,
	) -> Result<V::Value, Error> {
		self.deserialize_tuple(fields.len(), visitor)
	}

	fn deserialize_enum<V: Visitor<'de>>(
		self,
		_name: &'static str,
		_variants: &'static [&'static str],
		_visitor: V,
	) -> Result<V::Value, Error> {
		Err(Error::Unsupported("enum"))
	}

	fn deserialize_identifier<V: Visitor<'de>>(self, _visitor: V) -> Result<V::Value, Error> {
		Err(Error::Unsupported("identifier"))
	}

	fn deserialize_ignored_any<V: Visitor<'de>>(self, _visitor: V) -> Result<V::Value, Error> {
		Err(Error::Unsupported("ignored_any"))
	}
}

struct CountedAccess<'a, 'de: 'a> {
	de: &'a mut PortableBinaryDeserializer<'de>,
	remaining: usize,
}

impl<'de> SeqAccess<'de> for CountedAccess<'_, 'de> {
	type Error = Error;

	fn next_element_seed<T: DeserializeSeed<'de>>(&mut self, seed: T) -> Result<Option<T::Value>, Error> {
		if self.remaining == 0 {
			return Ok(None);
		}
		self.remaining -= 1;
		seed.deserialize(&mut *self.de).map(Some)
	}

	fn size_hint(&self) -> Option<usize> {
		Some(self.remaining)
	}
}

impl<'de> MapAccess<'de> for CountedAccess<'_, 'de> {
	type Error = Error;

	fn next_key_seed<K: DeserializeSeed<'de>>(&mut self, seed: K) -> Result<Option<K::Value>, Error> {
		if self.remaining == 0 {
			return Ok(None);
		}
		self.remaining -= 1;
		seed.deserialize(&mut *self.de).map(Some)
	}

	fn next_value_seed<V: DeserializeSeed<'de>>(&mut self, seed: V) -> Result<V::Value, Error> {
		seed.deserialize(&mut *self.de)
	}

	fn size_hint(&self) -> Option<usize> {
		Some(self.remaining)
	}
}
