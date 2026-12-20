#pragma once
#include "detail/Config.hxx"

namespace cereal
{
  template < typename A, typename E, typename L >
  inline void CEREAL_SAVE_FUNCTION_NAME( A& a, const TArray< E, L >& in )
  {
    const size_type count = static_cast< size_type >( in.Num() );
    a( make_size_tag( count ) );

    if constexpr ( std::is_same_v< E, bool > )
    {
      for ( int32 i = 0; i < in.Num(); ++i )
      {
        const bool b = static_cast< bool >( in[ i ] );
        a( b );
      }
    }
    else if constexpr ( traits::is_output_serializable< BinaryData< E >, A >::value && std::is_arithmetic_v< E > )
    {
      if ( count > 0 )
        a( binary_data( in.GetData(), static_cast< std::size_t >( count ) * sizeof( E ) ) );
    }
    else
    {
      for ( const auto& e : in )
        a( e );
    }
  }

  template < typename A, typename E, typename L >
  inline void CEREAL_LOAD_FUNCTION_NAME( A& a, TArray< E, L >& out )
  {
    size_type count = 0;
    a( make_size_tag( count ) );
    out.SetNum( static_cast< int32 >( count ) );

    if constexpr ( std::is_same_v< E, bool > )
    {
      for ( int32 i = 0; i < out.Num(); ++i )
      {
        bool b = false;
        a( b );
        out[ i ] = b;
      }
    }
    else if constexpr ( traits::is_input_serializable< BinaryData< E >, A >::value && std::is_arithmetic_v< E > )
    {
      if ( count > 0 )
        a( binary_data( out.GetData(), static_cast< std::size_t >( count ) * sizeof( E ) ) );
    }
    else
    {
      for ( auto&& e : out )
        a( e );
    }
  }
}
