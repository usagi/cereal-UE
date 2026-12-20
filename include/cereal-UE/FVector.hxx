#pragma once
#include "detail/Config.hxx"

namespace cereal
{
#if CEREAL_UE_IS_UE5
  template < typename A, typename T >
  inline void serialize( A& a, UE::Math::TVector< T >& in )
  {
    a
    ( make_nvp( "X", in.X )
    , make_nvp( "Y", in.Y )
    , make_nvp( "Z", in.Z )
    );
  }
#else
  template < typename A >
  inline void serialize( A& a, FVector& in )
  {
    a
    ( make_nvp( "X", in.X )
    , make_nvp( "Y", in.Y )
    , make_nvp( "Z", in.Z )
    );
  }
#endif
}
