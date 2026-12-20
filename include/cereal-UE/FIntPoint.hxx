#pragma once
#include "detail/Config.hxx"

namespace cereal
{
#if CEREAL_UE_IS_UE5
  template < typename A, typename IntType >
  inline void serialize( A& a, UE::Math::TIntPoint< IntType >& in )
  {
    a
    ( make_nvp( "X", in.X )
    , make_nvp( "Y", in.Y )
    );
  }
#else
  template < typename A >
  inline void serialize( A& a, FIntPoint& in )
  {
    a
    ( make_nvp( "X", in.X )
    , make_nvp( "Y", in.Y )
    );
  }
#endif
}
