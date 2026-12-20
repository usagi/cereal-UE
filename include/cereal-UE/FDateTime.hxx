#pragma once
#include "detail/Config.hxx"

namespace cereal
{
  template < typename A >
  inline std::string save_minimal( const A&, const FDateTime& in )
  {
    return ue_detail::fstring_to_utf8( in.ToIso8601() );
  }

  template < typename A >
  inline void load_minimal( const A&, FDateTime& out, const std::string& v )
  {
    const FString s = ue_detail::utf8_to_fstring( v );
    if ( ! FDateTime::ParseIso8601( *s, out ) )
      out = FDateTime( 0 );
  }
}
