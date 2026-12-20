#pragma once
#include "detail/Config.hxx"

namespace cereal
{
#if CEREAL_UE_IS_UE5
  template < typename A, typename T >
  inline void serialize( A& a, UE::Math::TVector4< T >& in )
  {
    a
    ( make_nvp( "X", in.X )
    , make_nvp( "Y", in.Y )
    , make_nvp( "Z", in.Z )
    , make_nvp( "W", in.W )
    );
  }
#else
  template < typename A >
  inline void serialize( A& a, FVector4& in )
  {
    a
    ( make_nvp( "X", in.X )
    , make_nvp( "Y", in.Y )
    , make_nvp( "Z", in.Z )
    , make_nvp( "W", in.W )
    );
  }
#endif
}
