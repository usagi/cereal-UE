#include "mock_ue/MockUnrealCore.hxx"

#include <cereal/cereal.hpp>
#include <cereal/archives/binary.hpp>
#include <cereal/archives/json.hpp>
#include <cereal/archives/portable_binary.hpp>
#include <cereal/archives/xml.hpp>
#include <cereal/types/string.hpp>
#include <cereal/types/vector.hpp>

// Verify both canonical cereal-UE.hxx and legacy cereal-UE4.hxx coexist cleanly
#include "cereal-UE.hxx"
#include "cereal-UE4.hxx"

#include <cstdlib>
#include <fstream>
#include <iostream>
#include <sstream>

#define CHECK_TRUE( expr )                                                               \
  do                                                                                     \
  {                                                                                      \
    if ( !( expr ) )                                                                     \
    {                                                                                    \
      std::cerr << "[FAIL] " << __FILE__ << ":" << __LINE__ << ": " << #expr << "\n";    \
      std::exit( 1 );                                                                    \
    }                                                                                    \
  } while ( false )

struct FComprehensivePayload
{
  FString Greeting;
  FString EmptyString;
  FName TagName;
  FText DisplayText;
  FGuid EntityId;
  FSoftObjectPath AssetPath;
  TSoftObjectPtr< UTexture2D > IconTexture;
  FDateTime Timestamp;
  FTimespan Elapsed;

  FColor TintColor;
  FLinearColor HdrColor;

  FVector Position;
  FVector2D Uv;
  FVector4 PlaneVec4;
  FQuat Orientation;
  FRotator EulerAngles;
  FTransform WorldTransform;

  FBox ValidBounds;
  FBox InvalidBounds;
  FBox2D ValidRect2D;
  FBox2D InvalidRect2D;
  FBoxSphereBounds MeshBounds;
  FSphere BoundingSphere;
  FCapsuleShape Capsule;
  FOrientedBox Obb;
  FPlane ClipPlane;
  FMatrix WorldMatrix;
  FMatrix2x2 Mat2x2;
  FQuat2D Rot2D;
  FScale Scale3;
  FScale2D Scale2;
  FShear2D Shear2;
  FTwoVectors Segment;

  FIntPoint PixelCoord;
  FIntVector VoxelCoord;
  FIntVector4 Int4;
  FUintVector4 Uint4;
  FIntRect ViewportRect;

  TArray< uint8 > RawBytes;
  TArray< int32 > Scores;
  TArray< bool > Flags;
  TArray< FString > Labels;
  TArray< FVector > Trajectory;
  TSet< int32 > UniqueIds;
  TMap< FString, int32 > Inventory;
  TOptional< FVector > OptionalTargetSet;
  TOptional< FString > OptionalNoteEmpty;
  TPair< FString, int32 > KeyScorePair;
  FFloatInterval SpeedRange;
  TBigInt< 96 > BigToken;

#if ENGINE_MAJOR_VERSION >= 5
  // Explicitly test mixed float/double LWC specializations simultaneously!
  FVector3f PositionFloat;
  FVector3d PositionDouble;
  FQuat4f RotationFloat;
  FRotator3f RotatorFloat;
  FTransform3f TransformFloat;
  FBox3f BoxFloat;
  FMatrix2x2d Mat2x2Double;
  FCompactBoxSphereBounds CompactBounds;
#endif

