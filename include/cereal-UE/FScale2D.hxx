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
  inline void CEREAL_SAVE_FUNCTION_NAME( A& a, const TScale2< T >& in )
  {
    const auto buffer = in.GetVector();
    a( make_nvp( "X", buffer.X ) );
    a( make_nvp( "Y", buffer.Y ) );
  }

  template < typename A, typename T >
  inline void CEREAL_LOAD_FUNCTION_NAME( A& a, TScale2< T >& out )
  {
    UE::Math::TVector2< T > buffer;
    a( make_nvp( "X", buffer.X ) );
    a( make_nvp( "Y", buffer.Y ) );
    out = TScale2< T >( buffer );
  }
#else
  template < typename A >
  inline void CEREAL_SAVE_FUNCTION_NAME( A& a, const FScale2D& in )
  {
    const auto buffer = in.GetVector();
    a( make_nvp( "X", buffer.X ) );
    a( make_nvp( "Y", buffer.Y ) );
  }

  template < typename A >
  inline void CEREAL_LOAD_FUNCTION_NAME( A& a, FScale2D& out )
  {
    FVector2D buffer;
    a( make_nvp( "X", buffer.X ) );
    a( make_nvp( "Y", buffer.Y ) );
    out = FScale2D( buffer );
  }
#endif
}
