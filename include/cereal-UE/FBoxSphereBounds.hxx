#pragma once
#include "detail/Config.hxx"
#include "FVector.hxx"

namespace cereal
{
#if CEREAL_UE_IS_UE5
  template < typename A, typename T, typename TExtent >
  inline void serialize( A& a, UE::Math::TBoxSphereBounds< T, TExtent >& in )
  {
    a
    ( make_nvp( "Origin", in.Origin )
    , make_nvp( "BoxExtent", in.BoxExtent )
    , make_nvp( "SphereRadius", in.SphereRadius )
    );
  }
#else
  template < typename A >
  inline void serialize( A& a, FBoxSphereBounds& in )
  {
    a
    ( make_nvp( "Origin", in.Origin )
    , make_nvp( "BoxExtent", in.BoxExtent )
    , make_nvp( "SphereRadius", in.SphereRadius )
    );
  }
#endif
}
