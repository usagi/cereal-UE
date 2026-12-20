use std::collections::BTreeMap;
use std::path::PathBuf;
use std::process::Command;

use cereal_ue_serde::{
	FBox, FColor, FLinearColor, FQuat, FRotator, FTransform, FVector, FVector3f, cereal_map, cereal_optional, portable_binary,
};
use serde::{Deserialize, Serialize};

#[derive(Debug, Clone, PartialEq, Serialize, Deserialize)]
struct TelemetryEnvelope {
	#[serde(rename = "Telemetry")]
	telemetry: RustTelemetryPacket,
}

#[derive(Debug, Clone, PartialEq, Serialize, Deserialize)]
struct RustTelemetryPacket {
	#[serde(rename = "AgentName")]
	agent_name: String,
	#[serde(rename = "SessionId")]
	session_id: String,
	#[serde(rename = "TimestampUtc")]
	timestamp_utc: String,
	#[serde(rename = "Pose")]
	pose: FTransform,
	#[serde(rename = "HeadAngles")]
	head_angles: FRotator,
	#[serde(rename = "BeaconColor")]
	beacon_color: FLinearColor,
	#[serde(rename = "JointAngles")]
	joint_angles: Vec<f32>,
	#[serde(rename = "Metrics", with = "cereal_map")]
	metrics: BTreeMap<String, i32>,
	#[serde(rename = "Waypoint", with = "cereal_optional")]
	waypoint: Option<FVector>,
}

