#pragma once
#include "detail/Config.hxx"

#if defined( __has_include )
  #if __has_include( "Math/TransformCalculus3D.h" )
    #include "Math/TransformCalculus3D.h"
  #endif
#endif

namespace cereal
{
#if CEREAL_UE_IS_UE5
  template < typename A, typename T >
  inline void CEREAL_SAVE_FUNCTION_NAME( A& a, const TScale< T >& in )
  {
    const auto buffer = in.GetVector();
    a( make_nvp( "X", buffer.X ) );
    a( make_nvp( "Y", buffer.Y ) );
    a( make_nvp( "Z", buffer.Z ) );
  }

  template < typename A, typename T >
  inline void CEREAL_LOAD_FUNCTION_NAME( A& a, TScale< T >& out )
  {
    UE::Math::TVector< T > buffer;
    a( make_nvp( "X", buffer.X ) );
    a( make_nvp( "Y", buffer.Y ) );
    a( make_nvp( "Z", buffer.Z ) );
    out = TScale< T >( buffer );
  }
#else
  template < typename A >
  inline void CEREAL_SAVE_FUNCTION_NAME( A& a, const FScale& in )
  {
    const auto buffer = in.GetVector();
    a( make_nvp( "X", buffer.X ) );
    a( make_nvp( "Y", buffer.Y ) );
    a( make_nvp( "Z", buffer.Z ) );
  }

  template < typename A >
  inline void CEREAL_LOAD_FUNCTION_NAME( A& a, FScale& out )
  {
    FVector buffer;
    a( make_nvp( "X", buffer.X ) );
    a( make_nvp( "Y", buffer.Y ) );
    a( make_nvp( "Z", buffer.Z ) );
    out = FScale( buffer );
  }
#endif
}
