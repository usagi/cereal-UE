#pragma once
#include "detail/Config.hxx"
#include "FVector2D.hxx"

namespace cereal
{
#if CEREAL_UE_IS_UE5
  template < typename A, typename T >
  inline void serialize( A& a, UE::Math::TBox2< T >& in )
  {
    a
    ( make_nvp( "bIsValid", in.bIsValid )
    , make_nvp( "Min", in.Min )
    , make_nvp( "Max", in.Max )
    );
  }
#else
  template < typename A >
  inline void serialize( A& a, FBox2D& in )
  {
    a
    ( make_nvp( "bIsValid", in.bIsValid )
    , make_nvp( "Min", in.Min )
    , make_nvp( "Max", in.Max )
    );
  }
#endif
}
