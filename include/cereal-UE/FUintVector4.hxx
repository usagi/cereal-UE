#pragma once
#include "detail/Config.hxx"
#include "FIntVector4.hxx"

#if !CEREAL_UE_IS_UE5
namespace cereal
{
  template < typename A >
  inline void serialize( A& a, FUintVector4& in )
  {
    a
    ( make_nvp( "X", in.X )
    , make_nvp( "Y", in.Y )
    , make_nvp( "Z", in.Z )
    , make_nvp( "W", in.W )
    );
  }
}
#endif
