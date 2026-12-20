#pragma once
#include "detail/Config.hxx"
#include "FVector.hxx"

namespace cereal
{
#if CEREAL_UE_IS_UE5
  template < typename A, typename T >
  inline void serialize( A& a, UE::Math::TBox< T >& in )
  {
    a
    ( make_nvp( "IsValid", in.IsValid )
    , make_nvp( "Min", in.Min )
    , make_nvp( "Max", in.Max )
    );
  }
#else
  template < typename A >
  inline void serialize( A& a, FBox& in )
  {
    a
    ( make_nvp( "IsValid", in.IsValid )
    , make_nvp( "Min", in.Min )
    , make_nvp( "Max", in.Max )
    );
  }
#endif
}