  bool operator==( const FComprehensivePayload& o ) const
  {
    const bool base_eq =
      Greeting == o.Greeting &&
      EmptyString == o.EmptyString &&
      TagName == o.TagName &&
      DisplayText.EqualTo( o.DisplayText ) &&
      EntityId == o.EntityId &&
      AssetPath == o.AssetPath &&
      IconTexture == o.IconTexture &&
      Timestamp == o.Timestamp &&
      Elapsed == o.Elapsed &&
      TintColor == o.TintColor &&
      HdrColor == o.HdrColor &&
      Position == o.Position &&
      Uv == o.Uv &&
      PlaneVec4 == o.PlaneVec4 &&
      Orientation == o.Orientation &&
      EulerAngles == o.EulerAngles &&
      WorldTransform == o.WorldTransform &&
      ValidBounds == o.ValidBounds &&
      InvalidBounds == o.InvalidBounds &&
      ValidRect2D == o.ValidRect2D &&
      InvalidRect2D == o.InvalidRect2D &&
      MeshBounds == o.MeshBounds &&
      BoundingSphere == o.BoundingSphere &&
      Capsule == o.Capsule &&
      Obb == o.Obb &&
      ClipPlane == o.ClipPlane &&
      WorldMatrix == o.WorldMatrix &&
      Mat2x2 == o.Mat2x2 &&
      Rot2D == o.Rot2D &&
      Scale3 == o.Scale3 &&
      Scale2 == o.Scale2 &&
      Shear2 == o.Shear2 &&
      Segment == o.Segment &&
      PixelCoord == o.PixelCoord &&
      VoxelCoord == o.VoxelCoord &&
      Int4 == o.Int4 &&
      Uint4 == o.Uint4 &&
      ViewportRect == o.ViewportRect &&
      RawBytes == o.RawBytes &&
      Scores == o.Scores &&
      Flags == o.Flags &&
      Labels == o.Labels &&
      Trajectory == o.Trajectory &&
      UniqueIds == o.UniqueIds &&
      Inventory == o.Inventory &&
      OptionalTargetSet == o.OptionalTargetSet &&
      OptionalNoteEmpty == o.OptionalNoteEmpty &&
      KeyScorePair == o.KeyScorePair &&
      SpeedRange == o.SpeedRange &&
      BigToken == o.BigToken;

#if ENGINE_MAJOR_VERSION >= 5
    return base_eq &&
      PositionFloat == o.PositionFloat &&
      PositionDouble == o.PositionDouble &&
      RotationFloat == o.RotationFloat &&
      RotatorFloat == o.RotatorFloat &&
      TransformFloat == o.TransformFloat &&
      BoxFloat == o.BoxFloat &&
      Mat2x2Double == o.Mat2x2Double &&
      CompactBounds == o.CompactBounds;
#else
    return base_eq;
#endif
  }
};

template < typename A >
void serialize( A& a, FComprehensivePayload& p )
{
  a
  ( cereal::make_nvp( "Greeting", p.Greeting )
  , cereal::make_nvp( "EmptyString", p.EmptyString )
  , cereal::make_nvp( "TagName", p.TagName )
  , cereal::make_nvp( "DisplayText", p.DisplayText )
  , cereal::make_nvp( "EntityId", p.EntityId )
  , cereal::make_nvp( "AssetPath", p.AssetPath )
  , cereal::make_nvp( "IconTexture", p.IconTexture )
  , cereal::make_nvp( "Timestamp", p.Timestamp )
  , cereal::make_nvp( "Elapsed", p.Elapsed )
  , cereal::make_nvp( "TintColor", p.TintColor )
  , cereal::make_nvp( "HdrColor", p.HdrColor )
  , cereal::make_nvp( "Position", p.Position )
  , cereal::make_nvp( "Uv", p.Uv )
  , cereal::make_nvp( "PlaneVec4", p.PlaneVec4 )
  , cereal::make_nvp( "Orientation", p.Orientation )
  , cereal::make_nvp( "EulerAngles", p.EulerAngles )
  , cereal::make_nvp( "WorldTransform", p.WorldTransform )
  , cereal::make_nvp( "ValidBounds", p.ValidBounds )
  , cereal::make_nvp( "InvalidBounds", p.InvalidBounds )
  , cereal::make_nvp( "ValidRect2D", p.ValidRect2D )
  , cereal::make_nvp( "InvalidRect2D", p.InvalidRect2D )
  , cereal::make_nvp( "MeshBounds", p.MeshBounds )
  , cereal::make_nvp( "BoundingSphere", p.BoundingSphere )
  , cereal::make_nvp( "Capsule", p.Capsule )
  , cereal::make_nvp( "Obb", p.Obb )
  , cereal::make_nvp( "ClipPlane", p.ClipPlane )
  , cereal::make_nvp( "WorldMatrix", p.WorldMatrix )
  , cereal::make_nvp( "Mat2x2", p.Mat2x2 )
  , cereal::make_nvp( "Rot2D", p.Rot2D )
  , cereal::make_nvp( "Scale3", p.Scale3 )
  , cereal::make_nvp( "Scale2", p.Scale2 )
  , cereal::make_nvp( "Shear2", p.Shear2 )
  , cereal::make_nvp( "Segment", p.Segment )
  , cereal::make_nvp( "PixelCoord", p.PixelCoord )
  , cereal::make_nvp( "VoxelCoord", p.VoxelCoord )
  , cereal::make_nvp( "Int4", p.Int4 )
  , cereal::make_nvp( "Uint4", p.Uint4 )
  , cereal::make_nvp( "ViewportRect", p.ViewportRect )
  , cereal::make_nvp( "RawBytes", p.RawBytes )
  , cereal::make_nvp( "Scores", p.Scores )
  , cereal::make_nvp( "Flags", p.Flags )
  , cereal::make_nvp( "Labels", p.Labels )
  , cereal::make_nvp( "Trajectory", p.Trajectory )
  , cereal::make_nvp( "UniqueIds", p.UniqueIds )
  , cereal::make_nvp( "Inventory", p.Inventory )
  , cereal::make_nvp( "OptionalTargetSet", p.OptionalTargetSet )
  , cereal::make_nvp( "OptionalNoteEmpty", p.OptionalNoteEmpty )
  , cereal::make_nvp( "KeyScorePair", p.KeyScorePair )
  , cereal::make_nvp( "SpeedRange", p.SpeedRange )
  , cereal::make_nvp( "BigToken", p.BigToken )
  );
#if ENGINE_MAJOR_VERSION >= 5
  a
  ( cereal::make_nvp( "PositionFloat", p.PositionFloat )
  , cereal::make_nvp( "PositionDouble", p.PositionDouble )
  , cereal::make_nvp( "RotationFloat", p.RotationFloat )
  , cereal::make_nvp( "RotatorFloat", p.RotatorFloat )
  , cereal::make_nvp( "TransformFloat", p.TransformFloat )
  , cereal::make_nvp( "BoxFloat", p.BoxFloat )
  , cereal::make_nvp( "Mat2x2Double", p.Mat2x2Double )
  , cereal::make_nvp( "CompactBounds", p.CompactBounds )
  );
#endif
}