#[test]
fn pure_rust_json_and_portable_binary_roundtrip() {
	let mut metrics = BTreeMap::new();
	metrics.insert("fps".to_owned(), 144);
	metrics.insert("triangles".to_owned(), 250_000);

	let pkt = RustTelemetryPacket {
		agent_name: "USAGI-Drone (兎)".to_owned(),
		session_id: "550e8400-e29b-41d4-a716-446655440000".to_owned(),
		timestamp_utc: "2026-12-20T07:00:00.000Z".to_owned(),
		pose: FTransform {
			rotation: FQuat {
				x: 0.0,
				y: 0.0,
				z: 0.0,
				w: 1.0,
			},
			translation: FVector::new(10.0, 20.0, 30.0),
			scale_3d: FVector::new(1.0, 1.0, 1.0),
		},
		head_angles: FRotator {
			pitch: 5.0,
			yaw: 90.0,
			roll: -2.5,
		},
		beacon_color: FLinearColor {
			r: 0.9,
			g: 0.8,
			b: 0.2,
			a: 1.0,
		},
		joint_angles: vec![0.1, -0.2, 0.3],
		metrics,
		waypoint: Some(FVector::new(100.0, -200.0, 50.0)),
	};

	let json = serde_json::to_string_pretty(&TelemetryEnvelope { telemetry: pkt.clone() }).expect("json encode");
	let from_json: TelemetryEnvelope = serde_json::from_str(&json).expect("json decode");
	assert_eq!(from_json.telemetry, pkt);

	let pbin = portable_binary::to_vec(&pkt).expect("portable_binary encode");
	assert_eq!(pbin[0], 1u8, "little-endian header byte");
	let from_pbin: RustTelemetryPacket = portable_binary::from_slice(&pbin).expect("portable_binary decode");
	assert_eq!(from_pbin, pkt);

	// Also verify None optional and FBox / FVector3f / FColor
	let mut pkt_none = pkt;
	pkt_none.waypoint = None;
	let json_none = serde_json::to_string(&pkt_none).expect("json none");
	assert!(json_none.contains(r#""nullopt":true"#));
	let decoded_none: RustTelemetryPacket = serde_json::from_str(&json_none).expect("json none decode");
	assert_eq!(decoded_none, pkt_none);

	let pbin_none = portable_binary::to_vec(&pkt_none).expect("pbin none");
	let decoded_pbin_none: RustTelemetryPacket = portable_binary::from_slice(&pbin_none).expect("pbin none decode");
	assert_eq!(decoded_pbin_none, pkt_none);

	let bounds = FBox {
		is_valid: 1,
		min: FVector::new(-1.0, -2.0, -3.0),
		max: FVector::new(4.0, 5.0, 6.0),
	};
	let color = FColor {
		r: 255,
		g: 180,
		b: 60,
		a: 255,
	};
	let v3f = FVector3f::new(1.5, -2.5, 3.5);
	let raw = portable_binary::to_vec(&(bounds, color, v3f)).expect("tuple encode");
	let (b2, c2, v2): (FBox, FColor, FVector3f) = portable_binary::from_slice(&raw).expect("tuple decode");
	assert_eq!(b2, bounds);
	assert_eq!(c2, color);
	assert_eq!(v2, v3f);
}

#[test]
fn big_endian_portable_binary_decode() {
	// Stream header 0x00 (BigEndian) + u32(0x12345678) + u64 len(2) + "OK"
	let mut stream = vec![0u8];
	stream.extend_from_slice(&0x1234_5678u32.to_be_bytes());
	stream.extend_from_slice(&2u64.to_be_bytes());
	stream.extend_from_slice(b"OK");

	let (num, text): (u32, String) = portable_binary::from_slice(&stream).expect("big-endian decode");
	assert_eq!(num, 0x1234_5678);
	assert_eq!(text, "OK");
}

#[test]
fn live_cpp_cereal_ue_roundtrip_if_binary_configured() {
	let Ok(cpp_exe) = std::env::var("CEREAL_UE_CPP_TEST_BIN") else {
		return;
	};
	let bin_path = PathBuf::from(cpp_exe);
	assert!(bin_path.exists(), "CEREAL_UE_CPP_TEST_BIN does not exist: {}", bin_path.display());

	let tmp = std::env::temp_dir().join(format!("cereal_ue_interop_{}", std::process::id()));
	std::fs::create_dir_all(&tmp).expect("create temp dir");
	let cpp_json = tmp.join("from_cpp.json");
	let cpp_pbin = tmp.join("from_cpp.pbin");
	let rust_json = tmp.join("from_rust.json");
	let rust_pbin = tmp.join("from_rust.pbin");

	let status_emit = Command::new(&bin_path)
		.arg("--emit-rust-fixtures")
		.arg(&cpp_json)
		.arg(&cpp_pbin)
		.status()
		.expect("run C++ fixture emitter");
	assert!(status_emit.success(), "C++ --emit-rust-fixtures failed");

	let json_bytes = std::fs::read_to_string(&cpp_json).expect("read cpp json");
	let pbin_bytes = std::fs::read(&cpp_pbin).expect("read cpp pbin");

	let env_from_json: TelemetryEnvelope = serde_json::from_str(&json_bytes).expect("Rust decode C++ JSON");
	let pkt_from_pbin: RustTelemetryPacket = portable_binary::from_slice(&pbin_bytes).expect("Rust decode C++ PortableBinary");

	assert_eq!(env_from_json.telemetry.agent_name, "USAGI-Rover-01 (兎)");
	assert_eq!(env_from_json.telemetry.session_id, "550e8400-e29b-41d4-a716-446655440000");
	assert_eq!(env_from_json.telemetry.metrics.get("fps"), Some(&120));
	assert_eq!(env_from_json.telemetry.waypoint, Some(FVector::new(100.0, 200.0, 30.0)));

	// Compare fields between JSON and PortableBinary (allowing tiny float precision difference from JSON text formatting)
	assert_eq!(pkt_from_pbin.agent_name, env_from_json.telemetry.agent_name);
	assert_eq!(pkt_from_pbin.session_id, env_from_json.telemetry.session_id);
	assert_eq!(pkt_from_pbin.joint_angles, env_from_json.telemetry.joint_angles);
	assert_eq!(pkt_from_pbin.metrics, env_from_json.telemetry.metrics);
	assert_eq!(pkt_from_pbin.waypoint, env_from_json.telemetry.waypoint);

	// Mutate in Rust and write back BOTH JSON and PortableBinary for C++ to verify!
	let mut mutated = pkt_from_pbin;
	mutated.agent_name.push_str(" [Rust-Verified]");
	mutated.joint_angles.push(3.5);
	mutated.metrics.insert("rust_ack".to_owned(), 1);
	mutated.waypoint = None;

	let out_json = serde_json::to_string_pretty(&TelemetryEnvelope {
		telemetry: mutated.clone(),
	})
	.expect("Rust encode JSON");
	let out_pbin = portable_binary::to_vec(&mutated).expect("Rust encode PortableBinary");

	std::fs::write(&rust_json, out_json).expect("write rust json");
	std::fs::write(&rust_pbin, out_pbin).expect("write rust pbin");

	let status_verify = Command::new(&bin_path)
		.arg("--verify-rust-mutated")
		.arg(&rust_json)
		.arg(&rust_pbin)
		.status()
		.expect("run C++ verifier");
	assert!(status_verify.success(), "C++ --verify-rust-mutated failed");

	let _ = std::fs::remove_dir_all(&tmp);
}
