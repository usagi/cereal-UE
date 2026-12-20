#pragma once
#include "detail/Config.hxx"

namespace cereal
{
  template < typename A >
  inline std::string save_minimal( const A&, const FSoftObjectPath& in )
  {
    return ue_detail::fstring_to_utf8( in.ToString() );
  }

  template < typename A >
  inline void load_minimal( const A&, FSoftObjectPath& out, const std::string& v )
  {
    out.SetPath( ue_detail::utf8_to_fstring( v ) );
  }

  template < typename A, typename T >
  inline std::string save_minimal( const A&, const TSoftObjectPtr< T >& in )
  {
    return ue_detail::fstring_to_utf8( in.ToSoftObjectPath().ToString() );
  }

  template < typename A, typename T >
  inline void load_minimal( const A&, TSoftObjectPtr< T >& out, const std::string& v )
  {
    out = TSoftObjectPtr< T >( FSoftObjectPath( ue_detail::utf8_to_fstring( v ) ) );
  }
}