// Packet struct shared 1-to-1 with Rust serde interop test!
struct FRustTelemetryPacket
{
  FString AgentName;
  FGuid SessionId;
  FDateTime TimestampUtc;
  FTransform Pose;
  FRotator HeadAngles;
  FLinearColor BeaconColor;
  TArray< float > JointAngles;
  TMap< FString, int32 > Metrics;
  TOptional< FVector > Waypoint;

  bool operator==( const FRustTelemetryPacket& o ) const
  {
    return AgentName == o.AgentName &&
           SessionId == o.SessionId &&
           TimestampUtc == o.TimestampUtc &&
           Pose == o.Pose &&
           HeadAngles == o.HeadAngles &&
           BeaconColor == o.BeaconColor &&
           JointAngles == o.JointAngles &&
           Metrics == o.Metrics &&
           Waypoint == o.Waypoint;
  }
};

template < typename A >
void serialize( A& a, FRustTelemetryPacket& p )
{
  a
  ( cereal::make_nvp( "AgentName", p.AgentName )
  , cereal::make_nvp( "SessionId", p.SessionId )
  , cereal::make_nvp( "TimestampUtc", p.TimestampUtc )
  , cereal::make_nvp( "Pose", p.Pose )
  , cereal::make_nvp( "HeadAngles", p.HeadAngles )
  , cereal::make_nvp( "BeaconColor", p.BeaconColor )
  , cereal::make_nvp( "JointAngles", p.JointAngles )
  , cereal::make_nvp( "Metrics", p.Metrics )
  , cereal::make_nvp( "Waypoint", p.Waypoint )
  );
}

