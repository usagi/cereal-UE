#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"

#pragma warning(push)
#pragma warning(disable:4668)
#include "cereal/cereal.hpp"
#include "cereal/archives/json.hpp"
#include "cereal/archives/portable_binary.hpp"
#pragma warning(pop)

#include "cereal-UE.hxx"

#include "CerealUETester.generated.h"

USTRUCT( BlueprintType )
struct FCerealUE5Telemetry
{
  GENERATED_BODY()

  UPROPERTY( BlueprintReadWrite ) FString AgentName;
  UPROPERTY( BlueprintReadWrite ) FGuid SessionId;
  UPROPERTY( BlueprintReadWrite ) FDateTime TimestampUtc;

  // UE5 Large World Coordinates (double) & explicit float/double math templates
  UPROPERTY( BlueprintReadWrite ) FTransform WorldPose;
  UPROPERTY( BlueprintReadWrite ) FRotator HeadAngles;
  FVector3f VelocityFloat = FVector3f( 0.0f, 0.0f, 0.0f );
  FVector3d HighPrecisionOrigin = FVector3d( 0.0, 0.0, 0.0 );

  UPROPERTY( BlueprintReadWrite ) FLinearColor BeaconColor = FLinearColor::White;
  UPROPERTY( BlueprintReadWrite ) TArray< float > JointAngles;
  UPROPERTY( BlueprintReadWrite ) TMap< FString, int32 > Metrics;
  TOptional< FVector > Waypoint;
};

template < typename Archive >
void serialize( Archive& ar, FCerealUE5Telemetry& p )
{
  ar
  ( cereal::make_nvp( "AgentName", p.AgentName )
  , cereal::make_nvp( "SessionId", p.SessionId )
  , cereal::make_nvp( "TimestampUtc", p.TimestampUtc )
  , cereal::make_nvp( "WorldPose", p.WorldPose )
  , cereal::make_nvp( "HeadAngles", p.HeadAngles )
  , cereal::make_nvp( "VelocityFloat", p.VelocityFloat )
  , cereal::make_nvp( "HighPrecisionOrigin", p.HighPrecisionOrigin )
  , cereal::make_nvp( "BeaconColor", p.BeaconColor )
  , cereal::make_nvp( "JointAngles", p.JointAngles )
  , cereal::make_nvp( "Metrics", p.Metrics )
  , cereal::make_nvp( "Waypoint", p.Waypoint )
  );
}
