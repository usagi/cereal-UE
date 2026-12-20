#pragma once
#include "detail/Config.hxx"

#if defined( __has_include )
  #if __has_include( "Math/TransformCalculus2D.h" )
    #include "Math/TransformCalculus2D.h"
  #endif
#endif

namespace cereal
{
#if CEREAL_UE_IS_UE5
  template < typename A, typename T >
  inline void CEREAL_SAVE_FUNCTION_NAME( A& a, const TMatrix2x2< T >& in )
  {
    T m00 = T( 0 ), m01 = T( 0 ), m10 = T( 0 ), m11 = T( 0 );
    in.GetMatrix( m00, m01, m10, m11 );
    a( make_nvp( "m00", m00 ) );
    a( make_nvp( "m01", m01 ) );
    a( make_nvp( "m10", m10 ) );
    a( make_nvp( "m11", m11 ) );
  }

  template < typename A, typename T >
  inline void CEREAL_LOAD_FUNCTION_NAME( A& a, TMatrix2x2< T >& out )
  {
    T m00 = T( 0 ), m01 = T( 0 ), m10 = T( 0 ), m11 = T( 0 );
    a( make_nvp( "m00", m00 ) );
    a( make_nvp( "m01", m01 ) );
    a( make_nvp( "m10", m10 ) );
    a( make_nvp( "m11", m11 ) );
    out = TMatrix2x2< T >( m00, m01, m10, m11 );
  }
#else
  template < typename A >
  inline void CEREAL_SAVE_FUNCTION_NAME( A& a, const FMatrix2x2& in )
  {
    float m00 = 0, m01 = 0, m10 = 0, m11 = 0;
    in.GetMatrix( m00, m01, m10, m11 );
    a( make_nvp( "m00", m00 ) );
    a( make_nvp( "m01", m01 ) );
    a( make_nvp( "m10", m10 ) );
    a( make_nvp( "m11", m11 ) );
  }

  template < typename A >
  inline void CEREAL_LOAD_FUNCTION_NAME( A& a, FMatrix2x2& out )
  {
    float m00 = 0, m01 = 0, m10 = 0, m11 = 0;
    a( make_nvp( "m00", m00 ) );
    a( make_nvp( "m01", m01 ) );
    a( make_nvp( "m10", m10 ) );
    a( make_nvp( "m11", m11 ) );
    out = FMatrix2x2( m00, m01, m10, m11 );
  }
#endif
}
