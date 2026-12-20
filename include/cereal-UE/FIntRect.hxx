#pragma once
#include "detail/Config.hxx"
#include "FIntPoint.hxx"

namespace cereal
{
#if CEREAL_UE_IS_UE5
  template < typename A, typename IntType >
  inline void serialize( A& a, UE::Math::TIntRect< IntType >& in )
  {
    a
    ( make_nvp( "Min", in.Min )
    , make_nvp( "Max", in.Max )
    );
  }
#else
  template < typename A >
  inline void serialize( A& a, FIntRect& in )
  {
    a
    ( make_nvp( "Min", in.Min )
    , make_nvp( "Max", in.Max )
    );
  }
#endif
}
