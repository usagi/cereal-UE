#pragma once
#include "detail/Config.hxx"
#include "FVector.hxx"

namespace cereal
{
#if CEREAL_UE_IS_UE5
  template < typename A, typename T >
  inline void serialize( A& a, UE::Math::TSphere< T >& in )
  {
    a
    ( make_nvp( "Center", in.Center )
    , make_nvp( "W", in.W )
    );
  }
#else
  template < typename A >
  inline void serialize( A& a, FSphere& in )
  {
    a
    ( make_nvp( "Center", in.Center )
    , make_nvp( "W", in.W )
    );
  }
#endif
}
