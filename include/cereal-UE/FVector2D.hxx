#pragma once
#include "detail/Config.hxx"

namespace cereal
{
#if CEREAL_UE_IS_UE5
  template < typename A, typename T >
  inline void serialize( A& a, UE::Math::TVector2< T >& in )
  {
    a
    ( make_nvp( "X", in.X )
    , make_nvp( "Y", in.Y )
    );
  }
#else
  template < typename A >
  inline void serialize( A& a, FVector2D& in )
  {
    a
    ( make_nvp( "X", in.X )
    , make_nvp( "Y", in.Y )
    );
  }
#endif
}