static FComprehensivePayload make_sample_payload()
{
  FComprehensivePayload p{};
  p.Greeting = FString::FromUtf8( "Hello, こんにちは, чай, 🚀!" );
  p.EmptyString = FString();
  p.TagName = FName( u"Player.Character.Usagi" );
  p.DisplayText = FText::FromString( FString::FromUtf8( "うさぎネットワーク" ) );
  p.EntityId = FGuid( 0x550e8400u, 0xe29b41d4u, 0xa7164466u, 0x55440000u );
  p.AssetPath = FSoftObjectPath( u"/Game/Characters/Usagi/BP_Usagi.BP_Usagi" );
  p.IconTexture = TSoftObjectPtr< UTexture2D >( FSoftObjectPath( u"/Game/UI/T_Icon.T_Icon" ) );
  p.Timestamp = FDateTime( u"2026-12-20T15:30:00.000Z" );
  p.Elapsed = FTimespan( u"+123.04:05:06.789" );

  p.TintColor = FColor( 255, 128, 64, 240 );
  p.HdrColor = FLinearColor( 0.25f, 0.75f, 1.50f, 1.0f );

  p.Position = FVector( 10.5f, -20.25f, 300.125f );
  p.Uv = FVector2D( 0.25f, 0.75f );
  p.PlaneVec4 = FVector4( 1.0f, 2.0f, 3.0f, 4.0f );
  p.Orientation = FQuat( 0.0f, 0.0f, 0.70710678f, 0.70710678f );
  p.EulerAngles = FRotator( 15.0f, 90.0f, -5.0f );
  p.WorldTransform = FTransform( p.Orientation, p.Position, FVector( 1.0f, 1.0f, 2.0f ) );

  // Explicitly test BOTH valid=1 and valid=0 to prove FBox::IsValid & FBox2D::bIsValid bugfix!
  p.ValidBounds = FBox( FVector( -1, -2, -3 ), FVector( 4, 5, 6 ), 1 );
  p.InvalidBounds = FBox( FVector( 0, 0, 0 ), FVector( 0, 0, 0 ), 0 );
  p.ValidRect2D = FBox2D( FVector2D( -10, -20 ), FVector2D( 30, 40 ), true );
  p.InvalidRect2D = FBox2D( FVector2D( 0, 0 ), FVector2D( 0, 0 ), false );
  p.MeshBounds = FBoxSphereBounds( FVector( 1, 2, 3 ), FVector( 10, 20, 30 ), 37.41657f );
  p.BoundingSphere = FSphere( FVector( 3, 4, 5 ), 12.5f );
  p.Capsule = FCapsuleShape( FVector( 0, 0, 88 ), 34.0f, FVector( 0, 0, 1 ), 176.0f );
  p.Obb.Center = FVector( 4, 5, 6 );
  p.Obb.ExtentX = 2.0f; p.Obb.ExtentY = 3.0f; p.Obb.ExtentZ = 4.0f;
  p.ClipPlane = FPlane( 0.0f, 0.0f, 1.0f, -50.0f );
  p.WorldMatrix = FMatrix::Identity();
  p.WorldMatrix.M[ 3 ][ 0 ] = 42.0f;
  p.Mat2x2 = FMatrix2x2( 1.5f, -0.5f, 0.5f, 1.5f );
  using Vec2For2D = std::decay_t< decltype( p.Rot2D.GetVector() ) >;
  p.Rot2D = FQuat2D( Vec2For2D( 0.8f, 0.6f ) );
  p.Scale3 = FScale( FVector( 2.0f, 3.0f, 4.0f ) );
  p.Scale2 = FScale2D( Vec2For2D( 1.25f, 2.5f ) );
  p.Shear2 = FShear2D( Vec2For2D( 0.1f, -0.2f ) );
  p.Segment = FTwoVectors( FVector( 0, 0, 0 ), FVector( 100, 200, 300 ) );

  p.PixelCoord = FIntPoint( 1920, 1080 );
  p.VoxelCoord = FIntVector( -12, 34, -56 );
  p.Int4 = FIntVector4( -1, -2, 3, 4 );
  p.Uint4 = FUintVector4( 10u, 20u, 30u, 40u );
  p.ViewportRect = FIntRect( FIntPoint( 0, 0 ), FIntPoint( 2560, 1440 ) );

  p.RawBytes = { 0x00, 0x42, 0x7F, 0x80, 0xFE, 0xFF };
  p.Scores = { 100, -250, 9999 };
  p.Flags = { true, false, true, true, false };
  p.Labels = { FString::FromUtf8( "alpha" ), FString::FromUtf8( "β" ), FString::FromUtf8( "うさぎ" ) };
  p.Trajectory = { FVector( 0, 0, 0 ), FVector( 1, 2, 3 ), FVector( 4, 5, 6 ) };
  p.UniqueIds = { 3, 1, 4, 1, 5, 9 };
  p.Inventory.Emplace( FString::FromUtf8( "potion" ), 5 );
  p.Inventory.Emplace( FString::FromUtf8( "keycap" ), 108 );
  p.OptionalTargetSet = FVector( 7.0f, 8.0f, 9.0f );
  p.OptionalNoteEmpty.Reset();
  p.KeyScorePair = TPair< FString, int32 >( FString::FromUtf8( "combo" ), 777 );
  p.SpeedRange = FFloatInterval( 120.0f, 600.0f );
  p.BigToken.Parse( u"0x0123456789ABCDEF01234567" );

#if ENGINE_MAJOR_VERSION >= 5
  p.PositionFloat = FVector3f( 1.25f, -2.5f, 3.75f );
  p.PositionDouble = FVector3d( 123456789.125, -987654321.875, 0.0001220703125 );
  p.RotationFloat = FQuat4f( 0.0f, 0.70710678f, 0.0f, 0.70710678f );
  p.RotatorFloat = FRotator3f( 10.0f, 20.0f, 30.0f );
  p.TransformFloat = FTransform3f( p.RotationFloat, p.PositionFloat, FVector3f( 1.0f, 2.0f, 3.0f ) );
  p.BoxFloat = FBox3f( FVector3f( -5.0f, -5.0f, 0.0f ), FVector3f( 5.0f, 5.0f, 10.0f ), 1 );
  p.Mat2x2Double = FMatrix2x2d( 2.125, -0.375, 0.375, 2.125 );
  p.CompactBounds = FCompactBoxSphereBounds( FVector3d( 1000.5, 2000.25, 3000.75 ), FVector3f( 50.0f, 60.0f, 70.0f ), 104.88088f );
#endif
  return p;
}

