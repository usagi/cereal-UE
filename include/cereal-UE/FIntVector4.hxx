#pragma once
#include "detail/Config.hxx"

namespace cereal
{
#if CEREAL_UE_IS_UE5
  template < typename A, typename IntType >
  inline void serialize( A& a, UE::Math::TIntVector4< IntType >& in )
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
  inline void serialize( A& a, FIntVector4& in )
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
