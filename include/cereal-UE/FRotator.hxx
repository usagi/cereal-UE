#pragma once
#include "detail/Config.hxx"

namespace cereal
{
#if CEREAL_UE_IS_UE5
  template < typename A, typename T >
  inline void serialize( A& a, UE::Math::TRotator< T >& in )
  {
    a
    ( make_nvp( "Pitch", in.Pitch )
    , make_nvp( "Yaw", in.Yaw )
    , make_nvp( "Roll", in.Roll )
    );
  }
#else
  template < typename A >
  inline void serialize( A& a, FRotator& in )
  {
    a
    ( make_nvp( "Pitch", in.Pitch )
    , make_nvp( "Yaw", in.Yaw )
    , make_nvp( "Roll", in.Roll )
    );
  }
#endif
}