static void verify_stl_binary_wire_compatibility()
{
  // Verify TArray<int32> and FString binary wire layout matches std::vector<int32_t> and std::string!
  TArray< int32 > ue_arr = { 10, -20, 300, 4000 };
  FString ue_str = FString::FromUtf8( "wire-compat-check-兎" );

  std::stringstream ss( std::ios::in | std::ios::out | std::ios::binary );
  {
    cereal::PortableBinaryOutputArchive out( ss );
    out( ue_arr, ue_str );
  }
  std::vector< std::int32_t > std_vec;
  std::string std_str;
  {
    cereal::PortableBinaryInputArchive in( ss );
    in( std_vec, std_str );
  }
  CHECK_TRUE( std_vec.size() == 4 && std_vec[ 0 ] == 10 && std_vec[ 1 ] == -20 && std_vec[ 2 ] == 300 && std_vec[ 3 ] == 4000 );
  CHECK_TRUE( std_str == "wire-compat-check-兎" );
}

int main( int argc, char** argv )
{
  const auto original = make_sample_payload();

  // 1. JSON round-trip
  {
    std::stringstream ss;
    {
      cereal::JSONOutputArchive ar( ss );
      ar( cereal::make_nvp( "Payload", original ) );
    }
    const std::string json_str = ss.str();
    CHECK_TRUE( json_str.find( "550e8400-e29b-41d4-a716-446655440000" ) != std::string::npos );

    FComprehensivePayload loaded{};
    {
      cereal::JSONInputArchive ar( ss );
      ar( cereal::make_nvp( "Payload", loaded ) );
    }
    CHECK_TRUE( original == loaded );
    CHECK_TRUE( loaded.ValidBounds.IsValid == 1 );
    CHECK_TRUE( loaded.InvalidBounds.IsValid == 0 );
    CHECK_TRUE( loaded.ValidRect2D.bIsValid == true );
    CHECK_TRUE( loaded.InvalidRect2D.bIsValid == false );
  }

  // 2. XML round-trip
  {
    std::stringstream ss;
    {
      cereal::XMLOutputArchive ar( ss );
      ar( cereal::make_nvp( "Payload", original ) );
    }
    FComprehensivePayload loaded{};
    {
      cereal::XMLInputArchive ar( ss );
      ar( cereal::make_nvp( "Payload", loaded ) );
    }
    CHECK_TRUE( original == loaded );
  }

  // 3. Binary round-trip
  {
    std::stringstream ss( std::ios::in | std::ios::out | std::ios::binary );
    {
      cereal::BinaryOutputArchive ar( ss );
      ar( original );
    }
    FComprehensivePayload loaded{};
    {
      cereal::BinaryInputArchive ar( ss );
      ar( loaded );
    }
    CHECK_TRUE( original == loaded );
  }

  // 4. PortableBinary round-trip
  {
    std::stringstream ss( std::ios::in | std::ios::out | std::ios::binary );
    {
      cereal::PortableBinaryOutputArchive ar( ss );
      ar( original );
    }
    FComprehensivePayload loaded{};
    {
      cereal::PortableBinaryInputArchive ar( ss );
      ar( loaded );
    }
    CHECK_TRUE( original == loaded );
  }

  // 5. STL wire compatibility check
  verify_stl_binary_wire_compatibility();

  // 6. Optional CLI mode for live C++ <-> Rust file exchange test!
  // Usage:
  //   test_cereal_ue --emit-rust-fixtures <json_path> <pbin_path>
  //   test_cereal_ue --verify-rust-mutated <json_path> <pbin_path>
  if ( argc == 4 && std::string( argv[ 1 ] ) == "--emit-rust-fixtures" )
  {
    FRustTelemetryPacket pkt{};
    pkt.AgentName = FString::FromUtf8( "USAGI-Rover-01 (兎)" );
    pkt.SessionId = FGuid( 0x550e8400u, 0xe29b41d4u, 0xa7164466u, 0x55440000u );
    pkt.TimestampUtc = FDateTime( u"2026-12-20T06:45:00.000Z" );
    pkt.Pose = FTransform( FQuat( 0.0f, 0.0f, 0.38268343f, 0.92387953f ), FVector( 12.5f, -4.25f, 88.0f ), FVector( 1.0f, 1.0f, 1.0f ) );
    pkt.HeadAngles = FRotator( 10.0f, 45.0f, 0.0f );
    pkt.BeaconColor = FLinearColor( 0.95f, 0.78f, 0.25f, 1.0f );
    pkt.JointAngles = { 0.25f, -0.5f, 1.25f, 0.0f };
    pkt.Metrics.Emplace( FString::FromUtf8( "fps" ), 120 );
    pkt.Metrics.Emplace( FString::FromUtf8( "ping_ms" ), 7 );
    pkt.Waypoint = FVector( 100.0f, 200.0f, 30.0f );

    {
      std::ofstream jf( argv[ 2 ], std::ios::binary );
      cereal::JSONOutputArchive jar( jf );
      jar( cereal::make_nvp( "Telemetry", pkt ) );
    }
    {
      std::ofstream bf( argv[ 3 ], std::ios::binary );
      cereal::PortableBinaryOutputArchive bar( bf );
      bar( pkt );
    }
  }
  else if ( argc == 4 && std::string( argv[ 1 ] ) == "--verify-rust-mutated" )
  {
    FRustTelemetryPacket from_json{};
    FRustTelemetryPacket from_bin{};
    {
      std::ifstream jf( argv[ 2 ], std::ios::binary );
      cereal::JSONInputArchive jar( jf );
      jar( cereal::make_nvp( "Telemetry", from_json ) );
    }
    {
      std::ifstream bf( argv[ 3 ], std::ios::binary );
      cereal::PortableBinaryInputArchive bar( bf );
      bar( from_bin );
    }
    CHECK_TRUE( from_json == from_bin );
    CHECK_TRUE( from_json.AgentName == FString::FromUtf8( "USAGI-Rover-01 (兎) [Rust-Verified]" ) );
    CHECK_TRUE( from_json.JointAngles.Num() == 5 && std::fabs( from_json.JointAngles[ 4 ] - 3.5f ) < 1e-5f );
    const int32* ack = from_json.Metrics.Find( FString::FromUtf8( "rust_ack" ) );
    CHECK_TRUE( ack != nullptr && *ack == 1 );
    CHECK_TRUE( !from_json.Waypoint.IsSet() );
    std::cout << "[OK] C++ verified Rust-mutated JSON and PortableBinary payloads!\n";
  }

  std::cout << "[OK] All cereal-UE tests passed (ENGINE_MAJOR_VERSION=" << ENGINE_MAJOR_VERSION << ")!\n";
  return 0;
}
